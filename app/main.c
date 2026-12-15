#include <stdint.h>

/* כתובות של רגיסטרים (מ-RM0368) */
#define RCC_AHB1ENR  (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER  (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR    (*(volatile uint32_t *)0x40020014)
#define LED_PIN  5U


int main(void)
{
    /* 1. מדליקים את השעון של GPIOA */
    RCC_AHB1ENR |= (1U << 0);

    /* 2. מגדירים את PA5 כיציאה (Output) */
    GPIOA_MODER &= ~(3U << (LED_PIN * 2));
    GPIOA_MODER |=  (1U << (LED_PIN * 2));

    /* 3. מהבהבים */
    while (1) {
        GPIOA_ODR ^= (1U << LED_PIN);
        for (volatile uint32_t i = 0; i < 2000000; i++) {
        }
    }
}