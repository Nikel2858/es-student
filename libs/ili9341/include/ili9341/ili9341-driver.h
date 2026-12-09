#pragma once
#include "interfaces/pif.h"
#include "mif/display-mif.h"
#include <stdint.h>
#include <stdbool.h>

#define ILI9341_WIDTH 240
#define ILI9341_HEIGHT 320

typedef struct {
    pif_t pif;
    display_mif_t mif;
} ili9341_t;

bool ili9341_start(ili9341_t *d);
void ili9341_backlight(ili9341_t *d, bool on);
bool ili9341_read_id(ili9341_t *d, uint16_t *id);
bool ili9341_bus_test(ili9341_t *d);
const display_mif_t *ili9341_mif(ili9341_t *d);
