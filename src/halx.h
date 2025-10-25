#ifndef HALX_H
#define HALX_H
#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <stdbool.h>
#include <stdint.h>

/* --- IO --- */
typedef struct {
  volatile uint8_t *ddrx;
  volatile uint8_t *port;
  volatile uint8_t *pin;
  uint8_t pin_num;
} HALX_IO;

static inline void HALX_IO_set_pin_out(const HALX_IO *io) {
  *(io->ddrx) |= (1 << io->pin_num);
}
static inline void HALX_IO_set_pin_in(const HALX_IO *io) {
  *(io->ddrx) &= ~(1 << io->pin_num);
}

static inline void HALX_IO_set_high(const HALX_IO *io) {
  *(io->port) |= (1 << io->pin_num);
}

static inline void HALX_IO_set_low(const HALX_IO *io) {
  *(io->port) &= ~(1 << io->pin_num);
}

static inline void HALX_IO_toggle(const HALX_IO *io) {
  *(io->port) ^= (1 << io->pin_num);
}

static inline bool HALX_IO_get_pin_state(const HALX_IO *io) {
  return (*(io->pin) & (1 << io->pin_num));
}

/* --- UART --- */
#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR F_CPU / 16 / BAUD - 1
static inline void uart_init(unsigned int ubrr) {
  // Set baud rate
  UBRR0H = (unsigned char)(ubrr >> 8);
  UBRR0L = (unsigned char)ubrr;
  // Enable transmitter
  UCSR0B = (1 << TXEN0);
  // Set frame format: 8 data bits, 1 stop bit
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

static inline void uart_transmit(unsigned char data) {
  // Wait for empty transmit buffer
  while (!(UCSR0A & (1 << UDRE0)))
    ;
  // Put data into buffer, sends the data
  UDR0 = data;
}

static inline void uart_print(const char *str) {
  while (*str) {
    uart_transmit(*str++);
  }
}

/* --- TIMER INTERRUPTS --- */
static volatile uint32_t millis_count = 0;
static inline void timer0_init() {
  // Set CTC mode (Clear Timer on Compare Match)
  TCCR0A = (1 << WGM01);

  // Compare value for 1ms interrupt (assuming 16 MHz clock)
  // f_timer = f_CPU / prescaler = 16,000,000 / 64 = 250 kHz
  // For 1 ms, we need 250 counts
  OCR0A = 249;

  // Enable Output Compare Match A Interrupt
  TIMSK0 = (1 << OCIE0A);

  // Start Timer0 with prescaler 64
  TCCR0B = (1 << CS01) | (1 << CS00);
  sei(); // enable global interrupts
}

static inline bool millis(uint32_t *last_time, uint32_t wait_ms) {
  uint32_t m;
  cli(); // disable interrupts for atomic read
  m = millis_count;
  sei(); // re-enable interrupts
  if ((m - *last_time) >= wait_ms) {
    *last_time = m;
    return true;
  } else {
    return false;
  }
}

ISR(TIMER0_COMPA_vect) { millis_count++; }

/* --- External Interrupts --- */

/*
 EIMSK: the source of the external interrupt (INT0 (PD1), INT1 (PD2))
 EICRA: interrupt trigger type  (ISC11 rising, ISC10 falling, ISC00 low,
        ISC01 change)
EIFR:

 *   ISCx1 | ISCx0 | Trigger Type where x is 0 for INT0 or 1 for INT1
 *   ------+-------+-------------------------------
 *     0   |   0   | Low level (interrupt as long as pin is low)
 *     0   |   1   | Any logical change (toggle)
 *     1   |   0   | Falling edge (high → low transition)
 *     1   |   1   | Rising edge (low → high transition)
 *

 INT0 -> PD2
 INT1 -> PD3
*/

static inline void HALX_EI_on_low_init(uint8_t line) {
  if (line == INT0) {
    EICRA &= ~((1 << ISC01) | (1 << ISC00));
    EIFR |= (1 << INTF0);
    EIMSK |= (1 << INT0);
  } else if (line == INT1) {
    EICRA &= ~((1 << ISC11) | (1 << ISC10));
    EIFR |= (1 << INTF1);
    EIMSK |= (1 << INT1);
  }
  sei();
}

static inline void HALX_EI_on_change_init(uint8_t line) {
  if (line == INT0) {
    EICRA &= ~(1 << ISC01);
    EICRA |= (1 << ISC00);

    EIFR |= (1 << INTF0);
    EIMSK |= (1 << INT0);
  } else if (line == INT1) {

    EICRA &= ~(1 << ISC11);
    EICRA |= (1 << ISC10);

    EIFR |= (1 << INTF1);
    EIMSK |= (1 << INT1);
  }
  sei();
}

static inline void HALX_EI_on_falling_edge_init(uint8_t line) {
  if (line == INT0) {
    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);

    EIFR |= (1 << INTF0);
    EIMSK |= (1 << INT0);
  } else if (line == INT1) {

    EICRA |= (1 << ISC11);
    EICRA &= ~(1 << ISC10);

    EIFR |= (1 << INTF1);
    EIMSK |= (1 << INT1);
  }
  sei();
}

static inline void HALX_EI_on_rising_edge_init(uint8_t line) {
  if (line == INT0) {
    EICRA |= (1 << ISC01);
    EICRA |= (1 << ISC00);

    EIFR |= (1 << INTF0);
    EIMSK |= (1 << INT0);
  } else if (line == INT1) {

    EICRA |= (1 << ISC11);
    EICRA |= (1 << ISC10);

    EIFR |= (1 << INTF1);
    EIMSK |= (1 << INT1);
  }
  sei();
}

#endif
