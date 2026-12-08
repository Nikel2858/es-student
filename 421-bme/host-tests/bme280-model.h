#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
    uint8_t regs[256];
    uint64_t time;
} bme280_model_t;

void bme280_model_init(bme280_model_t *model);
bool bme280_model_read(void *interface, uint8_t reg, uint8_t *buffer, size_t length);
bool bme280_model_write(void *interface, uint8_t reg, const uint8_t *data, size_t size);
uint64_t bme280_model_time_us(void *interface);
void bme280_model_log(void *interface, const char *message);
