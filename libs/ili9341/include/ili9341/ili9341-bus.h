#pragma once
#include "interfaces/pif.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

bool ili9341_bus_write_command(pif_t pif, uint8_t cmd, const uint8_t *data, size_t len);
bool ili9341_bus_read_command(pif_t pif, uint8_t cmd, uint8_t *data, size_t len);
bool ili9341_bus_test_pif(pif_t pif);
