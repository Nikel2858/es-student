#include "api-parser.h"
#include <errno.h>
#include <stdlib.h>

bool parse_decimal(const char *text, uint32_t max, uint32_t *value)
{
    if (!text || *text == '+' || *text == '-') return false;
    char *end;
    errno = 0;
    unsigned long v = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE || v > max) return false;
    *value = (uint32_t)v;
    return true;
}
