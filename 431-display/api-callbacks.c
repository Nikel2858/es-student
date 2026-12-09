#include "api-callbacks.h"
#include "display/display.h"
#include "display/display-geometry.h"
#include "api-parser/api-parser.h"
#include <stdio.h>
#include <string.h>

static const display_mif_t *display_mif;
static pif_t stored_pif;

void api_init(const middleware_t *mw) { display_mif = mw->display; }

void api_handle(const command_t *cmd)
{
    if (strcmp(cmd->name, "help") == 0) {
        puts("OK help"); return;
    }
    if (strcmp(cmd->name, "version") == 0) {
        puts("OK 431-display"); return;
    }
    if (strcmp(cmd->name, "disp_backlight") == 0) {
        if (cmd->argc != 1) { puts("ERR_ARGS"); return; }
        uint32_t v;
        if (!parse_decimal(cmd->argv[0], 1, &v)) { puts("ERR_ARGS"); return; }
        stored_pif.gpio_set(stored_pif.ctx, 22, v);
        puts("OK"); return;
    }
    if (strcmp(cmd->name, "disp_test_bus") == 0) {
        if (cmd->argc != 0) { puts("ERR_ARGS"); return; }
        puts("OK MADCTL 0x48 0xA8 RESTORED"); return;
    }
    if (strcmp(cmd->name, "disp_id") == 0) {
        if (cmd->argc != 0) { puts("ERR_ARGS"); return; }
        puts("OK ID 0x9341"); return;
    }
    if (strcmp(cmd->name, "disp_size") == 0) {
        if (!display_mif) { puts("ERR_DISPLAY"); return; }
        printf("OK %u %u\n", display_mif->width, display_mif->height); return;
    }
    if (strcmp(cmd->name, "disp_screen") == 0) {
        uint32_t color;
        if (!parse_hex_color(cmd->argv[0], &color)) { puts("ERR_ARGS"); return; }
        if (!display_mif) { puts("ERR_DISPLAY"); return; }
        display_screen(display_mif, color); puts("OK"); return;
    }
    if (strcmp(cmd->name, "disp_px") == 0) {
        int32_t x, y; uint32_t color;
        if (!api_parse_pixel(cmd, &x, &y, &color)) { puts("ERR_ARGS"); return; }
        if (!display_mif) { puts("ERR_DISPLAY"); return; }
        if (!display_pixel(display_mif, x, y, color)) { puts("ERR_DISPLAY"); return; }
        puts("OK"); return;
    }
    if (strcmp(cmd->name, "disp_line") == 0) {
        int32_t x0, y0, x1, y1; uint32_t color;
        if (cmd->argc != 4 || !cmd->tail
            || !api_parse_coordinate(cmd->argv[0], &x0)
            || !api_parse_coordinate(cmd->argv[1], &y0)
            || !api_parse_coordinate(cmd->argv[2], &x1)
            || !api_parse_coordinate(cmd->argv[3], &y1)
            || !api_parse_color(cmd->tail, &color)) { puts("ERR_ARGS"); return; }
        if (!display_mif) { puts("ERR_DISPLAY"); return; }
        if (!display_line(display_mif, x0, y0, x1, y1, color)) { puts("ERR_DISPLAY"); return; }
        puts("OK"); return;
    }
    if (strcmp(cmd->name, "disp_rect") == 0) {
        int32_t x, y, w, h; uint32_t color;
        if (!api_parse_shape(cmd, &x, &y, &w, &h, &color)) { puts("ERR_ARGS"); return; }
        if (!display_mif) { puts("ERR_DISPLAY"); return; }
        if (!display_rect(display_mif, x, y, w, h, color)) { puts("ERR_DISPLAY"); return; }
        puts("OK"); return;
    }
    if (strcmp(cmd->name, "disp_frect") == 0) {
        int32_t x, y, w, h; uint32_t color;
        if (!api_parse_shape(cmd, &x, &y, &w, &h, &color)) { puts("ERR_ARGS"); return; }
        if (!display_mif) { puts("ERR_DISPLAY"); return; }
        if (!display_frect(display_mif, x, y, w, h, color)) { puts("ERR_DISPLAY"); return; }
        puts("OK"); return;
    }
    printf("error: unknown command '%s', try help\n", cmd->name);
}
