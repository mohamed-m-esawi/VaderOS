#ifndef DEV_TIMER_H
#define DEV_TIMER_H

#include <stdint.h>

void timer_init(uint32_t hz);
void timer_handle_irq(void);
uint32_t timer_ticks(void);
void timer_sleep(uint32_t ms);

#endif
