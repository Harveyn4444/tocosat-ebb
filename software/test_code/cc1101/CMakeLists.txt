 cmake_minimum_required(VERSION 3.18)

include(pico_sdk_import.cmake)

# Replace PROJECT_NAME
project(cc1101 C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/libs/RadioLib" "${CMAKE_CURRENT_BINARY_DIR}/RadioLib")

add_executable(${PROJECT_NAME}
    cc1101.c
    inc/config.c
    inc/adc.c
    inc/pcf8523.c
    inc/nmea.c
    inc/mpu6050.c
    inc/ina219.c
    inc/ads1115.c
    inc/cc1101Radiolib.cpp
    
    app/app_startup.c
    app/app_housekeeping.c

    libs/pico-lm75/lm75.c
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/RadioLib/src/hal/RPiPico/PicoHal.cpp"
   )
   
target_compile_definitions(${PROJECT_NAME} PUBLIC RADIOLIB_BUILD_RPI_PICO)


target_include_directories(${PROJECT_NAME} PRIVATE
    inc
    app
    )

target_link_libraries(${PROJECT_NAME}
     pico_stdlib
     hardware_adc
     hardware_i2c
     hardware_spi

     hardware_pwm
     pico_multicore
     RadioLib
    )

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

pico_add_extra_outputs(${PROJECT_NAME})