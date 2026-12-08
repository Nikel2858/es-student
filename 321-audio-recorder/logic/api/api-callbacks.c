#include "api.h"
#include "api-commands.h"
#include "platform/platform.h"
#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
#include "telemetry-task/telemetry-task.h"
#include "block-task/block-task.h"
#include "stream-task/stream-task.h"
#include "device/device.h"
#include "profiling/profiling.h"
#include "systime/systime.h"
#include "firmware.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <math.h>

#define MIC_DEFAULT_WINDOW_MS 100

void api_print_telemetry(const telemetry_record_t *record)
{
    printf("tm: %llu %.3f %.1f\n", record->time_us, record->voltage_v, record->temp_c);
}

void api_send_frame(const stream_header_t *header, const uint8_t *data, uint32_t bytes)
{
    platform_write(header, sizeof(*header));
    platform_write(data, bytes);
}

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

static void cmd_get_voltage(const command_t *cmd)
{
    (void)cmd;
    if (platform_adc_busy()) { printf("error: adc busy\n"); return; }
    printf("voltage: %.3f V\n", platform_voltage_read());
}

static void cmd_get_temp(const command_t *cmd)
{
    (void)cmd;
    if (platform_adc_busy()) { printf("error: adc busy\n"); return; }
    printf("temp: %.1f C\n", platform_temp_read());
}

static void cmd_tm_start(const command_t *cmd)
{
    if (platform_adc_busy()) { printf("error: adc busy\n"); return; }
    uint32_t period = 100;
    if (cmd->argc > 1) { printf("error: usage tm_start [<period_ms>]\n"); return; }
    if (cmd->argc == 1) {
        char *end;
        unsigned long val = strtoul(cmd->argv[0], &end, 10);
        if (*end != '\0') { printf("error: usage tm_start [<period_ms>]\n"); return; }
        period = (uint32_t)val;
    }
    if (telemetry_task_start(period)) printf("telemetry: started, period %u ms\n", (unsigned)period);
    else printf("error: period_ms must be at least 10\n");
}

static void cmd_tm_stop(const command_t *cmd) { (void)cmd; telemetry_task_stop(); printf("telemetry: stopped\n"); }
static void cmd_charge_on(const command_t *cmd) { (void)cmd; platform_charge_set(true); printf("charge: on\n"); }
static void cmd_charge_off(const command_t *cmd) { (void)cmd; platform_charge_set(false); printf("charge: off\n"); }

static void cmd_timer_blink_start(const command_t *cmd)
{
    if (cmd->argc != 1) { printf("error: usage timer_blink_start <period_ms>\n"); return; }
    char *end;
    unsigned long val = strtoul(cmd->argv[0], &end, 10);
    if (*end != '\0') { printf("error: usage timer_blink_start <period_ms>\n"); return; }
    if (!platform_blink_start((uint32_t)val)) { printf("error: period_ms must be 10..60000\n"); return; }
    led_task_set_state(LED_STATE_OFF);
    printf("timer_blink: started, period %u ms\n", (unsigned)val);
}

static void cmd_timer_blink_stop(const command_t *cmd) { (void)cmd; printf("timer_blink: stopped, %u toggles\n", (unsigned)platform_blink_stop()); }

static void cmd_cap_start(const command_t *cmd)
{
    if (cmd->argc != 2) { printf("error: usage cap_start <N> <period_us>\n"); return; }
    char *end1, *end2;
    unsigned long count = strtoul(cmd->argv[0], &end1, 10);
    unsigned long period = strtoul(cmd->argv[1], &end2, 10);
    if (*end1 != '\0' || *end2 != '\0') { printf("error: usage cap_start <N> <period_us>\n"); return; }
    if (count == 0 || count > PLATFORM_CAPTURE_MAX || period < 10) { printf("error: N must be 1..2000, period_us at least 10\n"); return; }
    if (platform_adc_busy()) { printf("error: adc busy\n"); return; }
    if (!platform_capture_start((uint32_t)count, (uint32_t)period)) { printf("error: adc busy\n"); return; }
    printf("capture: started, %u samples, period %u us\n", (unsigned)count, (unsigned)period);
}

static void cmd_cap_dump(const command_t *cmd)
{
    (void)cmd;
    if (!platform_capture_done()) { printf("error: no capture\n"); return; }
    platform_capture_t capture;
    platform_capture_get(&capture);
    printf("capture: %u samples, period %u us, interval %u..%u us, handler %.1f %%\n",
           (unsigned)capture.count, (unsigned)capture.period_us,
           (unsigned)capture.min_interval_us, (unsigned)capture.max_interval_us,
           capture.handler_percent);
    for (uint32_t i = 0; i < capture.count; i++) {
        printf("cap: %u", (unsigned)capture.samples[i]);
        if ((i + 1) % 16 == 0 || i == capture.count - 1) printf("\n");
        else printf(" ");
    }
}

