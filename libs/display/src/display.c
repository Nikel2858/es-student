#include "display/display.h"

void display_screen(const display_mif_t *display, uint32_t rgb888)
{
    display->fill(display->context, 0, 0, display->width, display->height, rgb888);
}

bool display_contains(const display_mif_t *display, int32_t x, int32_t y, int32_t w, int32_t h)
{
    return x >= 0 && y >= 0 && w > 0 && h > 0 &&
           x + w <= display->width && y + h <= display->height;
}
