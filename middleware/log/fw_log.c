#include "fw_log.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

#include "bsp_time.h"
#include "bsp_uart.h"

static SemaphoreHandle_t s_log_mutex = NULL;

static const char *level_str(fw_log_level_t level) {
    switch (level) {
        case FW_LOG_LEVEL_ERR:  return "E";
        case FW_LOG_LEVEL_WARN: return "W";
        case FW_LOG_LEVEL_INFO: return "I";
        default:                return "D";
    }
}

void fw_log_init(void) {
    if (s_log_mutex == NULL) {
        s_log_mutex = xSemaphoreCreateMutex();
    }
}

void fw_log_printf(fw_log_level_t level, const char *tag, const char *fmt, ...) {
    char line[192];
    uint32_t now_ms = bsp_time_ms();

    int prefix_len = snprintf(
        line,
        sizeof(line),
        "[%08lu][%s][%s] ",
        (unsigned long)now_ms,
        level_str(level),
        tag ? tag : "SYS"
    );
    if (prefix_len < 0) {
        return;
    }

    size_t offset = (size_t)prefix_len;
    if (offset >= sizeof(line) - 3U) {
        offset = sizeof(line) - 3U;
    }

    va_list args;
    va_start(args, fmt);
    int body_len = vsnprintf(line + offset, sizeof(line) - offset - 2U, fmt, args);
    va_end(args);

    if (body_len > 0) {
        offset += (size_t)body_len;
        if (offset > sizeof(line) - 3U) {
            offset = sizeof(line) - 3U;
        }
    }

    line[offset++] = '\r';
    line[offset++] = '\n';

    bool locked = false;
    if ((s_log_mutex != NULL) && (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING)) {
        locked = (xSemaphoreTake(s_log_mutex, pdMS_TO_TICKS(50)) == pdTRUE);
    }

    (void)bsp_uart_console_write((const uint8_t *)line, offset);

    if (locked) {
        (void)xSemaphoreGive(s_log_mutex);
    }
}
