#ifndef ART_PI2_BOARD_CONFIG_H
#define ART_PI2_BOARD_CONFIG_H

/*
 * RT-Thread ART-Pi 2 (STM32H7R7L8H6) Hardware Pin Map
 * Verify against your board revision schematic before enabling high-speed PLL.
 */

/* External crystal frequency on ART-Pi2 */
#define BOARD_HSE_HZ                (24000000U)

/*
 * SAFETY SWITCH:
 * 1 = Boot on safe internal 64 MHz HSI without touching PWR_CR3 (LDO/SMPS).
 *     Zero risk of STM32H7RS power-supply deadlock!
 * 0 = Enable 24 MHz HSE + PLL (only set to 0 after confirming LDO vs SMPS on your schematic).
 */
#define BOARD_USE_SAFE_HSI_CLOCK    1

/* User LEDs on Port O */
#define BOARD_LED_RED_PORT          GPIOO
#define BOARD_LED_RED_PIN           GPIO_PIN_1
#define BOARD_LED_RED_ACTIVE_HIGH   1

#define BOARD_LED_BLUE_PORT         GPIOO
#define BOARD_LED_BLUE_PIN          GPIO_PIN_5
#define BOARD_LED_BLUE_ACTIVE_HIGH  0

/* ST-LINK Virtual COM Port -> UART4 (PD1=TX, PD0=RX, AF8) */
#define BOARD_CONSOLE_UART          UART4
#define BOARD_CONSOLE_TX_PORT       GPIOD
#define BOARD_CONSOLE_TX_PIN        GPIO_PIN_1
#define BOARD_CONSOLE_RX_PORT       GPIOD
#define BOARD_CONSOLE_RX_PIN        GPIO_PIN_0
#define BOARD_CONSOLE_AF            GPIO_AF8_UART4
#define BOARD_CONSOLE_BAUDRATE      (115200U)

#endif /* ART_PI2_BOARD_CONFIG_H */
