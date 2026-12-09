#pragma once
#include "interfaces/pif.h"
#include "mif/display-mif.h"
typedef struct {
    pif_t pif;
    const display_mif_t *display;
} middleware_t;
const middleware_t *middleware_init(pif_t pif);
