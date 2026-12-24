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

    USART2->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
    NVIC_ISER[USART2_IRQn / 32] = 1U << (USART2_IRQn % 32);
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

/* ---------- RX: Ring buffer ---------- */
#define RX_BUF_SIZE  64U                       /* חייב להיות חזקה של 2 */

static volatile uint8_t  rx_buf[RX_BUF_SIZE];
static volatile uint32_t rx_head = 0;          /* ה-ISR כותב כאן */
static volatile uint32_t rx_tail = 0;          /* main קורא מכאן */

void USART2_IRQHandler(void)
{
    if (USART2->SR & USART_SR_RXNE) {
        uint8_t c = (uint8_t)USART2->DR;                     /* קריאה מכבה את RXNE */
        uint32_t next = (rx_head + 1U) & (RX_BUF_SIZE - 1U);
        if (next != rx_tail) {                               /* אם לא מלא */
            rx_buf[rx_head] = c;
            rx_head = next;
        }
    }
}

int uart_getc(char *c)
{
    if (rx_tail == rx_head) {
        return 0;                                            /* ריק */
    }
    *c = (char)rx_buf[rx_tail];
    rx_tail = (rx_tail + 1U) & (RX_BUF_SIZE - 1U);
    return 1;
}

void uart_putu(uint32_t n)
{
    char buf[10];
    int i = 0;
    do {
        buf[i++] = (char)('0' + (n % 10U));    /* הספרה האחרונה */
        n /= 10U;
    } while (n);
    while (i > 0) {
        uart_putc(buf[--i]);                   /* מדפיסות הפוך */
    }
}