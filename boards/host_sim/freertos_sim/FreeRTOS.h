#ifndef FREERTOS_SIM_FREERTOS_H
#define FREERTOS_SIM_FREERTOS_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef long          BaseType_t;
typedef unsigned long UBaseType_t;
typedef uint32_t      TickType_t;

#define pdFALSE ( ( BaseType_t ) 0 )
#define pdTRUE  ( ( BaseType_t ) 1 )
#define pdPASS  ( pdTRUE )
#define pdFAIL  ( pdFALSE )

#define tskIDLE_PRIORITY        ( ( UBaseType_t ) 0U )
#define pdMS_TO_TICKS( xMs )    ( ( TickType_t ) ( xMs ) )
#define configASSERT( x )       assert( x )
#define taskDISABLE_INTERRUPTS() do {} while (0)

size_t xPortGetFreeHeapSize(void);

#endif /* FREERTOS_SIM_FREERTOS_H */
