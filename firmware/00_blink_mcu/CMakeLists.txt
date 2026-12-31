cmake_minimum_required(VERSION 3.13...3.27)

set(PICO_BOARD shrike_lite CACHE STRING "Target board")
set(PICO_BOARD_HEADER_DIRS "${CMAKE_CURRENT_LIST_DIR}/../boards" CACHE STRING
    "Directory containing shrike_lite.h")

include("${CMAKE_CURRENT_LIST_DIR}/../pico_sdk_import.cmake")

project(shrike_blink_mcu CXX C ASM)
pico_sdk_init()

add_executable(shrike_blink_mcu
    src/main.cpp
)
target_compile_features(shrike_blink_mcu PRIVATE cxx_std_17)
target_link_libraries(shrike_blink_mcu PRIVATE
    pico_stdlib
    hardware_gpio
)

pico_set_program_name(shrike_blink_mcu "shrike_blink_mcu")
pico_set_program_version(shrike_blink_mcu "0.1.0")
pico_add_extra_outputs(shrike_blink_mcu)
