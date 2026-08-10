#include "led_chaser.h"
#include "led.h"
#include "timer.h"

blinkfigure leds = {
    .current_led = 0U,
    .led_off_time_ms = 100U,
    .led_on_time_ms = 100U,
    .all_leds = {
        {.is_blinking = NOT_BLINKING, .led_number = 0U, .led_state = OFF},
        {.is_blinking = NOT_BLINKING, .led_number = 1U, .led_state = OFF},
        {.is_blinking = NOT_BLINKING, .led_number = 2U, .led_state = OFF},
        {.is_blinking = NOT_BLINKING, .led_number = 3U, .led_state = OFF},
    }
};

void process(blinkfigure *leds, uint8_t signal, Timer_ms *timer){
    switch (signal){

        case IDLE:{
            for (uint8_t i = 0U; i < 4U; i++){
                led_off(i);
            }
            break;
        }

        case ONE_BY_ONE:{
            if (!Timer_expire(timer)){
                break;
            }

            if (leds->all_leds[leds->current_led].led_state == ON){
                led_off(leds->current_led);
                leds->current_led = (leds->current_led + 1) % 4U;
                Timer_begin(timer, leds->led_off_time_ms);
            }else{
                led_on(leds->current_led);
                Timer_begin(timer, leds->led_on_time_ms);
            }

            break;
        }

        case TWO_BY_TWO:{
            if (!Timer_expire(timer)){
                break;
            }

            if (leds->all_leds[leds->current_led].led_state == ON){
                led_off(leds->current_led);
                led_off(leds->current_led + 1U);
                leds->current_led = (leds->current_led + 1) % 3U;
                Timer_begin(timer, leds->led_off_time_ms);
            }else{
                led_on(leds->current_led);
                led_on(leds->current_led + 1);
                Timer_begin(timer, leds->led_on_time_ms);
            }

            break;

        }

        case ACT_TOGETHER:{
            if (!Timer_expire(timer)){
                break;
            }

            if (leds->all_leds[leds->current_led].led_state == ON){
                for (uint8_t i = 0U; i < 4U; i++){
                    led_on(i);
                }
            }else{
                for (uint8_t i = 0U; i < 4U; i++){
                    led_off(i);
                }
            }

            break;

        }

    }
}
