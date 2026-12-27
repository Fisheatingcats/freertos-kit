#include "app_main.h"

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_led.h"
#include "fw_log.h"

void app_heartbeat_task(void *arg) {
    (void)arg;
    uint32_t beat = 0U;

    for (;;) {
        bsp_led_toggle(BSP_LED_BLUE);
        beat++;
        LOG_I("BEAT", "tick #%lu (vTaskDelay yields CPU cleanly)", (unsigned long)beat);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
