#ifndef HALX_INTERRUPT_H
#define HALX_INTERRUPT_H
#include <stdbool.h>
#include <stdint.h>

void halx_interrupt_timer0_init();
bool halx_interrupt_millis(uint32_t *last_time, uint32_t wait_ms);
void halx_interrupt_ext_on_low_init(uint8_t line);
void halx_interrupt_ext_on_change_init(uint8_t line);
void halx_interrupt_ext_on_falling_edge_init(uint8_t line);
void halx_interrupt_ext_on_rising_edge_init(uint8_t line);

#endif
