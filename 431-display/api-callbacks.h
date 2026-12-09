#pragma once
#include "middleware/middleware.h"
#include "stdio-text-protocol/stdio-text-protocol.h"

void api_init(const middleware_t *mw);
void api_handle(const command_t *cmd);
