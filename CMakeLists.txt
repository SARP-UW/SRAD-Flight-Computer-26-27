cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME SARP_SRAD_Flight_Computer)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME}
    App/Utils/Inc/baro_estimate_altitude.h
    App/Utils/Src/baro_estimate_altitude.c
    App/Utils/Inc/pinout.h
    App/Utils/Inc/init_gpio.h
    App/Utils/Src/init_gpio.c
    App/Utils/Inc/pyro.h
    App/Utils/Src/pyro.c
    App/Utils/Inc/linear_regression.h
    App/Utils/Src/linear_regression.c
    App/Sensors/Inc/ms5611.h
    App/Sensors/Src/ms5611.c
    App/Sensors/Inc/bmi088.h
    App/Sensors/Src/bmi088.c
    App/Devices/Inc/w25q128jv.h
    App/Devices/Src/w25q128jv.c
    App/Devices/Inc/led.h
    App/Devices/Src/led.c
    App/Devices/Inc/buzzer.h
    App/Devices/Src/buzzer.c
    App/Devices/Inc/extern_flash.h
    App/Devices/Src/extern_flash.c
    App/States/Inc/pre_flight.h
    App/States/Src/pre_flight.c
    App/States/Inc/ascent.h
    App/States/Src/ascent.c
    App/States/Inc/descent.h
    App/States/Src/descent.c
    App/States/Inc/idle_descent.h
    App/States/Src/idle_descent.c
    App/States/Inc/post_flight.h
    App/States/Src/post_flight.c
    App/States/Inc/state_machine.h
    App/States/Src/state_machine.c
    App/States/Inc/states.h
    App/Utils/Src/kalman_filter.c
    App/States/Inc/safe.h
    App/States/Src/safe.c
    App/Utils/Inc/matrix.h
    App/Utils/Src/matrix.c
    App/Utils/Inc/low_pass_filter.h
    App/Utils/Src/low_pass_filter.c
    App/Utils/Inc/cli.h
    App/Utils/Src/cli.c
    Core/Inc/main.h
    Core/Src/main.c
    App/Utils/Src/timer_callbacks.c
    App/Utils/Inc/linear_regression.h)

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_CURRENT_SOURCE_DIR}/App/Sensors/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/App/Devices/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/App/States/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/App/Utils/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/App/Config
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Inc
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)

# ** USER DEFINED COMMANDS **
# # Add project symbols (macros) - user defined
# target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
#     $<$<CONFIG:Debug>:DEBUG_MODE=1>
#     $<$<NOT:$<CONFIG:Debug>>:DEBUG_MODE=0>
# )

# Enable float support in printf and scanf (newlib-nano)
target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    -u _printf_float
    # -u _scanf_float   # only if we use sscanf with %f
)