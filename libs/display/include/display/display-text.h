#pragma once
#include "mif/display-mif.h"
#include <stdint.h>
#include <stdbool.h>

bool disp_text(const display_mif_t *d, int32_t x, int32_t y, uint32_t color, uint32_t bg, const char *text);
