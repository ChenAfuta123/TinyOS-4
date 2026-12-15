#include "stm32f401.h"

#define LED_PIN     5U     /* PA5  – הנורה הירוקה LD2 */
#define BUTTON_PIN  13U    /* PC13 – הכפתור הכחול B1 */

int main(void)
{
    /* 1. שעון לשני הפורטים */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;

    /* 2. PA5 = יציאה (01) */
    GPIOA->MODER &= ~(3U << (LED_PIN * 2));
    GPIOA->MODER |=  (1U << (LED_PIN * 2));

    /* 3. PC13 = קלט (00) */
    GPIOC->MODER &= ~(3U << (BUTTON_PIN * 2));

    /* 4. בכל רגע: הכפתור לחוץ? → מדליקים, אחרת → מכבים */
    while (1) {
        if ((GPIOC->IDR & (1U << BUTTON_PIN)) == 0) {
            GPIOA->BSRR = (1U << LED_PIN);            /* לחוץ → מדליקים */
        } else {
            GPIOA->BSRR = (1U << (LED_PIN + 16));     /* לא לחוץ → מכבים */
        }
    }
}