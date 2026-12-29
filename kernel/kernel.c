#include "stm32f401.h"
#include "kernel.h"

#define MAX_TASKS    4
#define STACK_WORDS  256                     /* 1KB לכל Task */

typedef struct {
    uint32_t *sp;                            /* חייב להיות ראשון: ה-Assembly ניגש ל-offset 0 */
} tcb_t;

static tcb_t    tasks[MAX_TASKS];
static uint32_t stacks[MAX_TASKS][STACK_WORDS] __attribute__((aligned(8)));
static int      task_count  = 0;
static int      current_idx = -1;
static volatile int kernel_running = 0;

tcb_t *volatile current_tcb = 0;             /* PendSV קורא וכותב אותו */

static void task_exit(void)
{
    while (1) { }                            /* Task שחזרה מהפונקציה שלה נתקעת כאן */
}

int task_create(void (*fn)(void))
{
    if (task_count >= MAX_TASKS) {
        return -1;
    }

    uint32_t *sp = &stacks[task_count][STACK_WORDS];   /* ראש המחסנית */

    /* מה שהחומרה משחזרת ביציאה מפסיקה */
    *(--sp) = 0x01000000U;                   /* xPSR: Thumb bit */
    *(--sp) = (uint32_t)fn & ~1U;            /* PC: תחילת ה-Task */
    *(--sp) = (uint32_t)task_exit;           /* LR */
    *(--sp) = 0;                             /* R12 */
    *(--sp) = 0;                             /* R3 */
    *(--sp) = 0;                             /* R2 */
    *(--sp) = 0;                             /* R1 */
    *(--sp) = 0;                             /* R0 */

    /* R4-R11: ה-PendSV שלנו משחזר אותם */
    for (int i = 0; i < 8; i++) {
        *(--sp) = 0;
    }

    tasks[task_count].sp = sp;
    return task_count++;
}

/* Round-robin: ה-Task הבאה בתור */
__attribute__((used)) void scheduler_next(void)
{
    current_idx = (current_idx + 1) % task_count;
    current_tcb = &tasks[current_idx];
}

/* נקרא מ-SysTick כל 1ms */
void kernel_tick(void)
{
    if (kernel_running) {
        SCB_ICSR = SCB_ICSR_PENDSVSET;
    }
}

void kernel_start(void)
{
    SCB_SHPR3 |= (0xFFU << 16);              /* PendSV = העדיפות הנמוכה ביותר */
    kernel_running = 1;
    SCB_ICSR = SCB_ICSR_PENDSVSET;           /* החלפה ראשונה */
    __asm volatile ("dsb \n isb");
    while (1) { }                            /* לא אמורים להגיע לכאן */
}

/* ההחלפה עצמה */
__attribute__((naked)) void PendSV_Handler(void)
{
    __asm volatile (
        "   mrs   r0, psp                      \n"   /* SP של ה-Task הנוכחית */
        "   movw  r2, #:lower16:current_tcb    \n"
        "   movt  r2, #:upper16:current_tcb    \n"
        "   ldr   r1, [r2]                     \n"   /* r1 = current_tcb */
        "   cbz   r1, 1f                       \n"   /* פעם ראשונה: אין מה לשמור */
        "   stmdb r0!, {r4-r11}                \n"   /* שומרות R4-R11 */
        "   str   r0, [r1]                     \n"   /* current_tcb->sp = r0 */
        "1:                                    \n"
        "   push  {r2, lr}                     \n"
        "   bl    scheduler_next               \n"   /* בוחרות את הבאה */
        "   pop   {r2, lr}                     \n"
        "   ldr   r1, [r2]                     \n"   /* r1 = current_tcb (החדשה) */
        "   ldr   r0, [r1]                     \n"   /* r0 = ה-SP שלה */
        "   ldmia r0!, {r4-r11}                \n"   /* משחזרות R4-R11 */
        "   msr   psp, r0                      \n"
        "   mvn   lr, #2                       \n"   /* LR = 0xFFFFFFFD: חזרה ל-Task עם PSP */
        "   bx    lr                           \n"
    );
}