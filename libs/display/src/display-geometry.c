#include "display/display-geometry.h"
#include "display/display.h"

bool display_pixel(const display_mif_t *d, int32_t x, int32_t y, uint32_t rgb888)
{
    return display_contains(d, x, y, 1, 1) && d->fill(d->context, x, y, 1, 1, rgb888);
}

bool display_line(const display_mif_t *d, int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t rgb888)
{
    int32_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int32_t sx = (x0 < x1) ? 1 : -1;
    int32_t dy = -((y1 > y0) ? (y1 - y0) : (y0 - y1));
    int32_t sy = (y0 < y1) ? 1 : -1;
    int32_t err = dx + dy;
    while (1) {
        if (!display_pixel(d, x0, y0, rgb888)) return false;
        if (x0 == x1 && y0 == y1) break;
        int32_t e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
    return true;
}

bool display_rect(const display_mif_t *d, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t rgb888)
{
    if (!display_contains(d, x, y, w, h)) return false;
    if (!d->fill(d->context, x, y, w, 1, rgb888)) return false;
    if (!d->fill(d->context, x, y + h - 1, w, 1, rgb888)) return false;
    if (h > 2) {
        if (!d->fill(d->context, x, y + 1, 1, h - 2, rgb888)) return false;
        if (!d->fill(d->context, x + w - 1, y + 1, 1, h - 2, rgb888)) return false;
    }
    return true;
}

bool display_frect(const display_mif_t *d, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t rgb888)
{
    if (!display_contains(d, x, y, w, h)) return false;
    return d->fill(d->context, x, y, w, h, rgb888);
}
