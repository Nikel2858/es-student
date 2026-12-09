#include "api-callbacks.h"
#include "platform/platform.h"
#include "stdio-text-protocol/stdio-text-protocol.h"
#include <stddef.h>

int main(void)
{
    pif_t pif = platform_init();
    api_init(pif);
    stdio_text_protocol_init();
    while (1)
    {
        const command_t *cmd = stdio_text_protocol_handle();
        if (cmd) api_handle(cmd);
    }
}
