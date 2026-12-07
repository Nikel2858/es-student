#pragma once

#include <stdint.h>

typedef struct {
    char board_type[16];
    char serial_number[17]; // 16 hex chars + 1 null
    uint32_t manufacturer;
    uint32_t part;
    uint32_t revision;
    char sdk_version[16];
} device_info_t;

void device_get_info(device_info_t *info);
