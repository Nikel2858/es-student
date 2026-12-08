#include "edge-task.h"
#include "systime/systime.h"

typedef enum {
    EDGE_IDLE,
    EDGE_DISCHARGE,
    EDGE_RISE,
    EDGE_CHARGE,
    EDGE_FALL,
} edge_state_t;

#define EMPTY_V 0.05f
#define RISE_V 2.0f
#define FULL_V 3.2f
#define FALL_V 1.3f
#define TIMEOUT_US 2000000

static edge_state_t state = EDGE_IDLE;
static platform_line_mode_t current_mode;
static edge_task_callback_t callback;
static uint64_t phase_start_us;
static uint32_t rise_time_us;

static void enter(edge_state_t new_state, bool high)
{
    state = new_state;
    phase_start_us = systime_us();
    platform_line_set(current_mode, high);
}

static void finish(bool ok)
{
    state = EDGE_IDLE;
    if (callback) {
        callback(current_mode, ok, rise_time_us, ok ? (uint32_t)(systime_us() - phase_start_us) : 0);
    }
}

bool edge_task_start(platform_line_mode_t mode, edge_task_callback_t on_done)
{
    if (state != EDGE_IDLE) return false;
    current_mode = mode;
    callback = on_done;
    rise_time_us = 0;
    enter(EDGE_DISCHARGE, false);
    return true;
}

void edge_task_handle(void)
{
    if (state == EDGE_IDLE) return;

    uint64_t now_us = systime_us();
    if (now_us - phase_start_us > TIMEOUT_US) {
        finish(false);
        return;
    }

    float v = platform_voltage_read();

    switch (state)
    {
    case EDGE_DISCHARGE:
        if (v < EMPTY_V) {
            enter(EDGE_RISE, true);
        }
        break;
    case EDGE_RISE:
        if (v > RISE_V) {
            rise_time_us = (uint32_t)(now_us - phase_start_us);
            enter(EDGE_CHARGE, true);
        }
        break;
    case EDGE_CHARGE:
        if (v > FULL_V) {
            enter(EDGE_FALL, false);
        }
        break;
    case EDGE_FALL:
        if (v < FALL_V) {
            finish(true);
        }
        break;
    default:
        break;
    }
}
