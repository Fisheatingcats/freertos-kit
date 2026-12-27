#include "bsp_led.h"

#include "board_config.h"
#include "stm32h7rsxx_hal.h"

void bsp_led_init(void) {
    __HAL_RCC_GPIOO_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;

    gpio.Pin = BOARD_LED_RED_PIN;
    HAL_GPIO_Init(BOARD_LED_RED_PORT, &gpio);

    gpio.Pin = BOARD_LED_BLUE_PIN;
    HAL_GPIO_Init(BOARD_LED_BLUE_PORT, &gpio);

    bsp_led_set(BSP_LED_RED, false);
    bsp_led_set(BSP_LED_BLUE, false);
}

void bsp_led_set(bsp_led_id_t id, bool on) {
    if (id == BSP_LED_RED) {
        GPIO_PinState level = (BOARD_LED_RED_ACTIVE_HIGH ? (on ? GPIO_PIN_SET : GPIO_PIN_RESET)
                                                         : (on ? GPIO_PIN_RESET : GPIO_PIN_SET));
        HAL_GPIO_WritePin(BOARD_LED_RED_PORT, BOARD_LED_RED_PIN, level);
    } else if (id == BSP_LED_BLUE) {
        GPIO_PinState level = (BOARD_LED_BLUE_ACTIVE_HIGH ? (on ? GPIO_PIN_SET : GPIO_PIN_RESET)
                                                          : (on ? GPIO_PIN_RESET : GPIO_PIN_SET));
        HAL_GPIO_WritePin(BOARD_LED_BLUE_PORT, BOARD_LED_BLUE_PIN, level);
    }
}

void bsp_led_toggle(bsp_led_id_t id) {
    if (id == BSP_LED_RED) {
        HAL_GPIO_TogglePin(BOARD_LED_RED_PORT, BOARD_LED_RED_PIN);
    } else if (id == BSP_LED_BLUE) {
        HAL_GPIO_TogglePin(BOARD_LED_BLUE_PORT, BOARD_LED_BLUE_PIN);
    }
}
