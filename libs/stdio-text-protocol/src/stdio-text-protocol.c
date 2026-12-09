#include "stdio-text-protocol/stdio-text-protocol.h"
#include "pico/stdlib.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>

static char line[STDIO_TEXT_PROTOCOL_LINE_SIZE];
static uint32_t line_length = 0;
static bool line_truncated = false;
static command_t command;

void stdio_text_protocol_init(void) { line_length = 0; line_truncated = false; }

static const command_t *process_line(void)
{
    putchar('\n');
    line[line_length] = '\0';
    if (line_length == 0 && !line_truncated) return NULL;
    command.truncated = line_truncated;
    command.argc = 0;
    command.name = NULL;
    command.tail = NULL;
    char *p = line;
    while (*p) {
        while (*p == ' ') p++;
        if (!*p) break;
        char *arg_start;
        if (*p == '"') {
            p++;
            arg_start = p;
            while (*p && *p != '"') {
                if (*p == '\\' && (*(p+1) == '"' || *(p+1) == '\\')) { p++; }
                *arg_start++ = *p++;
            }
            if (*p == '"') p++;
        } else {
            arg_start = p;
            while (*p && *p != ' ') p++;
            if (*p == ' ') *p++ = '\0';
        }
        if (command.name == NULL) command.name = arg_start;
        else if (command.argc < STDIO_TEXT_PROTOCOL_MAX_ARGS) command.argv[command.argc++] = arg_start;
        else command.truncated = true;
    }
    if (command.name == NULL) { line_length = 0; line_truncated = false; return NULL; }
    line_length = 0; line_truncated = false;
    return &command;
}

const command_t *stdio_text_protocol_handle(void)
{
    int symbol = getchar_timeout_us(0);
    if (symbol == PICO_ERROR_TIMEOUT) return NULL;
    if (symbol == '\r' || symbol == '\n') return process_line();
    if (symbol == 0x08 || symbol == 0x7f) { if (line_length > 0) { line_length--; printf("\b \b"); } return NULL; }
    if (symbol >= 32 && symbol <= 126) {
        if (line_length + 1 < STDIO_TEXT_PROTOCOL_LINE_SIZE) { line[line_length++] = (char)symbol; putchar(symbol); }
        else line_truncated = true;
    }
    return NULL;
}

const command_t *stdio_text_protocol_handle_with_tail(void) { return stdio_text_protocol_handle(); }
