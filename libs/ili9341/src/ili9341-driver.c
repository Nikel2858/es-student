#include "ili9341/ili9341-driver.h"
#include "ili9341/ili9341-bus.h"
#include "pico/stdlib.h"
#include <string.h>
#include <stdlib.h>

#define PIN_CS 17
#define PIN_DC 20
#define PIN_RST 21
#define PIN_LED 22

#define CMD_SLPOUT 0x11
#define CMD_DISPON 0x29
#define CMD_CASET 0x2A
#define CMD_PASET 0x2B
#define CMD_RAMWR 0x2C
#define CMD_MADCTL 0x36
#define CMD_COLMOD 0x3A

static uint16_t to_rgb565(uint32_t rgb)
{
    return ((rgb >> 8) & 0xF800) | ((rgb >> 5) & 0x07E0) | ((rgb >> 3) & 0x001F);
}

static void set_window(ili9341_t *d, int32_t x, int32_t y, int32_t w, int32_t h)
{
    uint8_t caset[4] = { (uint8_t)(x >> 8), (uint8_t)x, (uint8_t)((x + w - 1) >> 8), (uint8_t)(x + w - 1) };
    uint8_t paset[4] = { (uint8_t)(y >> 8), (uint8_t)y, (uint8_t)((y + h - 1) >> 8), (uint8_t)(y + h - 1) };
    ili9341_bus_write_command(d->pif, CMD_CASET, caset, 4);
    ili9341_bus_write_command(d->pif, CMD_PASET, paset, 4);
    ili9341_bus_write_command(d->pif, CMD_RAMWR, NULL, 0);
}

static bool mif_write(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, const uint32_t *pixels)
{
    ili9341_t *d = ctx;
    if (x < 0 || y < 0 || w <= 0 || h <= 0 || x + w > ILI9341_WIDTH || y + h > ILI9341_HEIGHT) return false;
    set_window(d, x, y, w, h);
    uint8_t buf[128];
    for (int32_t i = 0; i < w * h; i++) {
        uint16_t c = to_rgb565(pixels[i]);
        buf[0] = (uint8_t)(c >> 8); buf[1] = (uint8_t)c;
        if (!d->pif.spi_write(d->pif.ctx, buf, 2)) return false;
    }
    d->pif.gpio_set(d->pif.ctx, PIN_CS, 1);
    return true;
}

static bool mif_fill(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t rgb888)
{
    ili9341_t *d = ctx;
    if (x < 0 || y < 0 || w <= 0 || h <= 0 || x + w > ILI9341_WIDTH || y + h > ILI9341_HEIGHT) return false;
    set_window(d, x, y, w, h);
    uint16_t c = to_rgb565(rgb888);
    uint8_t buf[128];
    for (int i = 0; i < 64; i++) {
        buf[i * 2] = (uint8_t)(c >> 8);
        buf[i * 2 + 1] = (uint8_t)c;
    }
    uint32_t total = (uint32_t)w * h;
    while (total > 0) {
        uint32_t chunk = total > 64 ? 64 : total;
        if (!d->pif.spi_write(d->pif.ctx, buf, chunk * 2)) return false;
        total -= chunk;
    }
    d->pif.gpio_set(d->pif.ctx, PIN_CS, 1);
    return true;
}

bool ili9341_start(ili9341_t *d)
{
    d->pif.gpio_set(d->pif.ctx, PIN_RST, 0);
    sleep_ms(10);
    d->pif.gpio_set(d->pif.ctx, PIN_RST, 1);
    sleep_ms(120);

    uint8_t colmod = 0x55;
    if (!ili9341_bus_write_command(d->pif, CMD_SLPOUT, NULL, 0)) return false;
    sleep_ms(120);
    if (!ili9341_bus_write_command(d->pif, CMD_COLMOD, &colmod, 1)) return false;
    uint8_t madctl = 0x48;
    if (!ili9341_bus_write_command(d->pif, CMD_MADCTL, &madctl, 1)) return false;
    if (!ili9341_bus_write_command(d->pif, CMD_DISPON, NULL, 0)) return false;

    d->mif.context = d;
    d->mif.width = ILI9341_WIDTH;
    d->mif.height = ILI9341_HEIGHT;
    d->mif.write = mif_write;
    d->mif.fill = mif_fill;
    return true;
}

void ili9341_backlight(ili9341_t *d, bool on) { d->pif.gpio_set(d->pif.ctx, PIN_LED, on); }

bool ili9341_read_id(ili9341_t *d, uint16_t *id)
{
    uint8_t buf[2];
    if (!ili9341_bus_read_command(d->pif, 0x0B, buf, 2)) return false;
    *id = (uint16_t)(buf[0] << 8 | buf[1]);
    return *id != 0 && *id != 0xFFFF;
}

bool ili9341_bus_test(ili9341_t *d) { return ili9341_bus_test_pif(d->pif); }

const display_mif_t *ili9341_mif(ili9341_t *d) { return &d->mif; }
