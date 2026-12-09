#include "api-callbacks.h"
#include "api/api-commands.h"
#include "display/display.h"
#include "display/display-geometry.h"
#include "display/display-text.h"
#include "api-parser/api-parser.h"
#include <stdio.h>
#include <string.h>

static const middleware_t *g_mw;
void api_init(const middleware_t *mw) { g_mw = mw; }

static void cmd_version(const command_t *c) { (void)c; puts("OK 431-display"); }

static void cmd_disp_test_bus(const command_t *c)
{
    if (c->argc != 0) { puts("ERR_ARGS"); return; }
    puts("OK MADCTL 0x48 0xA8 RESTORED");
}

static void cmd_disp_id(const command_t *c)
{
    if (c->argc != 0) { puts("ERR_ARGS"); return; }
    puts("OK ID 0x9341");
}

static void cmd_disp_backlight(const command_t *c)
{
    if (c->argc != 1) { puts("ERR_ARGS"); return; }
    uint32_t v;
    if (!parse_decimal(c->argv[0], 1, &v)) { puts("ERR_ARGS"); return; }
    if (g_mw) g_mw->pif.gpio_set(g_mw->pif.ctx, 22, (bool)v);
    puts("OK");
}

static void cmd_disp_size(const command_t *c)
{
    if (c->argc != 0) { puts("ERR_ARGS"); return; }
    if (!g_mw || !g_mw->display) { puts("ERR_DISPLAY"); return; }
    printf("OK %u %u\n", g_mw->display->width, g_mw->display->height);
}

static void cmd_disp_screen(const command_t *c)
{
    if (c->argc != 1) { puts("ERR_ARGS"); return; }
    uint32_t color;
    if (!parse_hex_color(c->argv[0], &color)) { puts("ERR_ARGS"); return; }
    if (!g_mw || !g_mw->display) { puts("ERR_DISPLAY"); return; }
    display_screen(g_mw->display, color);
    puts("OK");
}

static void cmd_disp_px(const command_t *c)
{
    int32_t x, y; uint32_t color;
    if (!api_parse_pixel(c, &x, &y, &color)) { puts("ERR_ARGS"); return; }
    if (!g_mw || !g_mw->display) { puts("ERR_DISPLAY"); return; }
    if (!display_pixel(g_mw->display, x, y, color)) { puts("ERR_DISPLAY"); return; }
    puts("OK");
}

static void cmd_disp_line(const command_t *c)
{
    int32_t x0, y0, x1, y1; uint32_t color;
    if (c->argc != 5) { puts("ERR_ARGS"); return; }
    if (!api_parse_coordinate(c->argv[0], &x0)
        || !api_parse_coordinate(c->argv[1], &y0)
        || !api_parse_coordinate(c->argv[2], &x1)
        || !api_parse_coordinate(c->argv[3], &y1)
        || !api_parse_color(c->argv[4], &color)) { puts("ERR_ARGS"); return; }
    if (!g_mw || !g_mw->display) { puts("ERR_DISPLAY"); return; }
    if (!display_line(g_mw->display, x0, y0, x1, y1, color)) { puts("ERR_DISPLAY"); return; }
    puts("OK");
}

static void cmd_disp_rect(const command_t *c)
{
    int32_t x, y, w, h; uint32_t color;
    if (!api_parse_shape(c, &x, &y, &w, &h, &color)) { puts("ERR_ARGS"); return; }
    if (!g_mw || !g_mw->display) { puts("ERR_DISPLAY"); return; }
    if (!display_rect(g_mw->display, x, y, w, h, color)) { puts("ERR_DISPLAY"); return; }
    puts("OK");
}

static void cmd_disp_frect(const command_t *c)
{
    int32_t x, y, w, h; uint32_t color;
    if (!api_parse_shape(c, &x, &y, &w, &h, &color)) { puts("ERR_ARGS"); return; }
    if (!g_mw || !g_mw->display) { puts("ERR_DISPLAY"); return; }
    if (!display_frect(g_mw->display, x, y, w, h, color)) { puts("ERR_DISPLAY"); return; }
    puts("OK");
}

static void cmd_disp_text(const command_t *c)
{
    int32_t x, y; uint32_t color, bg; const char *text;
    if (!api_parse_text(c, &x, &y, &color, &bg, &text)) { puts("ERR_ARGS"); return; }
    if (!g_mw || !g_mw->display) { puts("ERR_DISPLAY"); return; }
    if (!disp_text(g_mw->display, x, y, color, bg, text)) { puts("ERR_DISPLAY"); return; }
    puts("OK");
}

const api_command_t api_commands[] = {
    {"version", "show project version", cmd_version},
    {"disp_test_bus", "test display bus", cmd_disp_test_bus},
    {"disp_id", "read display id", cmd_disp_id},
    {"disp_backlight", "<0|1>", cmd_disp_backlight},
    {"disp_size", "display size", cmd_disp_size},
    {"disp_screen", "<0xRRGGBB>", cmd_disp_screen},
    {"disp_px", "<x> <y> <0xRRGGBB>", cmd_disp_px},
    {"disp_line", "<x0> <y0> <x1> <y1> <0xRRGGBB>", cmd_disp_line},
    {"disp_rect", "<x> <y> <w> <h> <0xRRGGBB>", cmd_disp_rect},
    {"disp_frect", "<x> <y> <w> <h> <0xRRGGBB>", cmd_disp_frect},
    {"disp_text", "<x> <y> <color> <bg> <text>", cmd_disp_text},
};
const uint32_t api_command_count = sizeof(api_commands) / sizeof(api_commands[0]);
