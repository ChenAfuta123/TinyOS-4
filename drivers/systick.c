#include "stm32f401.h"
#include "systick.h"
#include "kernel.h"

#define CPU_HZ  16000000U

static volatile uint32_t ticks = 0;

void systick_init(void)
{
    SYSTICK->LOAD = (CPU_HZ / 1000U) - 1U;     /* 16000 מחזורים = 1ms */
    SYSTICK->VAL  = 0;
    SYSTICK->CTRL = SYSTICK_CTRL_CLKSOURCE | SYSTICK_CTRL_TICKINT | SYSTICK_CTRL_ENABLE;
}

void SysTick_Handler(void)
{
    ticks++;
    kernel_tick();
}

uint32_t millis(void)
{
    return ticks;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = millis();
    while ((millis() - start) < ms) {
    }
}