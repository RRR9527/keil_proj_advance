#ifndef TIMER_H
#define TIMER_H

#include "stm32h7xx_hal.h"
#include <stdint.h>

#define signal_term 114514U

typedef struct {
    uint32_t begin_time_ms;
    uint32_t duration_ms;
    uint8_t is_running;
} Timer_ms;


void Timer_init(Timer_ms *timer);
void Timer_begin(Timer_ms *timer, uint32_t duration);
uint8_t Timer_expire(Timer_ms *timer);
void Timer_stop(Timer_ms *timer);

#endif