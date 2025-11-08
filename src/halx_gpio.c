#include "halx_gpio.h"

void halx_gpio_set_pin_out(const halx_gpio_t *gpio) {
  *(gpio->ddrx) |= (1 << gpio->pin_num);
}
void halx_gpio_set_pin_in(const halx_gpio_t *gpio) {
  *(gpio->ddrx) &= ~(1 << gpio->pin_num);
}

void halx_gpio_set_high(const halx_gpio_t *gpio) {
  *(gpio->port) |= (1 << gpio->pin_num);
}

void halx_gpio_set_low(const halx_gpio_t *gpio) {
  *(gpio->port) &= ~(1 << gpio->pin_num);
}

void halx_gpio_toggle(const halx_gpio_t *gpio) {
  *(gpio->port) ^= (1 << gpio->pin_num);
}

bool halx_gpio_get_pin_state(const halx_gpio_t *gpio) {
  return (*(gpio->pin) & (1 << gpio->pin_num));
}
