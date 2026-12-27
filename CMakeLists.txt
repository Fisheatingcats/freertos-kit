cmake_minimum_required(VERSION 3.22)

project(freertos-kit C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Select target board: "art_pi2" or "host_sim"
set(BOARD "art_pi2" CACHE STRING "Target board name under boards/")
message(STATUS "[freertos-kit] Target BOARD = ${BOARD}")
message(STATUS "[freertos-kit] Build Type   = ${CMAKE_BUILD_TYPE}")

# 1. Public hardware-agnostic BSP interface (headers only)
add_library(bsp_api INTERFACE)
target_include_directories(bsp_api INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp/include
)

# 2. Board implementation (supplies concrete `bsp_board` + `freertos_kernel` targets)
set(BOARD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/boards/${BOARD}")
if(NOT EXISTS "${BOARD_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "Board '${BOARD}' not found at ${BOARD_DIR}")
endif()
add_subdirectory("${BOARD_DIR}")

# 3. Chip-agnostic middleware (pure C)
add_subdirectory(middleware)

# 4. Hardware-agnostic application layer (cannot see HAL/CMSIS headers!)
add_subdirectory(app)
