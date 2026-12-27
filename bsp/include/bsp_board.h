#ifndef BSP_BOARD_H
#define BSP_BOARD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize board clocks, caches, MPU, and base peripherals.
 *        Must be called once at startup before launching RTOS tasks.
 */
void bsp_board_init(void);

/**
 * @brief Return human-readable board name (e.g. "ART-Pi2 (STM32H7R7L8H6)").
 */
const char *bsp_board_name(void);

/**
 * @brief Enter low-power CPU sleep (WFI) during RTOS Idle hook.
 */
void bsp_board_idle_sleep(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_BOARD_H */
