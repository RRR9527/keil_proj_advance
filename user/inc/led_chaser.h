#ifndef LED_CHASER_H
#define LED_CHASER_H

#include <stdint.h>
#include "led.h"
#include "stm32h7xx_hal.h"
#include "timer.h"

#define ON 1U
#define OFF 0U
#define BLINKING 1U
#define NOT_BLINKING 0U

//void monitored_led(uint8_t signal, Timer_ms *timer);
/*void led_flow(
    uint16_t on_time, 
    uint16_t off_time, 
    uint8_t blink_times
);*/

void Timer_init(Timer_ms *timer);
void Timer_begin(Timer_ms *timer, uint32_t duration);
uint8_t Timer_expire(Timer_ms *timer);
void Timer_stop(Timer_ms *timer);

typedef struct{
    uint8_t led_number;
    uint8_t led_state;
    uint8_t is_blinking;
} individual_led;  // 每一个灯具体状态

typedef struct{
    individual_led all_leds[4U];
    uint8_t current_led;
    uint16_t led_on_time_ms;
    uint16_t led_off_time_ms;
} blinkfigure;  // 所有灯的集体状态

void process(blinkfigure *leds, uint8_t signal, Timer_ms *timer);

typedef enum {
    IDLE,
    ONE_BY_ONE,
    TWO_BY_TWO,
    ACT_TOGETHER
} states;

#endif