#include "app_main.h"

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_time.h"
#include "fw_log.h"
#include "ringbuffer.h"

void app_monitor_task(void *arg) {
    (void)arg;

    /* Quick self-check of chip-agnostic middleware ringbuffer */
    uint8_t storage[16];
    ringbuffer_t rb;
    uint8_t sample[4] = { 0xA5, 0x5A, 0x01, 0x02 };
    uint8_t readback[4] = { 0 };
    if (ringbuffer_init(&rb, storage, sizeof(storage))) {
        (void)ringbuffer_write(&rb, sample, sizeof(sample));
        size_t n = ringbuffer_read(&rb, readback, sizeof(readback));
        LOG_I("MON", "ringbuffer self-test: %s (%lu bytes)",
              (n == 4U && readback[0] == 0xA5 && readback[3] == 0x02) ? "PASS" : "FAIL",
              (unsigned long)n);
    }

    for (;;) {
        UBaseType_t beat_hwm = g_heartbeat_task_handle
            ? uxTaskGetStackHighWaterMark(g_heartbeat_task_handle) : 0;
        UBaseType_t mon_hwm  = uxTaskGetStackHighWaterMark(NULL);

        LOG_I("MON",
              "uptime=%lums | free_heap=%luB | stack_free(words): beat=%lu, mon=%lu",
              (unsigned long)bsp_time_ms(),
              (unsigned long)xPortGetFreeHeapSize(),
              (unsigned long)beat_hwm,
              (unsigned long)mon_hwm);

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
