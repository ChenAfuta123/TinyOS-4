#include "stm32f401.h"
#include "uart.h"
#include "systick.h"
#include "kernel.h"

#define LED_PIN     5U
#define BUTTON_PIN  13U

#define PRIO_LED     1
#define PRIO_ECHO    2
#define PRIO_BUTTON  3

static int button_pressed(void)
{
    return (GPIOC->IDR & (1U << BUTTON_PIN)) == 0;
}

/* ---------- Tasks ---------- */

static void task_led(void)
{
    while (1) {
        GPIOA->ODR ^= (1U << LED_PIN);
        task_sleep(500);
    }
}

static void task_button(void)
{
    int was_pressed = 0;
    while (1) {
        int is_pressed = button_pressed();
        if (is_pressed && !was_pressed) {
            uart_puts("Button pressed at ");
            uart_putu(millis());
            uart_puts(" ms\r\n");
        }
        was_pressed = is_pressed;
        task_sleep(10);
    }
}

static void task_echo(void)
{
    char c;
    while (1) {
        while (uart_getc(&c)) {
            uart_putc(c);
            if (c == '\r') {
                uart_putc('\n');
            }
        }
        task_sleep(10);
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

    task_create(task_led,    PRIO_LED);
    task_create(task_button, PRIO_BUTTON);
    task_create(task_echo,   PRIO_ECHO);

    kernel_start();
}