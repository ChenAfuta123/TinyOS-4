#include "stm32f401.h"
#include "uart.h"
#include "systick.h"
#include "kernel.h"

#define LED_PIN     5U
#define BUTTON_PIN  13U

static int button_pressed(void)
{
    return (GPIOC->IDR & (1U << BUTTON_PIN)) == 0;
}

/* ---------- Tasks: כל אחת כתובה כאילו היא לבד ---------- */

static void task_led(void)
{
    while (1) {
        GPIOA->ODR ^= (1U << LED_PIN);
        delay_ms(500);                       /* חוסם! ובכל זאת השאר רצות */
    }
}

static void task_button(void)
{
    int was_pressed = 0;
    while (1) {
        int is_pressed = button_pressed();
        if (is_pressed != was_pressed) {
            if (is_pressed) {
                uart_puts("Button pressed at ");
                uart_putu(millis());
                uart_puts(" ms\r\n");
            }
            was_pressed = is_pressed;
            delay_ms(20);                    /* debounce */
        }
    }
}

static void task_echo(void)
{
    char c;
    while (1) {
        if (uart_getc(&c)) {
            uart_putc(c);
            if (c == '\r') {
                uart_putc('\n');
            }
        }
    }
}

int main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;
    GPIOA->MODER &= ~(3U << (LED_PIN * 2));
    GPIOA->MODER |=  (1U << (LED_PIN * 2));
    GPIOC->MODER &= ~(3U << (BUTTON_PIN * 2));

    uart_init();
    systick_init();
    uart_puts("\r\nTinyOS-4 kernel starting...\r\n");

    task_create(task_led);
    task_create(task_button);
    task_create(task_echo);

    kernel_start();                          /* לא חוזרת לעולם */
}