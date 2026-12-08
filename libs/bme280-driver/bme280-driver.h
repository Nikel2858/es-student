#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    BME280_OK = 0,
    BME280_BAD_ARGUMENT,
    BME280_IO_ERROR,
    BME280_WRONG_DEVICE,
    BME280_TIMEOUT,
    BME280_UNIMPLEMENTED,
    BME280_NOT_INITIALIZED,
} bme280_status_t;

typedef bool (*bme280_read_fn)(void *interface, uint8_t reg, uint8_t *buffer, size_t length);
typedef void (*bme280_log_fn)(void *interface, const char *message);

typedef struct {
    void *interface;
    bme280_read_fn read;
    bme280_log_fn log;
    bool _init;
    bool ready;
} bme280_t;

bme280_status_t bme280_init(bme280_t *sensor);
bme280_status_t bme280_check_id(bme280_t *sensor);
bme280_status_t bme280_read_reg(bme280_t *sensor, uint8_t reg, uint8_t *buffer, size_t length);
bme280_status_t bme280_write_reg(bme280_t *sensor, uint8_t reg, uint8_t value);
bme280_status_t bme280_measure_raw(bme280_t *sensor);
bme280_status_t bme280_measure(bme280_t *sensor);
