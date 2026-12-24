#include "stm32f401.h"
#include "uart.h"
#include "systick.h"

#define LED_PIN      5U
#define BUTTON_PIN   13U
#define BLINK_MS     500U
#define DEBOUNCE_MS  20U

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

    uart_init();
    systick_init();
    uart_puts("\r\nTinyOS-4 is alive!\r\n");

    uint32_t last_blink  = 0;
    uint32_t last_change = 0;
    int was_pressed = 0;

    while (1) {
        uint32_t now = millis();

        /* 1. הבהוב: כל 500ms */
        if (now - last_blink >= BLINK_MS) {
            GPIOA->ODR ^= (1U << LED_PIN);
            last_blink = now;
        }

        /* 2. כפתור: Edge detection + Debounce לפי זמן */
        int is_pressed = button_pressed();
        if (is_pressed != was_pressed && (now - last_change) >= DEBOUNCE_MS) {
            if (is_pressed) {
                uart_puts("Button pressed at ");
                uart_putu(now);
                uart_puts(" ms\r\n");
            }
            was_pressed = is_pressed;
            last_change = now;
        }

        /* 3. Echo */
        char c;
        if (uart_getc(&c)) {
            uart_putc(c);
            if (c == '\r') {
                uart_putc('\n');
            }
        }

        __asm volatile ("wfi");      /* ישנה עד הפסיקה הבאה */
    }
}