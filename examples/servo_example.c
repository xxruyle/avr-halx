#include "../src/halx_delay.h"
#include "../src/halx_gpio.h"
#include "../src/halx_servo.h"
#include "../src/halx_uart.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <util/delay.h>

const halx_gpio_t hxio = {
    .ddrx = &DDRB, .port = &PORTB, .pin = &PINB, .pin_num = PB0};

int main(void) {
  halx_uart_init(MYUBRR);

  halx_gpio_set_pin_out(&hxio);
  halx_gpio_set_low(&hxio);
  int cur_degree = 0;
  double cur_duty_cycle;

  while (1) {
    if (cur_degree > 180) {
      cur_degree = 0;
    }
    cur_duty_cycle = halx_servo_get_duty_cycle(cur_degree);
    char buffer[100];
    dtostrf(cur_duty_cycle, 6, 2, buffer); // width 6, 2 decimal places
    strcat(buffer, "\r\n");                // Append CRLF
    halx_uart_print(buffer);

    halx_servo_set_angle(&hxio, cur_degree);
    halx_delay_wait_ms(100);
    cur_degree += 1;
  }
}
