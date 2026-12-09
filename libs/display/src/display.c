#include "display/display.h"
void display_screen(const display_mif_t *d, uint32_t rgb888)
{
    d->fill(d->context, 0, 0, d->width, d->height, rgb888);
}
bool display_contains(const display_mif_t *d, int32_t x, int32_t y, int32_t w, int32_t h)
{
    return x >= 0 && y >= 0 && w > 0 && h > 0 && x + w <= d->width && y + h <= d->height;
}
