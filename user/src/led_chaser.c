#include "led_chaser.h"
#include "led.h"
#include "timer.h"

blinkfigure led[4U] = {
    LED_INIT(0U),
    LED_INIT(1U),
    LED_INIT(2U),
    LED_INIT(3U)
};

void blink(uint8_t led_number, Timer_ms *timer){
    if (!led[led_number].is_blinking){
        return ;
    }

    if (Timer_expire(timer)){
        if (led[led_number].led_state){
            led_off(led_number);
            led[led_number].led_state = OFF;
            Timer_begin(
                timer, 
                led[led_number].led_off_time_ms
            );
            led[led_number].blink_times += 1U;
        }else {
            led_on(led_number);
            led[led_number].led_state = ON;
            Timer_begin(
                timer, 
                led[led_number].led_on_time_ms
            );
        }
    }
};

/*
void led_flow(
    uint16_t on_time, 
    uint16_t off_time, 
    uint8_t blink_times
)
{
    uint8_t led = 0U;

    blinkfigure figure = {
        .led_number = led, 
        .led_on_time_ms = on_time, 
        .led_off_time_ms = off_time
    };

    for (led = 0U; led < 4U; led++){
        figure.led_number = led;
        for (uint8_t _ = 0U; _ < blink_times; _ ++){
            blink(&figure);
        }
    }
}
*/

void blink_for_certain_times(
    uint8_t on_numbers,
    uint8_t times, 
    uint8_t led_number, 
    Timer_ms *timer
){
    switch (on_numbers){

        case 1U: {
            led[led_number].is_blinking = BLINKING;
            while (led[led_number].blink_times < times) {
                blink(led_number, timer);
            }
            led[led_number].is_blinking = NOT_BLINKING;
            led[led_number].blink_times = 0U;
        }

        case 2U: {
            led[led_number].is_blinking = BLINKING;
            led[led_number + 1U].is_blinking = BLINKING;
            while (led[led_number].blink_times < times) {
                blink(led_number, timer);
                blink(led_number + 1U, timer);
            }
            led[led_number].is_blinking = NOT_BLINKING;
            led[led_number + 1U].is_blinking = NOT_BLINKING;
            led[led_number].blink_times = 0U;
            led[led_number + 1].blink_times = 0U;
        }

        case 4U: {
            while (led[0U].blink_times < times){
                for (uint8_t _; _ < 4U; _++){
                    blink(_, timer);
                }
                for (uint8_t _; _ < 4U; _++){
                    led[_].is_blinking = NOT_BLINKING;
                }
                for (uint8_t _; _ < 4U; _++){
                    led[_].blink_times = 0U;
                }
            }
        }
    }
}

void monitored_led(uint8_t signal, Timer_ms *timer){
    if (IS_SIGNAL_VALID(signal)){

        uint8_t led_number = 0U;

        switch (signal){

            case ONE_BY_ONE: {
                for (
                    led_number = 0U; 
                    led_number <= 2U; 
                    led_number++
                ){
                    blink_for_certain_times(
                        1U,
                        5U, 
                        led_number, 
                        timer
                    );
                }
                break;
            }

            case TWO_BY_TWO: {
                for (led_number = 0U; 
                    led_number <= 2U; 
                    led_number++
                ){
                    blink_for_certain_times(
                        2U, 5U, led_number, timer
                    );
                }
                break;
            }

            case ACT_TOGETHER:{
                blink_for_certain_times(
                        4U, 5U, 0U, timer
                    );
                break;
            }

            case IDLE: {
                for (led_number = 0U; 
                    led_number < 4U; 
                    led_number++){
                        led_off(led[led_number].led_number);
                }
                break;
            }

        }

    }
}
