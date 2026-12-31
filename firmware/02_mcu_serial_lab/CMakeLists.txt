cmake_minimum_required(VERSION 3.13...3.27)

set(PICO_BOARD shrike_lite CACHE STRING "Target board")
set(PICO_BOARD_HEADER_DIRS "${CMAKE_CURRENT_LIST_DIR}/../boards" CACHE STRING
    "Directory containing shrike_lite.h")

include("${CMAKE_CURRENT_LIST_DIR}/../pico_sdk_import.cmake")

project(shrike_mcu_serial_lab CXX C ASM)
pico_sdk_init()

find_package(Python3 COMPONENTS Interpreter REQUIRED)

set(bitstream_file
    "${CMAKE_CURRENT_LIST_DIR}/../../fpga/00_led_blink/bitstream/led_blink.bin")
set(generated_dir "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(generated_header "${generated_dir}/fpga_bitstream.hpp")
set(embed_script "${CMAKE_CURRENT_LIST_DIR}/../../tools/embed_bitstream.py")

add_custom_command(
    OUTPUT "${generated_header}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${generated_dir}"
    COMMAND "${Python3_EXECUTABLE}" "${embed_script}"
            --input "${bitstream_file}"
            --output "${generated_header}"
    DEPENDS "${bitstream_file}" "${embed_script}"
    COMMENT "Embedding FPGA bitstream"
    VERBATIM
)

add_executable(shrike_mcu_serial_lab
    src/main.cpp
    ../common/shrike_lite.cpp
    "${generated_header}"
)
target_compile_features(shrike_mcu_serial_lab PRIVATE cxx_std_17)
target_include_directories(shrike_mcu_serial_lab PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/src"
    "${generated_dir}"
    "${CMAKE_CURRENT_LIST_DIR}/../common"
)
target_link_libraries(shrike_mcu_serial_lab PRIVATE
    pico_stdlib
    pico_bootrom
    hardware_gpio
    hardware_spi
    pico_stdio_usb
)

pico_enable_stdio_usb(shrike_mcu_serial_lab 1)
pico_enable_stdio_uart(shrike_mcu_serial_lab 0)

pico_set_program_name(shrike_mcu_serial_lab "shrike_mcu_serial_lab")
pico_set_program_version(shrike_mcu_serial_lab "0.2.0")
pico_add_extra_outputs(shrike_mcu_serial_lab)
