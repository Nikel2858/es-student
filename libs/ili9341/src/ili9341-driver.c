#include "ili9341/ili9341-driver.h"
#include "ili9341/ili9341-bus.h"
#include "pico/stdlib.h"

void ili9341_init(ili9341_t *d, pif_t pif) { d->pif = pif; }
void ili9341_backlight(ili9341_t *d, bool on) { d->pif.gpio_set(d->pif.ctx, 22, on); }
bool ili9341_read_id(ili9341_t *d, uint16_t *id)
{
    uint8_t buf[2];
    if (!ili9341_bus_read_command(d->pif, 0x0B, buf, 2)) return false;
    *id = (uint16_t)(buf[0] << 8 | buf[1]);
    return *id != 0 && *id != 0xFFFF;
}
bool ili9341_bus_test(ili9341_t *d) { return ili9341_bus_test(d->pif); }
