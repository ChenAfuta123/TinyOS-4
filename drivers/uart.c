/* uart.c - TinyOS-4: USART2 driver */
#include "stm32f401.h"
#include "uart.h"

#define UART_TX_PIN  2U    /* PA2 */
#define UART_RX_PIN  3U    /* PA3 */
#define UART_AF      7U    /* AF7 = USART2 */

void uart_init(void)
{
    /* 1. שעונים: GPIOA (בשביל הפינים) ו-USART2 */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    /* 2. PA2, PA3 = פונקציה חלופית (10) */
    GPIOA->MODER &= ~((3U << (UART_TX_PIN * 2)) | (3U << (UART_RX_PIN * 2)));
    GPIOA->MODER |=  ((2U << (UART_TX_PIN * 2)) | (2U << (UART_RX_PIN * 2)));

    /* 3. איזו פונקציה חלופית? AF7 = USART2 */
    GPIOA->AFR[0] &= ~((0xFU << (UART_TX_PIN * 4)) | (0xFU << (UART_RX_PIN * 4)));
    GPIOA->AFR[0] |=  ((UART_AF << (UART_TX_PIN * 4)) | (UART_AF << (UART_RX_PIN * 4)));

    /* 4. מהירות: 115200 baud, כשהשעון הוא 16MHz */
    USART2->BRR = 0x8B;

    /* 5. מפעילים: USART, שליחה, קבלה */
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

void uart_putc(char c)
{
    while ((USART2->SR & USART_SR_TXE) == 0) {
        /* מחכים שהתו הקודם יצא */
    }
    USART2->DR = (uint32_t)c;
}

void uart_puts(const char *s)
{
    while (*s) {
        uart_putc(*s++);
    }
}