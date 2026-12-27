#ifndef BSP_LED_H
#define BSP_LED_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BSP_LED_RED  = 0,
    BSP_LED_BLUE = 1,
    BSP_LED_COUNT
} bsp_led_id_t;

void bsp_led_init(void);
void bsp_led_set(bsp_led_id_t id, bool on);
void bsp_led_toggle(bsp_led_id_t id);

#ifdef __cplusplus
}
#endif

#endif /* BSP_LED_H */
