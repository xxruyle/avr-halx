#include "halx.h"

const HALX_IO hxio = {
    .ddrx = &DDRB, .port = &PORTB, .pin = &PINB, .pin_num = PB0};

int main(int argc, char *argv[]) {

  HALX_IO_set_pin_out(&hxio); // data direction setup

  while (1) {
    _delay_ms(500);
    HALX_IO_toggle(&hxio); // flash led
  }
  return 0;
}
