#include "stm32f401.h"
#include "kernel.h"

#define MAX_TASKS    6
#define STACK_WORDS  256

typedef enum {
    TASK_READY = 0,
    TASK_SLEEPING
} task_state_t;

typedef struct {
    uint32_t     *sp;            /* חייב להיות ראשון: ה-Assembly ניגש ל-offset 0 */
    task_state_t  state;
    uint32_t      sleep_ticks;
    uint8_t       priority;
} tcb_t;

static tcb_t    tasks[MAX_TASKS];
static uint32_t stacks[MAX_TASKS][STACK_WORDS] __attribute__((aligned(8)));
static int      task_count  = 0;
static int      current_idx = -1;
static volatile int kernel_running = 0;

tcb_t *volatile current_tcb = 0;

/* ---------- עזר ---------- */

static void task_exit(void)
{
    while (1) { }
}

static void idle_task(void)
{
    while (1) {
        __asm volatile ("wfi");
    }
}

/* ---------- יצירת משימה ---------- */

int task_create(void (*fn)(void), uint8_t priority)
{
    if (task_count >= MAX_TASKS) {
        return -1;
    }

    uint32_t *sp = &stacks[task_count][STACK_WORDS];

    *(--sp) = 0x01000000U;                   /* xPSR */
    *(--sp) = (uint32_t)fn & ~1U;            /* PC   */
    *(--sp) = (uint32_t)task_exit;           /* LR   */
    *(--sp) = 0;                             /* R12  */
    *(--sp) = 0;                             /* R3   */
    *(--sp) = 0;                             /* R2   */
    *(--sp) = 0;                             /* R1   */
    *(--sp) = 0;                             /* R0   */
    for (int i = 0; i < 8; i++) {
        *(--sp) = 0;                         /* R11..R4 */
    }

    tasks[task_count].sp          = sp;
    tasks[task_count].state       = TASK_READY;
    tasks[task_count].sleep_ticks = 0;
    tasks[task_count].priority    = priority;
    return task_count++;
}

/* ---------- שינה ---------- */

void task_sleep(uint32_t ms)
{
    if (ms > 0) {
        __asm volatile ("cpsid i");          /* כיבוי פסיקות */
        current_tcb->sleep_ticks = ms;
        current_tcb->state       = TASK_SLEEPING;
        __asm volatile ("cpsie i");          /* הדלקת פסיקות */
    }
    SCB_ICSR = SCB_ICSR_PENDSVSET;           /* מוותרת על המעבד */
    __asm volatile ("dsb \n isb");
}

/* ---------- Scheduler: העדיפות הגבוהה ביותר מבין המוכנות ---------- */

__attribute__((used)) void scheduler_next(void)
{
    int best = -1;

    for (int i = 1; i <= task_count; i++) {
        int idx = (current_idx + i) % task_count;
        if (tasks[idx].state != TASK_READY) {
            continue;
        }
        if (best < 0 || tasks[idx].priority > tasks[best].priority) {
            best = idx;
        }
    }

    current_idx = best;
    current_tcb = &tasks[best];
}

/* ---------- טיק: מעירים משימות ומבקשים החלפה ---------- */

void kernel_tick(void)
{
    if (!kernel_running) {
        return;
    }

    for (int i = 0; i < task_count; i++) {
        if (tasks[i].state == TASK_SLEEPING) {
            tasks[i].sleep_ticks--;
            if (tasks[i].sleep_ticks == 0) {
                tasks[i].state = TASK_READY;
            }
        }
    }

    SCB_ICSR = SCB_ICSR_PENDSVSET;
}

/* ---------- הפעלה ---------- */

void kernel_start(void)
{
    task_create(idle_task, 0);               /* העדיפות הנמוכה ביותר */

    SCB_SHPR3 |= (0xFFU << 16);
    kernel_running = 1;
    SCB_ICSR = SCB_ICSR_PENDSVSET;
    __asm volatile ("dsb \n isb");
    while (1) { }
}

/* ---------- Context switch (ללא שינוי) ---------- */

__attribute__((naked)) void PendSV_Handler(void)
{
    __asm volatile (
        "   mrs   r0, psp                      \n"
        "   movw  r2, #:lower16:current_tcb    \n"
        "   movt  r2, #:upper16:current_tcb    \n"
        "   ldr   r1, [r2]                     \n"
        "   cbz   r1, 1f                       \n"
        "   stmdb r0!, {r4-r11}                \n"
        "   str   r0, [r1]                     \n"
        "1:                                    \n"
        "   push  {r2, lr}                     \n"
        "   bl    scheduler_next               \n"
        "   pop   {r2, lr}                     \n"
        "   ldr   r1, [r2]                     \n"
        "   ldr   r0, [r1]                     \n"
        "   ldmia r0!, {r4-r11}                \n"
        "   msr   psp, r0                      \n"
        "   mvn   lr, #2                       \n"
        "   bx    lr                           \n"
    );
}