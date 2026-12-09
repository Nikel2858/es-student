#pragma once
#include "mif/display-mif.h"

void display_screen(const display_mif_t *display, uint32_t rgb888);
bool display_contains(const display_mif_t *display, int32_t x, int32_t y, int32_t w, int32_t h);
