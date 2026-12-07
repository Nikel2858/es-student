#include "stdio-text-protocol.h"
#include "pico/stdlib.h"
#include <stdio.h>
#include <string.h>
#include <stddef.h>

static char line[STDIO_TEXT_PROTOCOL_LINE_SIZE];
static uint32_t line_length = 0;
static bool line_truncated = false;
static command_t command;

void stdio_text_protocol_init(void)
{
    line_length = 0;
    line_truncated = false;
}

const command_t *stdio_text_protocol_handle(void)
{
    int symbol = getchar_timeout_us(0);

    if (symbol == PICO_ERROR_TIMEOUT)
    {
        return NULL;
    }

    if (symbol == '\r' || symbol == '\n')
    {
        putchar('\n');
        line[line_length] = '\0';

        if (line_length == 0 && !line_truncated)
        {
            return NULL; // пустая строка
        }

        command.truncated = line_truncated;
        command.argc = 0;
        command.name = NULL;

        char *p = line;
        while (*p)
        {
            while (*p == ' ') p++;
            if (!*p) break;

            if (command.name == NULL)
            {
                command.name = p;
            }
            else if (command.argc < STDIO_TEXT_PROTOCOL_MAX_ARGS)
            {
                command.argv[command.argc++] = p;
            }
            else
            {
                command.truncated = true;
            }

            while (*p && *p != ' ') p++;
            if (*p == ' ')
            {
                *p = '\0';
                p++;
            }
        }

        if (command.name == NULL)
        {
            line_length = 0;
            line_truncated = false;
            return NULL;
        }

        line_length = 0;
        line_truncated = false;
        return &command;
    }

    if (symbol == 0x08 || symbol == 0x7f) // Backspace
    {
        if (line_length > 0)
        {
            line_length--;
            printf("\b \b");
        }
        return NULL;
    }

    if (symbol >= 32 && symbol <= 126)
    {
        if (line_length + 1 < STDIO_TEXT_PROTOCOL_LINE_SIZE)
        {
            line[line_length++] = (char)symbol;
            putchar(symbol);
        }
        else
        {
            line_truncated = true;
        }
    }

    return NULL;
}
