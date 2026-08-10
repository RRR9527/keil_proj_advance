#include "timer.h"

void Timer_init(Timer_ms *timer){
    timer -> is_running = 0U;
    timer -> begin_time_ms = 0U;
    timer -> duration_ms = 0U;
}

void Timer_begin(Timer_ms *timer, uint32_t duration){
    timer -> is_running = 1U;
    timer -> begin_time_ms = HAL_GetTick();
    timer -> duration_ms = duration;
}

uint8_t Timer_expire(Timer_ms *timer){
    if (!timer -> is_running) {
        return 0;
    }

    if (
        timer->begin_time_ms + timer->duration_ms \
        >= HAL_GetTick()
    ){
        return 1U;
    }

    return 0U;
}

void Timer_stop(Timer_ms *timer){
    timer -> is_running = 0U;
}
