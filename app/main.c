#include "bsp_board.h"
#include "app_main.h"

int main(void) {
    /* 1. Initialize hardware (clocks, caches, console UART, LEDs) */
    bsp_board_init();

    /* 2. Hand control to the hardware-agnostic application layer */
    app_start();

    /* Should never return once the RTOS scheduler is running */
    for (;;) {
    }
}
