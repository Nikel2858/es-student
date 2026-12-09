#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
    void *ctx;
    bool (*spi_write)(void *ctx, const uint8_t *data, size_t len);
    bool (*spi_read)(void *ctx, uint8_t *buf, size_t len);
    void (*gpio_set)(void *ctx, uint8_t pin, bool level);
} pif_t;
