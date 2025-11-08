#include "halx_interrupt.h"
#include <avr/interrupt.h>

/* --- TIMER INTERRUPTS --- */

static volatile uint32_t millis_count = 0;
void halx_interrupt_timer0_init() {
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

bool halx_interrupt_millis(uint32_t *last_time, uint32_t wait_ms) {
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

void halx_interrupt_ext_on_low_init(uint8_t line) {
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

void halx_interrupt_ext_on_change_init(uint8_t line) {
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

void halx_interrupt_ext_on_falling_edge_init(uint8_t line) {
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

void halx_interrupt_ext_on_rising_edge_init(uint8_t line) {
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
