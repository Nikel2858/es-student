#pragma once
#include <stdint.h>
#include "pico/unique_id.h"

typedef struct {
    char board_type[16];
    char serial_number[PICO_UNIQUE_BOARD_ID_SIZE_BYTES * 2 + 1];
    uint32_t manufacturer;
    uint32_t part;
    uint32_t revision;
    char sdk_version[16];
} device_info_t;

void device_get_info(device_info_t *info);
