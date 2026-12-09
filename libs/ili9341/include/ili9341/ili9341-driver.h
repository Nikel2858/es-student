#pragma once
#include "interfaces/pif.h"
#include <stdint.h>
#include <stdbool.h>
typedef struct { pif_t pif; } ili9341_t;
void ili9341_init(ili9341_t *d, pif_t pif);
void ili9341_backlight(ili9341_t *d, bool on);
bool ili9341_read_id(ili9341_t *d, uint16_t *id);
bool ili9341_bus_test(ili9341_t *d);
