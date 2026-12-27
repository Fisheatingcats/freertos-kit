#include "bsp_board.h"
#include "bsp_led.h"
#include "bsp_time.h"
#include "bsp_uart.h"

#include "board_config.h"
#include "stm32h7rsxx_hal.h"

/* Dedicated TIM6 timebase for HAL so SysTick belongs 100% to FreeRTOS */
static TIM_HandleTypeDef s_htim6;

HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority) {
    __HAL_RCC_TIM6_CLK_ENABLE();

    RCC_ClkInitTypeDef clkconfig = {0};
    uint32_t flash_latency = 0U;
    HAL_RCC_GetClockConfig(&clkconfig, &flash_latency);

    uint32_t tim_clk = HAL_RCC_GetPCLK1Freq();
    if (clkconfig.APB1CLKDivider != RCC_APB1_DIV1) {
        tim_clk *= 2U;
    }

    s_htim6.Instance = TIM6;
    s_htim6.Init.Prescaler         = (tim_clk / 1000000U) - 1U; /* 1 MHz tick */
    s_htim6.Init.CounterMode       = TIM_COUNTERMODE_UP;
    s_htim6.Init.Period            = 1000U - 1U;                /* 1 kHz (1 ms) */
    s_htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_Base_Init(&s_htim6) != HAL_OK) {
        return HAL_ERROR;
    }

    HAL_NVIC_SetPriority(TIM6_IRQn, TickPriority, 0U);
    HAL_NVIC_EnableIRQ(TIM6_IRQn);

    return HAL_TIM_Base_Start_IT(&s_htim6);
}

void HAL_SuspendTick(void) {
    __HAL_TIM_DISABLE_IT(&s_htim6, TIM_IT_UPDATE);
}

void HAL_ResumeTick(void) {
    __HAL_TIM_ENABLE_IT(&s_htim6, TIM_IT_UPDATE);
}

void TIM6_IRQHandler(void) {
    HAL_TIM_IRQHandler(&s_htim6);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        HAL_IncTick();
    }
}

static void system_clock_init(void) {
#if BOARD_USE_SAFE_HSI_CLOCK
    /*
     * Safe 64 MHz HSI startup: does NOT modify PWR_CR3 supply configuration
     * (LDO vs SMPS), guaranteeing zero brick risk on any ART-Pi2 revision.
     */
    SystemCoreClockUpdate();
#else
    /*
     * High-speed 24 MHz HSE -> PLL configuration:
     * BEFORE setting BOARD_USE_SAFE_HSI_CLOCK = 0, verify your ART-Pi2 schematic
     * for PWR_LDO_SUPPLY vs PWR_DIRECT_SMPS_SUPPLY, then export the exact
     * SystemClock_Config() from STM32CubeMX / RT-Thread ART-Pi2 BSP here.
     */
    #error "Verify PWR supply (LDO vs SMPS) on ART-Pi2 schematic before enabling PLL!"
#endif
}

void bsp_board_init(void) {
    /* Enable Cortex-M7 L1 Instruction & Data caches */
    SCB_EnableICache();
    SCB_EnableDCache();

    /* Initialize HAL (uses TIM6 for uwTick, NVIC 4-bit preemption priority group) */
    HAL_Init();
    HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

    system_clock_init();

    bsp_led_init();
    bsp_uart_console_init(BOARD_CONSOLE_BAUDRATE);
}

const char *bsp_board_name(void) {
    return "ART-Pi2 (STM32H7R7L8H6)";
}

uint32_t bsp_time_ms(void) {
    return HAL_GetTick();
}

void bsp_board_idle_sleep(void) {
    __WFI();
}
