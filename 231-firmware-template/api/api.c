#include "api.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "led-task.h"
#include "button-task.h"
#include "pi-task.h"
#include "log.h"
#include "device.h"
#include "profiling.h"

typedef struct
{
    const char *name;
    const char *help;
    void (*callback)(const command_t *);
} api_command_t;

static void print_led_state(void)
{
    const char *state_str = "off";
    if (led_task_get_state() == LED_STATE_ON) state_str = "on";
    else if (led_task_get_state() == LED_STATE_BLINK) state_str = "blink";
    printf("led: %s, period %u ms\n", state_str, (unsigned)led_task_get_period_ms());
}

static void cmd_led_enable(const command_t *cmd) { (void)cmd; led_task_set_state(LED_STATE_ON); print_led_state(); }
static void cmd_led_disable(const command_t *cmd) { (void)cmd; led_task_set_state(LED_STATE_OFF); print_led_state(); }
static void cmd_led_blink(const command_t *cmd) { (void)cmd; led_task_set_state(LED_STATE_BLINK); print_led_state(); }

static void cmd_led_period(const command_t *cmd)
{
    if (cmd->argc != 1)
    {
        printf("error: usage led_period <period_ms>\n");
        return;
    }
    char *end;
    unsigned long val = strtoul(cmd->argv[0], &end, 10);
    if (*end != '\0' || val > 0xFFFFFFFF)
    {
        printf("error: usage led_period <period_ms>\n");
        return;
    }
    if (val == 0)
    {
        printf("error: period_ms must be greater than 0\n");
        return;
    }
    if (!led_task_set_period_ms((uint32_t)val))
    {
        printf("error: period_ms must be greater than 0\n");
        return;
    }
    print_led_state();
}

static void cmd_button(const command_t *cmd)
{
    (void)cmd;
    const char *pressed_str = button_task_is_pressed() ? "pressed" : "released";
    printf("button: %s, presses %u\n", pressed_str, (unsigned)button_task_get_press_count());
}

static void cmd_info(const command_t *cmd) { (void)cmd; device_info(); }
static void cmd_uptime(const command_t *cmd) { (void)cmd; printf("uptime: %llu ms\n", time_us_64() / 1000); }
static void cmd_main_time_exec(const command_t *cmd) { (void)cmd; printf("iteration avg %.2f us, max %u us\n", profiling_avg_us(), (unsigned)profiling_max_us()); }
static void cmd_main_time_reset(const command_t *cmd) { (void)cmd; profiling_reset_max(); printf("max reset\n"); }

static void cmd_pi_start(const command_t *cmd)
{
    uint32_t terms = 1000000;
    if (cmd->argc > 0)
    {
        char *end;
        unsigned long val = strtoul(cmd->argv[0], &end, 10);
        if (*end != '\0' || val == 0)
        {
            printf("error: usage pi_start [terms]\n");
            return;
        }
        terms = (uint32_t)val;
    }

    if (pi_task_start(terms))
    {
        printf("pi: started, %u terms\n", (unsigned)terms);
    }
    else
    {
        printf("error: pi is busy\n");
    }
}

static void cmd_pi(const command_t *cmd)
{
    (void)cmd;
    printf("%s", pi_task_get_result());
}

static const api_command_t commands[] = {
    { "info", "device passport", cmd_info },
    { "uptime", "time since reset", cmd_uptime },
    { "main_time_exec", "superloop iteration: average and maximum", cmd_main_time_exec },
    { "main_time_reset", "reset maximum iteration", cmd_main_time_reset },
    { "led_enable", "turn LED on", cmd_led_enable },
    { "led_disable", "turn LED off", cmd_led_disable },
    { "led_blink", "blink LED", cmd_led_blink },
    { "led_period", "set blink period: led_period <period_ms>", cmd_led_period },
    { "button", "button state and press count", cmd_button },
    { "pi_start", "start pi calculation: pi_start [terms]", cmd_pi_start },
    { "pi", "get pi result", cmd_pi },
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
