#ifndef APP_MAIN_H
#define APP_MAIN_H

#include "FreeRTOS.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

void app_start(void);

/* Task entry functions */
void app_heartbeat_task(void *arg);
void app_monitor_task(void *arg);

/* Shared task handles for runtime stack monitoring */
extern TaskHandle_t g_heartbeat_task_handle;
extern TaskHandle_t g_monitor_task_handle;

#ifdef __cplusplus
}
#endif

#endif /* APP_MAIN_H */
