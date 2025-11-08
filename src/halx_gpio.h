#ifndef HALX_GPIO
#define HALX_GPIO
#include <avr/io.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
  volatile uint8_t *ddrx;
  volatile uint8_t *port;
  volatile uint8_t *pin;
  uint8_t pin_num;
} halx_gpio_t;

void halx_gpio_set_pin_out(const halx_gpio_t *gpio);

void halx_gpio_set_pin_in(const halx_gpio_t *gpio);

void halx_gpio_set_high(const halx_gpio_t *gpio);

void halx_gpio_set_low(const halx_gpio_t *gpio);

void halx_gpio_toggle(const halx_gpio_t *gpio);

bool halx_gpio_get_pin_state(const halx_gpio_t *gpio);

#endif
