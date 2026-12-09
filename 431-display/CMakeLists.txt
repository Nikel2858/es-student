cmake_minimum_required(VERSION 3.15)
set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)
include(pico_sdk_import.cmake)
project(431_display C CXX ASM)
pico_sdk_init()
add_compile_options(-Wall)

add_subdirectory(../libs/stdio-text-protocol stdio-text-protocol)
add_subdirectory(../libs/api api)
add_subdirectory(../libs/interfaces interfaces)
add_subdirectory(../libs/ili9341 ili9341)
add_subdirectory(../libs/display display)

add_executable(${PROJECT_NAME}
    main.c api-callbacks.c api-parser/api-parser.c middleware/middleware.c platform/platform.c ui/ui.c)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/api-parser
    ${CMAKE_CURRENT_SOURCE_DIR}/interfaces
    ${CMAKE_CURRENT_SOURCE_DIR}/middleware
    ${CMAKE_CURRENT_SOURCE_DIR}/platform
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/display/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/interfaces
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/interfaces/mif
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    api stdio-text-protocol interfaces ili9341 display pico_stdlib hardware_spi hardware_gpio)

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_add_extra_outputs(${PROJECT_NAME})
