#ifndef STM32H7RSxx_HAL_CONF_H
#define STM32H7RSxx_HAL_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Minimal HAL modules required for Phase 1 (Internal 64KB Bootflash + FreeRTOS) */
#define HAL_MODULE_ENABLED
#define HAL_CORTEX_MODULE_ENABLED
#define HAL_DMA_MODULE_ENABLED
#define HAL_FLASH_MODULE_ENABLED
#define HAL_GPIO_MODULE_ENABLED
#define HAL_PWR_MODULE_ENABLED
#define HAL_RCC_MODULE_ENABLED
#define HAL_TIM_MODULE_ENABLED
#define HAL_UART_MODULE_ENABLED

/* Oscillator values (ART-Pi2 uses 24 MHz HSE) */
#if !defined(HSE_VALUE)
#define HSE_VALUE               (24000000UL)
#endif
#if !defined(HSE_STARTUP_TIMEOUT)
#define HSE_STARTUP_TIMEOUT     (100UL)
#endif
#if !defined(CSI_VALUE)
#define CSI_VALUE               (4000000UL)
#endif
#if !defined(HSI_VALUE)
#define HSI_VALUE               (64000000UL)
#endif
#if !defined(LSE_VALUE)
#define LSE_VALUE               (32768UL)
#endif
#if !defined(LSE_STARTUP_TIMEOUT)
#define LSE_STARTUP_TIMEOUT     (5000UL)
#endif
#if !defined(LSI_VALUE)
#define LSI_VALUE               (32000UL)
#endif
#if !defined(EXTERNAL_CLOCK_VALUE)
#define EXTERNAL_CLOCK_VALUE    (12288000UL)
#endif

#define VDD_VALUE               (3300UL)
#define TICK_INT_PRIORITY       (14UL)   /* Higher than SysTick/PendSV (15), uses TIM6 */
#define USE_RTOS                0U
#define PREFETCH_ENABLE         1U

#include "stm32h7rsxx_hal_rcc.h"
#include "stm32h7rsxx_hal_gpio.h"
#include "stm32h7rsxx_hal_dma.h"
#include "stm32h7rsxx_hal_cortex.h"
#include "stm32h7rsxx_hal_flash.h"
#include "stm32h7rsxx_hal_pwr.h"
#include "stm32h7rsxx_hal_tim.h"
#include "stm32h7rsxx_hal_uart.h"

#define assert_param(expr) ((void)0U)

#ifdef __cplusplus
}
#endif

#endif /* STM32H7RSxx_HAL_CONF_H */
