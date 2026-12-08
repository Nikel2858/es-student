#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
    uint8_t regs[256];
} bme280_model_t;

void bme280_model_init(bme280_model_t *model);
bool bme280_model_read(void *interface, uint8_t reg, uint8_t *buffer, size_t length);
void bme280_model_log(void *interface, const char *message);
