add_executable(freertos-kit
    main.c
    app_main.c
    app_heartbeat.c
    app_monitor.c
)

# App ONLY sees public bsp_api + middleware + freertos_kernel.
# It CANNOT #include "stm32h7rsxx_hal.h" because HAL is PRIVATE to boards/art_pi2!
target_link_libraries(freertos-kit PRIVATE
    bsp_board
    middleware
    freertos_kernel
)

# Generate .bin / .hex / .map + size report for cross-compiled MCU targets
if(CMAKE_CROSSCOMPILING)
    set_target_properties(freertos-kit PROPERTIES
        SUFFIX ".elf"
    )
    target_link_options(freertos-kit PRIVATE
        -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/freertos-kit.map
    )
    add_custom_command(TARGET freertos-kit POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:freertos-kit> ${CMAKE_CURRENT_BINARY_DIR}/freertos-kit.bin
        COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:freertos-kit> ${CMAKE_CURRENT_BINARY_DIR}/freertos-kit.hex
        COMMAND ${CMAKE_SIZE} --format=berkeley $<TARGET_FILE:freertos-kit>
        COMMENT "Generating .bin / .hex and memory footprint for ${BOARD}"
    )
endif()
