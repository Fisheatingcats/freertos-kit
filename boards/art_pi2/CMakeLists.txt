# Board layer for RT-Thread ART-Pi2 (STM32H7R7L8H6, Cortex-M7 @ up to 600MHz)
# Notice: All STM32 HAL / CMSIS include paths are strictly PRIVATE to bsp_board!

set(THIRD_PARTY_DIR "${CMAKE_SOURCE_DIR}/third_party")
set(FREERTOS_DIR    "${THIRD_PARTY_DIR}/FreeRTOS-Kernel")
set(CMSIS_CORE_DIR  "${THIRD_PARTY_DIR}/cmsis-core")
set(CMSIS_DEV_DIR   "${THIRD_PARTY_DIR}/cmsis-device-h7rs")
set(HAL_DIR         "${THIRD_PARTY_DIR}/stm32h7rsxx-hal-driver")

foreach(_dep IN ITEMS FREERTOS_DIR CMSIS_CORE_DIR CMSIS_DEV_DIR HAL_DIR)
    if(NOT EXISTS "${${_dep}}")
        message(FATAL_ERROR
            "Missing third-party dependency: ${${_dep}}\n"
            "Run `python3 cmake/fetch_deps.py` first to download FreeRTOS-Kernel and STM32H7RS SDKs."
        )
    endif()
endforeach()

#------------------------------------------------------------------------------
# 1. FreeRTOS-Kernel (Cortex-M7 GCC port + heap_4)
#    Config header lives cleanly in ${CMAKE_SOURCE_DIR}/config/FreeRTOSConfig.h
#------------------------------------------------------------------------------
add_library(freertos_kernel STATIC
    ${FREERTOS_DIR}/croutine.c
    ${FREERTOS_DIR}/event_groups.c
    ${FREERTOS_DIR}/list.c
    ${FREERTOS_DIR}/queue.c
    ${FREERTOS_DIR}/stream_buffer.c
    ${FREERTOS_DIR}/tasks.c
    ${FREERTOS_DIR}/timers.c
    ${FREERTOS_DIR}/portable/MemMang/heap_4.c
    ${FREERTOS_DIR}/portable/GCC/ARM_CM7/r0p1/port.c
)

target_include_directories(freertos_kernel PUBLIC
    ${CMAKE_SOURCE_DIR}/config
    ${FREERTOS_DIR}/include
    ${FREERTOS_DIR}/portable/GCC/ARM_CM7/r0p1
)

#------------------------------------------------------------------------------
# 2. ART-Pi2 BSP + Minimal STM32H7RS HAL (PRIVATE hardware details!)
#------------------------------------------------------------------------------
set(STARTUP_FILE "${CMSIS_DEV_DIR}/Source/Templates/gcc/startup_stm32h7r7xx.s")
if(NOT EXISTS "${STARTUP_FILE}")
    file(GLOB STARTUP_CANDIDATES "${CMSIS_DEV_DIR}/Source/Templates/gcc/startup_stm32h7r7*.s")
    list(GET STARTUP_CANDIDATES 0 STARTUP_FILE)
endif()

# Startup and interrupt handlers are built as an OBJECT library so the linker
# ALWAYS includes our strong IRQ/HardFault handlers instead of weak defaults in .a archives!
add_library(bsp_board_vectors OBJECT
    ${STARTUP_FILE}
    ${CMAKE_CURRENT_SOURCE_DIR}/stm32h7rsxx_it.c
)

target_include_directories(bsp_board_vectors PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMSIS_CORE_DIR}/Include
    ${CMSIS_DEV_DIR}/Include
    ${HAL_DIR}/Inc
)

target_compile_definitions(bsp_board_vectors PRIVATE
    USE_HAL_DRIVER
    STM32H7R7xx
)

add_library(bsp_board STATIC
    ${CMSIS_DEV_DIR}/Source/Templates/system_stm32h7rsxx.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_cortex.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_rcc.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_rcc_ex.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_pwr.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_pwr_ex.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_gpio.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_tim.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_tim_ex.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_uart.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_uart_ex.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_dma.c
    ${HAL_DIR}/Src/stm32h7rsxx_hal_dma_ex.c
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp_board.c
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp_led.c
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp_uart.c
)

# PUBLIC: only chip-agnostic bsp_api headers are visible to app/ and middleware/
target_link_libraries(bsp_board PUBLIC bsp_api)
target_sources(bsp_board INTERFACE $<TARGET_OBJECTS:bsp_board_vectors>)

# PRIVATE: STM32 HAL & CMSIS headers stay strictly inside boards/art_pi2!
target_include_directories(bsp_board PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMSIS_CORE_DIR}/Include
    ${CMSIS_DEV_DIR}/Include
    ${HAL_DIR}/Inc
)

target_compile_definitions(bsp_board PRIVATE
    USE_HAL_DRIVER
    STM32H7R7xx
)

# Attach STM32H7R7 64KB internal Boot Flash linker script to final executable
target_link_options(bsp_board INTERFACE
    -T${CMAKE_CURRENT_SOURCE_DIR}/stm32h7r7_bootflash.ld
)
