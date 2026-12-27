#ifndef FREERTOS_SIM_TASK_H
#define FREERTOS_SIM_TASK_H

#include "FreeRTOS.h"

typedef void *TaskHandle_t;
typedef void (*TaskFunction_t)(void *);

#define taskSCHEDULER_SUSPENDED     ( ( BaseType_t ) 0 )
#define taskSCHEDULER_NOT_STARTED   ( ( BaseType_t ) 1 )
#define taskSCHEDULER_RUNNING       ( ( BaseType_t ) 2 )

BaseType_t  xTaskCreate(TaskFunction_t fn,
                        const char *name,
                        uint16_t stack_words,
                        void *arg,
                        UBaseType_t priority,
                        TaskHandle_t *out_handle);
void        vTaskStartScheduler(void);
void        vTaskDelay(TickType_t ticks);
BaseType_t  xTaskGetSchedulerState(void);
UBaseType_t uxTaskGetStackHighWaterMark(TaskHandle_t task);

#endif /* FREERTOS_SIM_TASK_H */