static void print_dma_cap(const uint16_t *samples, uint32_t count, uint32_t time_us)
{
    uint16_t min_v = 0xFFFF, max_v = 0;
    uint32_t sum = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (samples[i] < min_v) min_v = samples[i];
        if (samples[i] > max_v) max_v = samples[i];
        sum += samples[i];
    }
    float mean = (float)sum / count;
    uint32_t expected = (uint32_t)(((uint64_t)count * 1000000ULL) / PLATFORM_SAMPLE_RATE_HZ);
    printf("dma_cap: %u samples in %u us, expected %u us, min %u max %u mean %.1f\n",
           (unsigned)count, (unsigned)time_us, (unsigned)expected, min_v, max_v, mean);
}

static void cmd_dma_cap(const command_t *cmd)
{
    if (cmd->argc != 1) { printf("error: usage dma_cap <N>\n"); return; }
    char *end;
    unsigned long val = strtoul(cmd->argv[0], &end, 10);
    if (*end != '\0') { printf("error: usage dma_cap <N>\n"); return; }
    if (val == 0 || val > PLATFORM_BLOCK_MAX) { printf("error: N must be 1..8192\n"); return; }
    if (platform_adc_busy()) { printf("error: adc busy\n"); return; }
    if (!block_task_start((uint32_t)val, print_dma_cap)) { printf("error: adc busy\n"); return; }
}

static void cmd_stream_start(const command_t *cmd)
{
    uint8_t bits = 16;
    if (cmd->argc > 1) { printf("error: usage stream_start [8|16]\n"); return; }
    if (cmd->argc == 1) {
        char *end;
        unsigned long val = strtoul(cmd->argv[0], &end, 10);
        if (*end != '\0' || (val != 8 && val != 16)) { printf("error: usage stream_start [8|16]\n"); return; }
        bits = (uint8_t)val;
    }
    if (platform_adc_busy()) { printf("error: adc busy\n"); return; }
    if (!stream_task_start(bits)) { printf("error: adc busy\n"); return; }
    
    led_task_set_state(LED_STATE_OFF);
    platform_blink_start(250);
    printf("stream: started, 44100 Hz, %u bit\n", (unsigned)bits);
}

static void cmd_stream_stop(const command_t *cmd)
{
    (void)cmd;
    if (stream_task_get_state() == STREAM_STATE_RUN) {
        uint32_t frames = stream_task_get_frames();
        uint32_t samples = stream_task_get_samples();
        uint32_t overruns = stream_task_get_overruns();
        stream_task_stop();
        platform_blink_stop();
        printf("stream: stopped, %u frames, %u samples, %u overruns\n", (unsigned)frames, (unsigned)samples, (unsigned)overruns);
    } else {
        printf("stream: not running\n");
    }
}

static void cmd_generate_tone(const command_t *cmd)
{
    if (cmd->argc != 1) { printf("error: usage generate_tone <Hz>\n"); return; }
    char *end;
    unsigned long val = strtoul(cmd->argv[0], &end, 10);
    if (*end != '\0') { printf("error: usage generate_tone <Hz>\n"); return; }
    
    if (!platform_tone_set((uint32_t)val)) {
        printf("error: Hz must be 0 or 20..20000\n");
        return;
    }
    
    if (val == 0) printf("tone: off\n");
    else printf("tone: %u Hz\n", (unsigned)val);
}

static void cmd_wdt_enable(const command_t *cmd)
{
    if (cmd->argc != 1) { printf("error: usage wdt_enable <timeout_ms>\n"); return; }
    char *end;
    unsigned long val = strtoul(cmd->argv[0], &end, 10);
    if (*end != '\0') { printf("error: usage wdt_enable <timeout_ms>\n"); return; }
    
    if (!platform_watchdog_enable((uint32_t)val)) {
        printf("error: timeout_ms must be 1..8388\n");
        return;
    }
    printf("wdt: enabled, timeout %u ms\n", (unsigned)val);
}

static void cmd_hang(const command_t *cmd)
{
    (void)cmd;
    printf("hang: superloop stopped\n");
    while (1) {}
}

static void cmd_reset_reason(const command_t *cmd)
{
    (void)cmd;
    uint32_t restarts;
    bool wdt = platform_watchdog_caused_reset(&restarts);
    if (wdt) printf("reset: watchdog, restarts %u\n", (unsigned)restarts);
    else printf("reset: other, restarts %u\n", (unsigned)restarts);
}

