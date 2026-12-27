#include "app_main.h"

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_board.h"
#include "fw_log.h"

TaskHandle_t g_heartbeat_task_handle = NULL;
TaskHandle_t g_monitor_task_handle   = NULL;

void app_start(void) {
    fw_log_init();

    LOG_I("APP", "========================================");
    LOG_I("APP", "freertos-kit starting on: %s", bsp_board_name());
    LOG_I("APP", "========================================");

    BaseType_t ok1 = xTaskCreate(
        app_heartbeat_task,
        "heartbeat",
        384,
        NULL,
        tskIDLE_PRIORITY + 2,
        &g_heartbeat_task_handle
    );

    BaseType_t ok2 = xTaskCreate(
        app_monitor_task,
        "monitor",
        512,
        NULL,
        tskIDLE_PRIORITY + 1,
        &g_monitor_task_handle
    );

    configASSERT(ok1 == pdPASS);
    configASSERT(ok2 == pdPASS);

    vTaskStartScheduler();
}

/*-----------------------------------------------------------
 * FreeRTOS Diagnostic & Power Hooks
 *----------------------------------------------------------*/
void vApplicationIdleHook(void) {
    bsp_board_idle_sleep();
}

void vApplicationMallocFailedHook(void) {
    LOG_E("RTOS", "Heap allocation failed! Free heap=%lu", (unsigned long)xPortGetFreeHeapSize());
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *task_name) {
    (void)task;
    LOG_E("RTOS", "Stack overflow detected in task: %s", task_name ? task_name : "unknown");
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}
