#include "halx_servo.h"
#include "halx_delay.h"
#include "halx_gpio.h"

double halx_servo_get_duty_cycle(double degrees) {
  return ((MAX_PULSE_WIDTH - MIN_PULSE_WIDTH) / 180) * degrees +
         MIN_PULSE_WIDTH;
}

void halx_servo_set_angle(const halx_gpio_t *io, double angle) {
  double duty_cycle = halx_servo_get_duty_cycle(angle);
  halx_gpio_set_high(io);
  halx_delay_wait_us(duty_cycle);
  halx_gpio_set_low(io);
  halx_delay_wait_us(PWM_PERIOD_WIDTH - duty_cycle);
}
