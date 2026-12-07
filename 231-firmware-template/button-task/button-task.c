#include "button-task.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "led-task.h"

#define BUTTON_PIN 15
#define DEBOUNCE_TIME_US 20000

typedef enum {
    BUTTON_RELEASED,
    BUTTON_PRESSING,
    BUTTON_PRESSED,
    BUTTON_RELEASING
} button_state_t;

static button_state_t state;
static uint32_t press_count;
static uint64_t state_timer;

void button_task_init(void)
{
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);
    state = BUTTON_RELEASED;
    press_count = 0;
    state_timer = 0;
}

bool button_task_is_pressed(void)
{
    return state == BUTTON_PRESSED || state == BUTTON_RELEASING;
}

uint32_t button_task_get_press_count(void)
{
    return press_count;
}

void button_task_handle(void)
{
    // кнопка нажата, если на выводе ноль (подтяжка к питанию)
    bool raw_pressed = !gpio_get(BUTTON_PIN);
    uint64_t now_us = time_us_64();

    switch (state)
    {
    case BUTTON_RELEASED:
        if (raw_pressed)
        {
            state = BUTTON_PRESSING;
            state_timer = now_us;
        }
        break;
    case BUTTON_PRESSING:
        if (!raw_pressed)
        {
            state = BUTTON_RELEASED;
        }
        else if (now_us - state_timer >= DEBOUNCE_TIME_US)
        {
            state = BUTTON_PRESSED;
            press_count++;
            led_task_next_state();
        }
        break;
    case BUTTON_PRESSED:
        if (!raw_pressed)
        {
            state = BUTTON_RELEASING;
            state_timer = now_us;
        }
        break;
    case BUTTON_RELEASING:
        if (raw_pressed)
        {
            state = BUTTON_PRESSED;
        }
        else if (now_us - state_timer >= DEBOUNCE_TIME_US)
        {
            state = BUTTON_RELEASED;
        }
        break;
    }
}
