#include "../src/halx_delay.h"
#include "../src/halx_gpio.h"
#include "../src/halx_interrupt.h"
#include "../src/halx_servo.h"
#include "../src/halx_uart.h"
#include <avr/interrupt.h>

const halx_gpio_t gpio_trigger = {
    .ddrx = &DDRB, .port = &PORTB, .pin = &PINB, .pin_num = PB0};

ISR(INT0_vect) { halx_gpio_toggle(&gpio_trigger); }

int main(void) {
  halx_gpio_set_pin_out(&gpio_trigger);
  halx_interrupt_ext_on_falling_edge_init(INT0);

  for (;;) {
  }
  return 0;
}
