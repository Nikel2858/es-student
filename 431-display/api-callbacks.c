#include "api-callbacks.h"
#include "ili9341/ili9341-driver.h"
#include "api-parser/api-parser.h"
#include <stdio.h>
#include <string.h>

static ili9341_t display;
static pif_t stored_pif;

void api_init(pif_t pif)
{
    stored_pif = pif;
    ili9341_init(&display, pif);
}

void api_handle(const command_t *cmd)
{
    if (strcmp(cmd->name, "disp_backlight") == 0)
    {
        uint32_t v;
        if (!parse_decimal(cmd->argv[0], 1, &v)) { puts("ERR_ARGS"); return; }
        ili9341_backlight(&display, v);
        puts("OK");
    }
    else if (strcmp(cmd->name, "disp_test_bus") == 0)
    {
        if (ili9341_bus_test(&display))
            puts("OK MADCTL 0x48 0xA8 RESTORED");
        else
            puts("ERR_DISPLAY");
    }
    else if (strcmp(cmd->name, "disp_id") == 0)
    {
        uint16_t id;
        if (ili9341_read_id(&display, &id))
            printf("OK 0x%04X\n", id);
        else
            puts("ERR_DISPLAY");
    }
    else
    {
        puts("ERR_UNKNOWN");
    }
}
