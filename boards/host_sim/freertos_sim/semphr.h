#ifndef FREERTOS_SIM_SEMPHR_H
#define FREERTOS_SIM_SEMPHR_H

#include "FreeRTOS.h"

typedef void *SemaphoreHandle_t;

SemaphoreHandle_t xSemaphoreCreateMutex(void);
BaseType_t        xSemaphoreTake(SemaphoreHandle_t sem, TickType_t timeout_ticks);
BaseType_t        xSemaphoreGive(SemaphoreHandle_t sem);

#endif /* FREERTOS_SIM_SEMPHR_H */
