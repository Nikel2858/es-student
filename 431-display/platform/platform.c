#include "platform/platform.h"
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"
#define PIN_SCK 18
#define PIN_MOSI 19
#define PIN_MISO 16
#define PIN_CS 17
#define PIN_DC 20
#define PIN_RST 21
#define PIN_LED 22
static bool spi_w(void *ctx, const uint8_t *data, size_t len) { (void)ctx; spi_write_blocking(spi0, data, len); return true; }
static bool spi_r(void *ctx, uint8_t *buf, size_t len) { (void)ctx; spi_read_blocking(spi0, 0, buf, len); return true; }
static void gpio_s(void *ctx, uint8_t pin, bool level) { (void)ctx; gpio_put(pin, level); }
pif_t platform_init(void)
{
    stdio_init_all();
    spi_init(spi0, 10000000);
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_init(PIN_CS); gpio_set_dir(PIN_CS, GPIO_OUT); gpio_put(PIN_CS, 1);
    gpio_init(PIN_DC); gpio_set_dir(PIN_DC, GPIO_OUT); gpio_put(PIN_DC, 1);
    gpio_init(PIN_RST); gpio_set_dir(PIN_RST, GPIO_OUT); gpio_put(PIN_RST, 1);
    gpio_init(PIN_LED); gpio_set_dir(PIN_LED, GPIO_OUT); gpio_put(PIN_LED, 1);
    pif_t p = { .ctx = NULL, .spi_write = spi_w, .spi_read = spi_r, .gpio_set = gpio_s };
    return p;
}
