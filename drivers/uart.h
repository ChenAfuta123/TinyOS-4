/* uart.h - TinyOS-4: USART2 driver (PA2 = TX, PA3 = RX, 115200 baud) */
#ifndef UART_H
#define UART_H

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *s);
int uart_getc(char *c);    /* מחזיר 1 אם היה תו, 0 אם לא */

#include <stdint.h>
void uart_putu(uint32_t n);

#endif /* UART_H */