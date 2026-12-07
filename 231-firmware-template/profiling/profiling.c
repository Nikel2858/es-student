#include "profiling.h"
#include "pico/stdlib.h"
#include <stddef.h>

typedef struct {
    const char *name;
    uint32_t start_time;
    uint32_t count;
    uint32_t sum_us;
    uint32_t max_us;
    bool active;
} stopwatch_t;

static stopwatch_t stopwatches[PROFILING_MAX_STOPWATCHES];

void profiling_stopwatch_init(uint32_t id, const char *name)
{
    if (id >= PROFILING_MAX_STOPWATCHES) return;
    stopwatches[id].name = name;
    stopwatches[id].count = 0;
    stopwatches[id].sum_us = 0;
    stopwatches[id].max_us = 0;
    stopwatches[id].active = false;
}

void profiling_start(uint32_t id)
{
    if (id >= PROFILING_MAX_STOPWATCHES || !stopwatches[id].name) return;
    stopwatches[id].start_time = time_us_32();
    stopwatches[id].active = true;
}

void profiling_stop(uint32_t id)
{
    if (id >= PROFILING_MAX_STOPWATCHES || !stopwatches[id].active) return;
    uint32_t now = time_us_32();
    uint32_t duration = now - stopwatches[id].start_time;
    stopwatches[id].count++;
    stopwatches[id].sum_us += duration;
    if (duration > stopwatches[id].max_us) {
        stopwatches[id].max_us = duration;
    }
    stopwatches[id].active = false;
}

bool profiling_get(uint32_t id, profiling_result_t *result)
{
    if (id >= PROFILING_MAX_STOPWATCHES || !stopwatches[id].name) return false;
    result->name = stopwatches[id].name;
    result->count = stopwatches[id].count;
    result->max_us = stopwatches[id].max_us;
    if (stopwatches[id].count > 0) {
        result->mean_us = (float)stopwatches[id].sum_us / stopwatches[id].count;
    } else {
        result->mean_us = 0.0f;
    }
    return true;
}

void profiling_reset(void)
{
    for (int i = 0; i < PROFILING_MAX_STOPWATCHES; i++) {
        stopwatches[i].count = 0;
        stopwatches[i].sum_us = 0;
        stopwatches[i].max_us = 0;
        stopwatches[i].active = false;
    }
}
