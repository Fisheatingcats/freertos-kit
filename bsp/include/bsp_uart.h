#ifndef BSP_UART_H
#define BSP_UART_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize console UART (e.g., ST-Link VCP UART4 on ART-Pi2).
 */
void bsp_uart_console_init(uint32_t baudrate);

/**
 * @brief Transmit raw bytes over console UART.
 * @return Number of bytes transmitted.
 */
size_t bsp_uart_console_write(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* BSP_UART_H */
