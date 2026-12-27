#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#include <time.h>
#endif

typedef struct {
    TaskFunction_t fn;
    void          *arg;
    uint16_t       stack_words;
#ifdef _WIN32
    HANDLE         thread;
#else
    pthread_t      thread;
#endif
} sim_task_t;

#define MAX_SIM_TASKS 16
static sim_task_t *s_tasks[MAX_SIM_TASKS];
static size_t      s_task_count = 0;
static volatile BaseType_t s_sched_state = taskSCHEDULER_NOT_STARTED;

#ifdef _WIN32
static DWORD WINAPI task_trampoline(LPVOID param) {
    sim_task_t *t = (sim_task_t *)param;
    t->fn(t->arg);
    return 0;
}
#else
static void *task_trampoline(void *param) {
    sim_task_t *t = (sim_task_t *)param;
    t->fn(t->arg);
    return NULL;
}
#endif

BaseType_t xTaskCreate(TaskFunction_t fn,
                       const char *name,
                       uint16_t stack_words,
                       void *arg,
                       UBaseType_t priority,
                       TaskHandle_t *out_handle) {
    (void)name;
    (void)priority;
    if (!fn || s_task_count >= MAX_SIM_TASKS) {
        return pdFAIL;
    }

    sim_task_t *t = (sim_task_t *)calloc(1, sizeof(sim_task_t));
    if (!t) {
        return pdFAIL;
    }
    t->fn          = fn;
    t->arg         = arg;
    t->stack_words = stack_words;
    s_tasks[s_task_count++] = t;

    if (out_handle) {
        *out_handle = (TaskHandle_t)t;
    }
    return pdPASS;
}

void vTaskStartScheduler(void) {
    s_sched_state = taskSCHEDULER_RUNNING;

    for (size_t i = 0; i < s_task_count; ++i) {
#ifdef _WIN32
        s_tasks[i]->thread = CreateThread(NULL, 0, task_trampoline, s_tasks[i], 0, NULL);
#else
        pthread_create(&s_tasks[i]->thread, NULL, task_trampoline, s_tasks[i]);
#endif
    }

    /* Block main thread indefinitely while simulated tasks run */
    for (;;) {
        vTaskDelay(1000);
    }
}

void vTaskDelay(TickType_t ticks) {
#ifdef _WIN32
    Sleep(ticks);
#else
    struct timespec ts;
    ts.tv_sec  = (time_t)(ticks / 1000U);
    ts.tv_nsec = (long)((ticks % 1000U) * 1000000UL);
    nanosleep(&ts, NULL);
#endif
}

BaseType_t xTaskGetSchedulerState(void) {
    return s_sched_state;
}

UBaseType_t uxTaskGetStackHighWaterMark(TaskHandle_t task) {
    sim_task_t *t = (sim_task_t *)task;
    return t ? (UBaseType_t)(t->stack_words / 2U) : 256U;
}

size_t xPortGetFreeHeapSize(void) {
    return 65536U;
}

#ifdef _WIN32
SemaphoreHandle_t xSemaphoreCreateMutex(void) {
    CRITICAL_SECTION *cs = (CRITICAL_SECTION *)malloc(sizeof(CRITICAL_SECTION));
    if (cs) {
        InitializeCriticalSection(cs);
    }
    return (SemaphoreHandle_t)cs;
}

BaseType_t xSemaphoreTake(SemaphoreHandle_t sem, TickType_t timeout_ticks) {
    (void)timeout_ticks;
    if (!sem) return pdFALSE;
    EnterCriticalSection((CRITICAL_SECTION *)sem);
    return pdTRUE;
}

BaseType_t xSemaphoreGive(SemaphoreHandle_t sem) {
    if (!sem) return pdFALSE;
    LeaveCriticalSection((CRITICAL_SECTION *)sem);
    return pdTRUE;
}
#else
SemaphoreHandle_t xSemaphoreCreateMutex(void) {
    pthread_mutex_t *mtx = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
    if (mtx) {
        pthread_mutex_init(mtx, NULL);
    }
    return (SemaphoreHandle_t)mtx;
}

BaseType_t xSemaphoreTake(SemaphoreHandle_t sem, TickType_t timeout_ticks) {
    (void)timeout_ticks;
    if (!sem) return pdFALSE;
    return (pthread_mutex_lock((pthread_mutex_t *)sem) == 0) ? pdTRUE : pdFALSE;
}

BaseType_t xSemaphoreGive(SemaphoreHandle_t sem) {
    if (!sem) return pdFALSE;
    return (pthread_mutex_unlock((pthread_mutex_t *)sem) == 0) ? pdTRUE : pdFALSE;
}
#endif
