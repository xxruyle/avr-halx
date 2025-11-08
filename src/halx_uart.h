#ifndef HALX_UART_H
#define HALX_UART_H
#include <stdint.h>

#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR F_CPU / 16 / BAUD - 1
void halx_uart_init(uint8_t ubrr);

void halx_uart_transmit(unsigned char data);

void halx_uart_print(const char *str);

#endif
