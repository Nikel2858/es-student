add_library(ili9341 STATIC src/ili9341-bus.c src/ili9341-driver.c)
target_include_directories(ili9341 PUBLIC include)
target_link_libraries(ili9341 PRIVATE interfaces pico_stdlib)
