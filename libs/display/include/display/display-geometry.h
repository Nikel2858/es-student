#pragma once
#include "mif/display-mif.h"
#include <stdint.h>
#include <stdbool.h>

bool display_pixel(const display_mif_t *d, int32_t x, int32_t y, uint32_t rgb888);
bool display_line(const display_mif_t *d, int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t rgb888);
bool display_rect(const display_mif_t *d, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t rgb888);
bool display_frect(const display_mif_t *d, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t rgb888);
