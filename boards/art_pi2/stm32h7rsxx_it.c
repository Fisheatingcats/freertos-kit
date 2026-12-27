#include <stdint.h>
#include "stm32h7rsxx_hal.h"

/*
 * HardFault diagnostic entry:
 * Extracts stacked R0-R3, R12, LR, PC, xPSR from MSP or PSP depending on EXC_RETURN bit 2.
 * Set a breakpoint on hardfault_c_handler() in VSCode Cortex-Debug to inspect exact crash PC!
 */
typedef struct {
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r12;
    uint32_t lr;
    uint32_t pc;
    uint32_t xpsr;
} hardfault_frame_t;

volatile hardfault_frame_t g_last_hardfault;
volatile uint32_t g_last_cfsr = 0U;
volatile uint32_t g_last_hfsr = 0U;
volatile uint32_t g_last_bfar = 0U;

void hardfault_c_handler(uint32_t *stack_ptr) {
    g_last_hardfault.r0   = stack_ptr[0];
    g_last_hardfault.r1   = stack_ptr[1];
    g_last_hardfault.r2   = stack_ptr[2];
    g_last_hardfault.r3   = stack_ptr[3];
    g_last_hardfault.r12  = stack_ptr[4];
    g_last_hardfault.lr   = stack_ptr[5];
    g_last_hardfault.pc   = stack_ptr[6];
    g_last_hardfault.xpsr = stack_ptr[7];

    g_last_cfsr = SCB->CFSR;
    g_last_hfsr = SCB->HFSR;
    g_last_bfar = SCB->BFAR;

    __BKPT(0);
    for (;;) {
    }
}

__attribute__((naked)) void HardFault_Handler(void) {
    __asm volatile(
        "tst lr, #4                 \n"
        "ite eq                     \n"
        "mrseq r0, msp              \n"
        "mrsne r0, psp              \n"
        "b hardfault_c_handler      \n"
    );
}

void NMI_Handler(void)       { for (;;) {} }
void MemManage_Handler(void) { for (;;) {} }
void BusFault_Handler(void)  { for (;;) {} }
void UsageFault_Handler(void){ for (;;) {} }
