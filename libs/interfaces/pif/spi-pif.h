#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef bool (*spi_write_t)(void *ctx, const uint8_t *data, size_t len);
typedef bool (*spi_read_t)(void *ctx, uint8_t *buf, size_t len);
