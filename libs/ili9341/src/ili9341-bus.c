#include "ili9341/ili9341-bus.h"
#include "pico/stdlib.h"

#define PIN_CS 17
#define PIN_DC 20

bool ili9341_bus_write_command(pif_t pif, uint8_t cmd, const uint8_t *data, size_t len)
{
    pif.gpio_set(pif.ctx, PIN_CS, 0);
    pif.gpio_set(pif.ctx, PIN_DC, 0);
    if (!pif.spi_write(pif.ctx, &cmd, 1)) return false;
    if (len > 0) {
        pif.gpio_set(pif.ctx, PIN_DC, 1);
        if (!pif.spi_write(pif.ctx, data, len)) return false;
    }
    pif.gpio_set(pif.ctx, PIN_CS, 1);
    return true;
}

bool ili9341_bus_read_command(pif_t pif, uint8_t cmd, uint8_t *data, size_t len)
{
    pif.gpio_set(pif.ctx, PIN_CS, 0);
    pif.gpio_set(pif.ctx, PIN_DC, 0);
    if (!pif.spi_write(pif.ctx, &cmd, 1)) return false;
    pif.gpio_set(pif.ctx, PIN_DC, 1);
    if (!pif.spi_read(pif.ctx, data, len)) return false;
    pif.gpio_set(pif.ctx, PIN_CS, 1);
    return true;
}

bool ili9341_bus_test_pif(pif_t pif)
{
    uint8_t orig;
    if (!ili9341_bus_read_command(pif, 0x0B, &orig, 1)) return false;
    uint8_t v;
    if (!ili9341_bus_write_command(pif, 0x36, (uint8_t[]){0x48}, 1)) return false;
    if (!ili9341_bus_read_command(pif, 0x0B, &v, 1) || v != 0x48) return false;
    if (!ili9341_bus_write_command(pif, 0x36, (uint8_t[]){0xA8}, 1)) return false;
    if (!ili9341_bus_read_command(pif, 0x0B, &v, 1) || v != 0xA8) return false;
    if (!ili9341_bus_write_command(pif, 0x36, &orig, 1)) return false;
    if (!ili9341_bus_read_command(pif, 0x0B, &v, 1) || v != orig) return false;
    return true;
}
