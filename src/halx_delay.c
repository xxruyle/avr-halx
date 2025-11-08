#include "halx_delay.h"
#include <util/delay.h>

void halx_delay_wait_ms(uint16_t ms) {
  while (0 < ms) {
    _delay_ms(1);
    --ms;
  }
}

void halx_delay_wait_us(uint16_t us) {
  while (0 < us) {
    _delay_us(1);
    --us;
  }
}
