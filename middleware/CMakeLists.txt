add_library(middleware STATIC
    ringbuffer/ringbuffer.c
    log/fw_log.c
)

target_include_directories(middleware PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/ringbuffer
    ${CMAKE_CURRENT_SOURCE_DIR}/log
)

target_link_libraries(middleware PUBLIC
    bsp_api
    freertos_kernel
)
