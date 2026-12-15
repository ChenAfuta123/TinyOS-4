#include "stm32f401.h"

#define LED_PIN  5U

int main(void)
{
    /* 1. שעון ל-GPIOA */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* 2. PA5 = יציאה */
    GPIOA->MODER &= ~(3U << (LED_PIN * 2));
    GPIOA->MODER |=  (1U << (LED_PIN * 2));

    /* 3. מהבהבים */
    while (1) {
        GPIOA->ODR ^= (1U << LED_PIN);
        for (volatile uint32_t i = 0; i < 400000; i++) {
        }
    }
}