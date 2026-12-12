# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(PinTest C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(PinTest PinTest.cpp )

pico_set_program_name(PinTest "PinTest")
pico_set_program_version(PinTest "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(PinTest 0)
pico_enable_stdio_usb(PinTest 1)

# Add the standard library to the build
target_link_libraries(PinTest
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(PinTest PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

# Add any user requested libraries
target_link_libraries(PinTest 
        hardware_clocks
        pico_status_led
        )

pico_add_extra_outputs(PinTest)

# Interactive version: turn single pins on and off with commands over USB serial.

add_executable(PinCmd PinCmd.cpp )

pico_set_program_name(PinCmd "PinCmd")
pico_set_program_version(PinCmd "0.1")

pico_enable_stdio_uart(PinCmd 0)
pico_enable_stdio_usb(PinCmd 1)

target_link_libraries(PinCmd
        pico_stdlib
        pico_status_led
        )

pico_add_extra_outputs(PinCmd)
