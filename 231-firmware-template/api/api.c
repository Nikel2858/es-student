#include "api.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "led.h"
#include "log.h"
#include "device.h"
#include "profiling.h"

typedef struct
{
    const char *name;
    const char *help;
    void (*callback)(const command_t *);
} api_command_t;

static void cmd_info(const command_t *cmd) { (void)cmd; device_info(); }
static void cmd_uptime(const command_t *cmd) { (void)cmd; printf("uptime: %llu ms\n", time_us_64() / 1000); }

static void cmd_main_time_exec(const command_t *cmd)
{
    (void)cmd;
    printf("iteration avg %.2f us, max %u us\n", profiling_avg_us(), (unsigned)profiling_max_us());
}

static void cmd_main_time_reset(const command_t *cmd)
{
    (void)cmd;
    profiling_reset_max();
    printf("max reset\n");
}

static void cmd_calc_pi(const command_t *cmd)
{
    uint32_t terms = 1000000;
    if (cmd->argc > 0)
    {
        char *end;
        unsigned long val = strtoul(cmd->argv[0], &end, 10);
        if (*end != '\0' || val == 0)
        {
            printf("error: usage calc_pi [terms]\n");
            return;
        }
        terms = (uint32_t)val;
    }

    double sum = 0.0;
    double sign = 1.0;
    for (uint32_t k = 0; k < terms; k++)
    {
        sum += sign / (2.0 * k + 1.0);
        sign = -sign;
    }
    double pi = sum * 4.0;

    printf("pi: %.9f\n", pi);
    printf("time: %llu ms\n", time_us_64() / 1000);
}

static const api_command_t commands[] = {
    { "info", "device passport", cmd_info },
    { "uptime", "time since reset", cmd_uptime },
    { "calc_pi", "calculate pi: calc_pi [terms]", cmd_calc_pi },
    { "main_time_exec", "superloop iteration: average and maximum", cmd_main_time_exec },
    { "main_time_reset", "reset maximum iteration", cmd_main_time_reset },
};

#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))

void api_handle(const command_t *command)
{
    if (command->truncated)
    {
        printf("error: command longer than 63 characters or 4 arguments\n");
        return;
    }

    if (strcmp(command->name, "help") == 0)
    {
        printf("help             list of commands\n");
        for (size_t i = 0; i < COMMAND_COUNT; i++)
        {
            printf("%-16s %s\n", commands[i].name, commands[i].help);
        }
        return;
    }

    for (size_t i = 0; i < COMMAND_COUNT; i++)
    {
        if (strcmp(command->name, commands[i].name) == 0)
        {
            commands[i].callback(command);
            return;
        }
    }

    printf("error: unknown command '%s', try help\n", command->name);
}
