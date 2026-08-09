#ifndef LED_CHASER_H
#define LED_CHASER_H

#include <stdint.h>
#include "led.h"
#include "stm32h7xx_hal.h"

typedef struct{
    uint8_t led_number;
    uint16_t led_on_time_ms;
    uint16_t led_off_time_ms;
} blinkfigure;

#endif