#include "api.h"
#include "api-commands.h"
#include "platform/platform.h"
#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
#include "edge-task/edge-task.h"
#include "device/device.h"
#include "profiling/profiling.h"
#include "systime/systime.h"
#include "firmware.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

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
    if (cmd->argc != 1) { printf("error: usage led_period <period_ms>\n"); return; }
    char *end;
    unsigned long val = strtoul(cmd->argv[0], &end, 10);
    if (*end != '\0' || val > 0xFFFFFFFF) { printf("error: usage led_period <period_ms>\n"); return; }
    if (val == 0) { printf("error: period_ms must be greater than 0\n"); return; }
    if (!led_task_set_period_ms((uint32_t)val)) { printf("error: period_ms must be greater than 0\n"); return; }
    print_led_state();
}

static void cmd_button(const command_t *cmd)
{
    (void)cmd;
    const char *pressed_str = button_task_is_pressed() ? "pressed" : "released";
    printf("button: %s, presses %u\n", pressed_str, (unsigned)button_task_get_press_count());
}

static void cmd_info(const command_t *cmd)
{
    (void)cmd;
    device_info_t info;
    device_get_info(&info);
    printf("name: %s\n", FIRMWARE_NAME);
    printf("version: %s\n", FIRMWARE_VERSION);
    printf("project: %s\n", FIRMWARE_PROJECT);
    printf("repo: %s\n", FIRMWARE_REPO);
    printf("board: %s\n", info.board_type);
    printf("serial: %s\n", info.serial_number);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n", (unsigned)info.manufacturer, (unsigned)info.part, (unsigned)info.revision);
    printf("pico-sdk: %s\n", info.sdk_version);
}

static void cmd_uptime(const command_t *cmd) { (void)cmd; printf("uptime: %llu ms\n", systime_ms()); }

static void cmd_profiling(const command_t *cmd)
{
    (void)cmd;
    #if PROFILING_ENABLED
    for (uint32_t i = 0; i < PROFILING_MAX_STOPWATCHES; i++) {
        profiling_result_t res;
        if (profiling_get(i, &res)) {
            printf("%-10s count %-8u mean %.2f us  max %u us\n", res.name, (unsigned)res.count, res.mean_us, (unsigned)res.max_us);
        }
    }
    #else
    printf("profiling is disabled in this build\n");
    #endif
}

static void cmd_profiling_reset(const command_t *cmd) { (void)cmd; profiling_reset(); printf("profiling reset\n"); }

static void cmd_pi_start(const command_t *cmd)
{
    uint32_t terms = 1000000;
    if (cmd->argc > 1) { printf("error: usage pi_start [terms]\n"); return; }
    if (cmd->argc == 1) {
        char *end;
        unsigned long val = strtoul(cmd->argv[0], &end, 10);
        if (*end != '\0') { printf("error: usage pi_start [terms]\n"); return; }
        if (val == 0) { printf("error: terms must be greater than 0\n"); return; }
        terms = (uint32_t)val;
    }
    if (pi_task_start(terms)) printf("pi: started, %u terms\n", (unsigned)terms);
    else printf("error: pi is busy\n");
}

static void cmd_pi(const command_t *cmd) { (void)cmd; printf("%s", pi_task_get_result()); }

static void print_edge(platform_line_mode_t mode, bool ok, uint32_t rise_us, uint32_t fall_us)
{
    const char *mode_str = (mode == PLATFORM_LINE_PUSH_PULL) ? "pp" : "od";
    if (!ok) {
        printf("edge %s: timeout\n", mode_str);
    } else {
        printf("edge %s: rise %.1f ms, fall %.1f ms\n", mode_str, rise_us / 1000.0f, fall_us / 1000.0f);
    }
}

static void cmd_edge(const command_t *cmd)
{
    if (cmd->argc != 1) { printf("error: usage edge pp|od\n"); return; }
    platform_line_mode_t mode;
    if (strcmp(cmd->argv[0], "pp") == 0) mode = PLATFORM_LINE_PUSH_PULL;
    else if (strcmp(cmd->argv[0], "od") == 0) mode = PLATFORM_LINE_OPEN_DRAIN;
    else { printf("error: usage edge pp|od\n"); return; }

    if (!edge_task_start(mode, print_edge)) {
        printf("error: edge is busy\n");
    }
}

const api_command_t api_commands[] = {
    { "help", "list of commands", NULL },
    { "info", "device passport", cmd_info },
    { "uptime", "time since reset", cmd_uptime },
    { "profiling", "show profiling stopwatches", cmd_profiling },
    { "profiling_reset", "reset profiling stopwatches", cmd_profiling_reset },
    { "led_enable", "turn LED on", cmd_led_enable },
    { "led_disable", "turn LED off", cmd_led_disable },
    { "led_blink", "blink LED", cmd_led_blink },
    { "led_period", "set blink period: led_period <period_ms>", cmd_led_period },
    { "button", "button state and press count", cmd_button },
    { "pi_start", "start pi calculation: pi_start [terms]", cmd_pi_start },
    { "pi", "get pi result", cmd_pi },
    { "edge", "rise and fall of the RC line: edge pp|od", cmd_edge },
};

const uint32_t api_command_count = sizeof(api_commands) / sizeof(api_commands[0]);
