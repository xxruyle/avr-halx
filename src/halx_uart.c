#include "halx_uart.h"
#include <avr/interrupt.h>

void halx_uart_init(uint8_t ubrr) {
  // Set baud rate
  UBRR0H = ubrr >> 8;
  UBRR0L = ubrr;
  // Enable transmitter
  UCSR0B = (1 << TXEN0);
  // Set frame format: 8 data bits, 1 stop bit
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void halx_uart_transmit(unsigned char data) {
  // Wait for empty transmit buffer
  while (!(UCSR0A & (1 << UDRE0)))
    ;
  // Put data into buffer, sends the data
  UDR0 = data;
}

void halx_uart_print(const char *str) {
  while (*str) {
    halx_uart_transmit(*str++);
  }
}
