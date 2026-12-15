#include "stm32f401.h"

#define LED_PIN       5U       /* PA5  – הנורה */
#define BUTTON_PIN    13U      /* PC13 – הכפתור */
#define DEBOUNCE      50000U   /* בערך 30ms בהשהיה גסה */

/* השהיה גסה: סופרים לאחור */
static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

/* מחזירה 1 אם הכפתור לחוץ, ו-0 אם לא */
static int button_pressed(void)
{
    return (GPIOC->IDR & (1U << BUTTON_PIN)) == 0;
}

int main(void)
{
    /* שעונים */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;

    /* PA5 = יציאה, PC13 = קלט */
    GPIOA->MODER &= ~(3U << (LED_PIN * 2));
    GPIOA->MODER |=  (1U << (LED_PIN * 2));
    GPIOC->MODER &= ~(3U << (BUTTON_PIN * 2));

    int was_pressed = 0;                        /* המצב בסיבוב הקודם */

    while (1) {
        int is_pressed = button_pressed();      /* המצב עכשיו */

        if (is_pressed != was_pressed) {        /* המצב השתנה? */
            if (is_pressed) {                   /* ...וזה רגע הלחיצה */
                GPIOA->ODR ^= (1U << LED_PIN);  /* הופכים את הנורה */
            }
            was_pressed = is_pressed;           /* זוכרים את המצב החדש */
            delay(DEBOUNCE);                    /* מתעלמים מהרעידות */
        }
    }
}