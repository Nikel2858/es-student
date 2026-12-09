#include "ui/ui.h"
#include "display/display-geometry.h"
#include "display/display-text.h"
#include <stdint.h>

bool ui_bands(const display_mif_t *display)
{
    uint16_t w = display->width;
    uint16_t h = display->height;
    int32_t w1 = w / 3;
    int32_t w2 = w / 3;
    int32_t w3 = w - w1 - w2;
    return display_frect(display, 0, 0, w1, h, 0xFF0000)
        && display_frect(display, w1, 0, w2, h, 0x00FF00)
        && display_frect(display, w1 + w2, 0, w3, h, 0x0000FF);
}

bool ui_es(const display_mif_t *display)
{
    if (!display_frect(display, 0, 250, 240, 40, 0x000000)) return false;
    return disp_text(display, 10, 255, 0xFFFFFF, 0x000000, "ES  ant-lab.ru");
}
