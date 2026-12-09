#pragma once
#include "interfaces/pif.h"
#include "stdio-text-protocol/stdio-text-protocol.h"
void api_init(pif_t pif);
void api_handle(const command_t *cmd);
