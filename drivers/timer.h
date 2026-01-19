#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void init_timer(uint32_t freq);
uint32_t get_tick_count();
void sleep(uint32_t ticks);

#endif
