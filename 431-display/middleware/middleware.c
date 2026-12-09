#include "middleware/middleware.h"
#include "ili9341/ili9341-driver.h"
static ili9341_t display_inst;
static middleware_t mw;
const middleware_t *middleware_init(pif_t pif)
{
    display_inst.pif = pif;
    ili9341_start(&display_inst);
    mw.pif = pif;
    mw.display = ili9341_mif(&display_inst);
    return &mw;
}
