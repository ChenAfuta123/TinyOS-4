/* startup.c - TinyOS-4, STM32F401RE */
#include <stdint.h>

/* ---- סמלים מ-linker.ld ---- */
extern uint32_t _estack;                 /* ראש המחסנית: 0x20018000 */
extern uint32_t _sidata;                 /* ערכי .data ב-Flash (מקור ההעתקה) */
extern uint32_t _sdata, _edata;          /* .data ב-RAM (יעד ההעתקה) */
extern uint32_t _sbss, _ebss;            /* .bss ב-RAM (לאיפוס) */

int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/* ---- פסיקות הליבה: ברירת מחדל = Default_Handler ---- */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

/* ---- טבלת הפסיקות ---- */
__attribute__((section(".isr_vector"), used))
void (*const vector_table[])(void) = {
    (void (*)(void))&_estack,   /* 0x00  ראש המחסנית      */
    Reset_Handler,              /* 0x04  Reset             */
    NMI_Handler,                /* 0x08  NMI               */
    HardFault_Handler,          /* 0x0C  HardFault         */
    MemManage_Handler,          /* 0x10  MemManage         */
    BusFault_Handler,           /* 0x14  BusFault          */
    UsageFault_Handler,         /* 0x18  UsageFault        */
    0, 0, 0, 0,                 /* 0x1C-0x28  שמורות       */
    SVC_Handler,                /* 0x2C  SVCall            */
    DebugMon_Handler,           /* 0x30  Debug Monitor     */
    0,                          /* 0x34  שמורה             */
    PendSV_Handler,             /* 0x38  PendSV            */
    SysTick_Handler,            /* 0x3C  SysTick           */
    [16 + 38] = USART2_IRQHandler,   /* IRQ38: USART2 */
    /* פסיקות של רכיבים היקפיים (USART2 ועוד) – נוסיף בשלב 2 */
};

/* ---- הקוד הראשון שרץ אחרי הדלקה ---- */
void Reset_Handler(void)
{
    /* 1. העתקת .data מה-Flash ל-RAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* 2. איפוס .bss */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    /* 3. מעבר לתוכנית */
    main();

    /* main לא אמור לחזור; אם כן – נעצרים כאן */
    while (1) {
    }
}

/* ---- כל פסיקה בלי פונקציה משלה מגיעה לכאן ---- */
void Default_Handler(void)
{
    while (1) {
    }
}