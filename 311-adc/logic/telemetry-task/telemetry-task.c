#include "telemetry-task.h"
#include "platform/platform.h"
#include "systime/systime.h"

static telemetry_state_t state;
static uint32_t period_ms = 100;
static uint64_t last_us = 0;
static telemetry_task_callback_t on_record;

void telemetry_task_init(telemetry_task_callback_t callback)
{
    on_record = callback;
    state = TELEMETRY_STATE_IDLE;
    period_ms = 100;
}

bool telemetry_task_start(uint32_t new_period_ms)
{
    if (new_period_ms < 10) return false;
    period_ms = new_period_ms;
    state = TELEMETRY_STATE_RUN;
    last_us = systime_us() - (period_ms * 1000ULL);
    return true;
}

void telemetry_task_stop(void)
{
    state = TELEMETRY_STATE_IDLE;
}

telemetry_state_t telemetry_task_get_state(void)
{
    return state;
}

uint32_t telemetry_task_get_period_ms(void)
{
    return period_ms;
}

void telemetry_task_handle(void)
{
    if (state != TELEMETRY_STATE_RUN) return;
    
    if (systime_period_elapsed(&last_us, period_ms * 1000ULL))
    {
        telemetry_record_t rec;
        rec.time_us = systime_us();
        rec.voltage_v = platform_voltage_read();
        rec.temp_c = platform_temp_read();
        if (on_record) on_record(&rec);
    }
}
