cmake_minimum_required(VERSION 3.15)
project(host-tests C)

add_executable(test-bme280 ${CMAKE_SOURCE_DIR}/test-bme280.c ${CMAKE_SOURCE_DIR}/../libs/bme280-driver/bme280-driver.c bme280-model.c)
target_include_directories(test-bme280 PRIVATE ${CMAKE_SOURCE_DIR}/../libs/bme280-driver ${CMAKE_SOURCE_DIR}/host-tests)

enable_testing()
add_test(NAME bme280-stage-1-init COMMAND test-bme280)
add_test(NAME bme280-stage-1-init-wrong-device COMMAND test-bme280)
add_test(NAME bme280-stage-1-check-id COMMAND test-bme280)
add_test(NAME bme280-stage-1-read-id COMMAND test-bme280)
add_test(NAME bme280-stage-1-read-before-init COMMAND test-bme280)
