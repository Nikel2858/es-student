#include "pi-task.h"
#include "pico/stdlib.h"
#include <stdio.h>

typedef enum {
    PI_STATE_IDLE,
    PI_STATE_RUNNING,
    PI_STATE_DONE
} pi_state_t;

// один член ряда стоит около 585 тактов. при 125 МГц это 4.7 мкс.
// 0.5 мс = 500 мкс. 500 / 4.7 ≈ 100. Берем 100 членов за вызов.
#define PI_TERMS_PER_CALL 100

static pi_state_t state;
static uint32_t total_terms;
static uint32_t current_k;
static double sum;
static double sign;
static uint64_t start_us;
static uint64_t spent_us;
static double pi_value;

void pi_task_init(void)
{
    state = PI_STATE_IDLE;
}

bool pi_task_start(uint32_t terms)
{
    if (state == PI_STATE_RUNNING)
    {
        return false;
    }
    
    if (terms == 0)
    {
        return false;
    }

    total_terms = terms;
    current_k = 0;
    sum = 0.0;
    sign = 1.0;
    start_us = time_us_64();
    state = PI_STATE_RUNNING;
    return true;
}

void pi_task_handle(void)
{
    if (state != PI_STATE_RUNNING)
    {
        return;
    }

    uint32_t end_k = current_k + PI_TERMS_PER_CALL;
    if (end_k < current_k) // переполнение uint32_t
    {
        end_k = total_terms;
    }
    if (end_k > total_terms)
    {
        end_k = total_terms;
    }

    for (; current_k < end_k; current_k++)
    {
        sum += sign / (2.0 * current_k + 1.0);
        sign = -sign;
    }

    if (current_k >= total_terms)
    {
        pi_value = sum * 4.0;
        spent_us = time_us_64() - start_us;
        state = PI_STATE_DONE;
    }
}

const char* pi_task_get_result(void)
{
    static char result_buffer[64];
    if (state == PI_STATE_IDLE)
    {
        return "pi: not started\n";
    }
    else if (state == PI_STATE_RUNNING)
    {
        return "pi: running\n";
    }
    else
    {
        snprintf(result_buffer, sizeof(result_buffer), "pi: %.9f in %llu ms\n", pi_value, spent_us / 1000);
        return result_buffer;
    }
}

bool pi_task_is_done(void)
{
    return state == PI_STATE_DONE;
}
