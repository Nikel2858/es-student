#include "api-parser/api-parser.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>

bool parse_decimal(const char *text, uint32_t max, uint32_t *value)
{
    if (!text || *text == '+' || *text == '-') return false;
    char *end; errno = 0;
    unsigned long v = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE || v > max) return false;
    *value = (uint32_t)v;
    return true;
}

bool parse_hex_color(const char *text, uint32_t *rgb)
{
    if (!text || strlen(text) != 8 || text[0] != '0' || text[1] != 'x') return false;
    char *end; errno = 0;
    unsigned long v = strtoul(text, &end, 16);
    if (end == text || *end != '\0' || errno == ERANGE) return false;
    *rgb = (uint32_t)v;
    return true;
}

bool api_parse_coordinate(const char *text, int32_t *value)
{
    if (!text || *text < '0' || *text > '9') return false;
    char *end; errno = 0;
    unsigned long v = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE) return false;
    if (v > 65535UL) return false;
    *value = (int32_t)v;
    return true;
}

bool api_parse_color(const char *text, uint32_t *rgb888) { return parse_hex_color(text, rgb888); }

bool api_parse_pixel(const command_t *cmd, int32_t *x, int32_t *y, uint32_t *color)
{
    if (cmd->argc != 3) return false;
    return api_parse_coordinate(cmd->argv[0], x)
        && api_parse_coordinate(cmd->argv[1], y)
        && api_parse_color(cmd->argv[2], color);
}

bool api_parse_shape(const command_t *cmd, int32_t *x, int32_t *y, int32_t *w, int32_t *h, uint32_t *color)
{
    if (cmd->argc != 5) return false;
    return api_parse_coordinate(cmd->argv[0], x)
        && api_parse_coordinate(cmd->argv[1], y)
        && api_parse_coordinate(cmd->argv[2], w)
        && api_parse_coordinate(cmd->argv[3], h)
        && api_parse_color(cmd->argv[4], color);
}

bool api_parse_text(const command_t *cmd, int32_t *x, int32_t *y, uint32_t *color, uint32_t *bg, const char **text)
{
    if (cmd->argc != 5) return false;
    return api_parse_coordinate(cmd->argv[0], x)
        && api_parse_coordinate(cmd->argv[1], y)
        && api_parse_color(cmd->argv[2], color)
        && api_parse_color(cmd->argv[3], bg)
        && (*text = cmd->argv[4]) != NULL;
}
