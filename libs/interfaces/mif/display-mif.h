#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
    void *context;
    uint16_t width;
    uint16_t height;
    bool (*write)(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, const uint32_t *pixels);
    bool (*fill)(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t rgb888);
} display_mif_t;
