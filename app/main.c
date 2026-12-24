#include "stm32f401.h"
#include "uart.h"                                    /* חדש */

#define LED_PIN       5U
#define BUTTON_PIN    13U
#define DEBOUNCE      50000U

static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

static int button_pressed(void)
{
    return (GPIOC->IDR & (1U << BUTTON_PIN)) == 0;
}

int main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;

    GPIOA->MODER &= ~(3U << (LED_PIN * 2));
    GPIOA->MODER |=  (1U << (LED_PIN * 2));
    GPIOC->MODER &= ~(3U << (BUTTON_PIN * 2));

    uart_init();                                     /* חדש */
    uart_puts("\r\nTinyOS-4 is alive!\r\n");         /* חדש */

    int was_pressed = 0;

    while (1) {
        
        char c;
        if (uart_getc(&c)) {
            uart_putc(c);
            if (c == '\r') {
                uart_putc('\n');
            }
        }

        int is_pressed = button_pressed();

        if (is_pressed != was_pressed) {
            if (is_pressed) {
                GPIOA->ODR ^= (1U << LED_PIN);
                uart_puts("Button pressed\r\n");     /* חדש */
            }
            was_pressed = is_pressed;
            delay(DEBOUNCE);
        }
    }
}