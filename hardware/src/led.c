/**
 * @file    led.c
 * @brief   LED 驱动实现文件。
 */
#include "led.h"

static const uint16_t pin_numbers[4] = {
    LED1_PIN,
    LED2_PIN,
    LED3_PIN,
    LED4_PIN
};

/* 点亮 LED1 */
void led_on(uint8_t led_number)
{
    if (IS_LED_INDEX_VALID(led_number)){
        HAL_GPIO_WritePin(
            LED_GPIO_PORT, 
            pin_numbers[led_number], 
            GPIO_PIN_SET
        );
    }
    else{
        return ;
    }   
}

/* 熄灭 LED1 */
void led_off(uint8_t led_number)
{
    if (IS_LED_INDEX_VALID(led_number)){
        HAL_GPIO_WritePin(
            LED_GPIO_PORT, 
            pin_numbers[led_number], 
            GPIO_PIN_RESET
        );
    }
    else{
        return ;
    }
}
