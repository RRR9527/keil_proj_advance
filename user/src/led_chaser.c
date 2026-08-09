#include "led_chaser.h"
#include "led.h"

static void blink(const blinkfigure *figure){
    if (figure == NULL){
        return ;
    }

    uint8_t led = figure -> led_number;
    uint16_t on = figure -> led_on_time_ms;
    uint16_t off = figure -> led_off_time_ms;

    led_on(led);
    HAL_Delay(on);
    led_off(led);
    HAL_Delay(off);
}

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

void monitored_led(uint8_t signal){
    if (IS_SIGNAL_VALID(signal)){

        uint8_t led = 0U;

        switch (signal){

            case ONE_BY_ONE: {
                led_flow(100U, 100U, 5U);
                break;
            }

            case TWO_BY_TWO: {
                for (led = 0U; led <= 2U; led++){
                    for (uint8_t _ = 0U; _ < 5U; _++){
                        led_on(led);
                        led_on(led + 1U);
                        HAL_Delay(100U);
                        led_off(led);
                        led_off(led + 1U);
                        HAL_Delay(100U);
                    }
                }
                break;
            }

            case ACT_TOGETHER:{
                for (uint8_t _ = 0U; _ < 5U; _++){
                    for (led = 0U; led < 4U; led++){
                        led_on(led);
                    }
                    HAL_Delay(100U);
                    for (led = 0U; led < 4U; led++){
                        led_off(led);
                    }
                    HAL_Delay(100U);
                }
                break;
            }
        }

    }
}
