#include "api-callbacks.h"
#include "middleware/middleware.h"
#include "ui/ui.h"
#include "platform/platform.h"
#include "api/api.h"
#include "stdio-text-protocol/stdio-text-protocol.h"

int main(void)
{
    pif_t pif = platform_init();
    const middleware_t *mw = middleware_init(pif);
    ui_bands(mw->display);
    ui_es(mw->display);
    api_init(mw);
    stdio_text_protocol_init();
    while (1) {
        const command_t *cmd = stdio_text_protocol_handle_with_tail();
        if (cmd) api_handle(cmd);
    }
}
