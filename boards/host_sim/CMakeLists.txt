# Native Host Simulator board (runs the exact same app/ & middleware/ on Ubuntu or Windows!)

find_package(Threads REQUIRED)

add_library(freertos_kernel STATIC
    freertos_sim/freertos_sim.c
)

target_include_directories(freertos_kernel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/freertos_sim
)

target_link_libraries(freertos_kernel PUBLIC
    Threads::Threads
)

add_library(bsp_board STATIC
    bsp_host.c
)

target_link_libraries(bsp_board PUBLIC bsp_api)
