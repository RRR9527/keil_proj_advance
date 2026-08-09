#ifndef LED_CHASER_H
#define LED_CHASER_H

#include <stdint.h>
#include "led.h"
#include "stm32h7xx_hal.h"

void monitored_led(uint8_t signal);
void led_flow(
    uint16_t on_time, 
    uint16_t off_time, 
    uint8_t blink_times
);

typedef struct{
    uint8_t led_number;
    uint16_t led_on_time_ms;
    uint16_t led_off_time_ms;
} blinkfigure;

typedef enum {
    ONE_BY_ONE,
    TWO_BY_TWO,
    ACT_TOGETHER
} states;

#endif