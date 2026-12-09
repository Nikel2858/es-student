#pragma once
#include <stdbool.h>
typedef void (*gpio_set_t)(void *ctx, uint8_t pin, bool level);
