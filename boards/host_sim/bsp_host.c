#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "bsp_board.h"
#include "bsp_led.h"
#include "bsp_time.h"
#include "bsp_uart.h"

#include <stdio.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

static bool s_led_state[BSP_LED_COUNT] = { false, false };

#ifdef _WIN32
static ULONGLONG s_boot_ms = 0;
#else
static struct timespec s_boot_ts;
#endif

void bsp_board_init(void) {
#ifdef _WIN32
    s_boot_ms = GetTickCount64();
#else
    clock_gettime(CLOCK_MONOTONIC, &s_boot_ts);
#endif
    bsp_led_init();
    bsp_uart_console_init(115200U);
}

const char *bsp_board_name(void) {
    return "Host Simulator (Native PC)";
}

void bsp_board_idle_sleep(void) {
#ifdef _WIN32
    Sleep(1);
#else
    struct timespec ts = { 0, 1000000L };
    nanosleep(&ts, NULL);
#endif
}

void bsp_led_init(void) {
    s_led_state[BSP_LED_RED]  = false;
    s_led_state[BSP_LED_BLUE] = false;
}

void bsp_led_set(bsp_led_id_t id, bool on) {
    if (id < BSP_LED_COUNT) {
        s_led_state[id] = on;
    }
}

void bsp_led_toggle(bsp_led_id_t id) {
    if (id < BSP_LED_COUNT) {
        s_led_state[id] = !s_led_state[id];
        printf("[HOST-LED] %s -> %s\n",
               (id == BSP_LED_RED) ? "RED" : "BLUE",
               s_led_state[id] ? "ON" : "OFF");
        fflush(stdout);
    }
}

void bsp_uart_console_init(uint32_t baudrate) {
    (void)baudrate;
}

size_t bsp_uart_console_write(const uint8_t *data, size_t len) {
    size_t written = fwrite(data, 1, len, stdout);
    fflush(stdout);
    return written;
}

uint32_t bsp_time_ms(void) {
#ifdef _WIN32
    return (uint32_t)(GetTickCount64() - s_boot_ms);
#else
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    long sec  = now.tv_sec  - s_boot_ts.tv_sec;
    long nsec = now.tv_nsec - s_boot_ts.tv_nsec;
    return (uint32_t)(sec * 1000L + nsec / 1000000L);
#endif
}
