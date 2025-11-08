#ifndef HALX_SERVO_H
#define HALX_SERVO_H

#include "halx_gpio.h"
#define MIN_PULSE_WIDTH 300    // (in microseconds us)
#define MAX_PULSE_WIDTH 1700   // (in microseconds us)
#define PWM_PERIOD_WIDTH 20000 // (in microseconds us)

double halx_servo_get_duty_cycle(double degrees);

void halx_servo_set_angle(const halx_gpio_t *gpio, double angle);

#endif
