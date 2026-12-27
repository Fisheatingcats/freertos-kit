#include "bsp_uart.h"

#include "board_config.h"
#include "stm32h7rsxx_hal.h"

static UART_HandleTypeDef s_huart4;

void bsp_uart_console_init(uint32_t baudrate) {
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_UART4_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};
    gpio.Pin       = BOARD_CONSOLE_TX_PIN | BOARD_CONSOLE_RX_PIN;
    gpio.Mode      = GPIO_MODE_AF_PP;
    gpio.Pull      = GPIO_PULLUP;
    gpio.Speed     = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = BOARD_CONSOLE_AF;
    HAL_GPIO_Init(BOARD_CONSOLE_TX_PORT, &gpio);

    s_huart4.Instance        = BOARD_CONSOLE_UART;
    s_huart4.Init.BaudRate   = baudrate;
    s_huart4.Init.WordLength = UART_WORDLENGTH_8B;
    s_huart4.Init.StopBits   = UART_STOPBITS_1;
    s_huart4.Init.Parity     = UART_PARITY_NONE;
    s_huart4.Init.Mode       = UART_MODE_TX_RX;
    s_huart4.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
    s_huart4.Init.OverSampling = UART_OVERSAMPLING_16;

    (void)HAL_UART_Init(&s_huart4);
}

size_t bsp_uart_console_write(const uint8_t *data, size_t len) {
    if (!data || len == 0U) {
        return 0U;
    }
    if (HAL_UART_Transmit(&s_huart4, (uint8_t *)data, (uint16_t)len, 100U) == HAL_OK) {
        return len;
    }
    return 0U;
}
