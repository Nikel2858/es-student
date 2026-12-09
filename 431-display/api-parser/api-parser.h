#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "stdio-text-protocol/stdio-text-protocol.h"
bool parse_decimal(const char *text, uint32_t max, uint32_t *value);
bool parse_hex_color(const char *text, uint32_t *rgb);
bool api_parse_coordinate(const char *text, int32_t *value);
bool api_parse_color(const char *text, uint32_t *rgb888);
bool api_parse_pixel(const command_t *cmd, int32_t *x, int32_t *y, uint32_t *color);
bool api_parse_shape(const command_t *cmd, int32_t *x, int32_t *y, int32_t *w, int32_t *h, uint32_t *color);
bool api_parse_text(const command_t *cmd, int32_t *x, int32_t *y, uint32_t *color, uint32_t *bg, const char **text);