static void block_stats(const uint16_t *samples, uint32_t count, float *mean, float *rms, float *peak)
{
    uint32_t sum = 0;
    for (uint32_t i = 0; i < count; i++) sum += samples[i];
    int32_t center = (int32_t)(sum / count);

    uint64_t squares = 0;
    uint32_t largest = 0;
    for (uint32_t i = 0; i < count; i++)
    {
        int32_t deviation = (int32_t)samples[i] - center;
        uint32_t size = deviation < 0 ? -deviation : deviation;
        squares += (uint64_t)(deviation * deviation);
        if (size > largest) largest = size;
    }

    *mean = (float)sum / count;
    *rms = sqrtf((float)squares / count);
    *peak = (float)largest;
}

static void print_mic_bias(const uint16_t *samples, uint32_t count, uint32_t time_us)
{
    (void)time_us;
    float mean, rms, peak;
    block_stats(samples, count, &mean, &rms, &peak);
    printf("mic: bias %.3f V\n", platform_adc_volts(mean));
}

static void print_mic_level(const uint16_t *samples, uint32_t count, uint32_t time_us)
{
    (void)time_us;
    float mean, rms, peak;
    block_stats(samples, count, &mean, &rms, &peak);
    float v_per_code = 3.3f / 4096.0f;
    uint32_t window_ms = (uint32_t)(((uint64_t)count * 1000) / 44100);
    printf("mic: level %.1f mV rms, peak %.1f mV, %u ms\n", rms * v_per_code * 1000, peak * v_per_code * 1000, (unsigned)window_ms);
}

static void start_block(const command_t *cmd, uint32_t count, void (*callback)(const uint16_t *, uint32_t, uint32_t))
{
    if (platform_adc_busy()) { printf("error: adc busy\n"); return; }
    if (!block_task_start(count, callback)) { printf("error: adc busy\n"); return; }
}

static void cmd_mic_bias(const command_t *cmd)
{
    (void)cmd;
    start_block(cmd, 4410, print_mic_bias);
}

static void cmd_mic_level(const command_t *cmd)
{
    uint32_t ms = MIC_DEFAULT_WINDOW_MS;
    if (cmd->argc > 1) { printf("error: usage mic_level [<ms>]\n"); return; }
    if (cmd->argc == 1) {
        char *end;
        unsigned long val = strtoul(cmd->argv[0], &end, 10);
        if (*end != '\0') { printf("error: usage mic_level [<ms>]\n"); return; }
        ms = (uint32_t)val;
    }
    
    uint64_t count64 = ((uint64_t)ms * 44100) / 1000;
    if (count64 == 0 || count64 > 8192) { printf("error: ms must be 1..185\n"); return; }
    
    start_block(cmd, (uint32_t)count64, print_mic_level);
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
    { "get_voltage", "voltage on GP26, ADC input 0", cmd_get_voltage },
    { "get_temp", "chip temperature, degrees Celsius", cmd_get_temp },
    { "tm_start", "start telemetry: tm_start [<period_ms>]", cmd_tm_start },
    { "tm_stop", "stop telemetry", cmd_tm_stop },
    { "charge_on", "start charging RC circuit", cmd_charge_on },
    { "charge_off", "stop charging RC circuit", cmd_charge_off },
    { "timer_blink_start", "blink led by timer: timer_blink_start <period_ms>", cmd_timer_blink_start },
    { "timer_blink_stop", "stop timer blink, number of toggles", cmd_timer_blink_stop },
    { "cap_start", "start capture: cap_start <N> <period_us>", cmd_cap_start },
    { "cap_dump", "dump capture samples", cmd_cap_dump },
    { "dma_cap", "capture block via DMA: dma_cap <N>", cmd_dma_cap },
    { "stream_start", "start audio stream: stream_start [8|16]", cmd_stream_start },
    { "stream_stop", "stop audio stream", cmd_stream_stop },
    { "generate_tone", "generate tone: generate_tone <Hz>", cmd_generate_tone },
    { "wdt_enable", "enable watchdog: wdt_enable <timeout_ms>", cmd_wdt_enable },
    { "hang", "hang superloop", cmd_hang },
    { "reset_reason", "reason for last reset", cmd_reset_reason },
    { "mic_bias", "microphone DC bias voltage", cmd_mic_bias },
    { "mic_level", "microphone RMS and peak level: mic_level [<ms>]", cmd_mic_level },
};

const uint32_t api_command_count = sizeof(api_commands) / sizeof(api_commands[0]);
