#include "block-task.h"
#include <stddef.h>
#include "platform/platform.h"

static uint32_t expected_count;
static block_task_callback_t callback;

bool block_task_start(uint32_t count, block_task_callback_t on_block)
{
    if (platform_adc_busy()) return false;
    if (!platform_block_start(count)) return false;
    expected_count = count;
    callback = on_block;
    return true;
}

void block_task_handle(void)
{
    if (callback == NULL || !platform_block_done()) return;

    block_task_callback_t cb = callback;
    callback = NULL;
    cb(platform_block_samples(), expected_count, platform_block_time_us());
}
