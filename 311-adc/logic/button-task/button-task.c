#include "button-task.h"
#include "platform.h"
#include "systime/systime.h"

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
static button_task_callback_t on_press_cb;

void button_task_init(button_task_callback_t on_press)
{
    on_press_cb = on_press;
    state = BUTTON_RELEASED;
    press_count = 0;
    state_timer = 0;
}

bool button_task_is_pressed(void)
{
    return state == BUTTON_PRESSED || state == BUTTON_RELEASING;
}

uint32_t button_task_get_press_count(void) { return press_count; }

void button_task_handle(void)
{
    bool raw_pressed = platform_button_read();
    uint64_t now_us = systime_us();

    switch (state)
    {
    case BUTTON_RELEASED:
        if (raw_pressed) { state = BUTTON_PRESSING; state_timer = now_us; }
        break;
    case BUTTON_PRESSING:
        if (!raw_pressed) state = BUTTON_RELEASED;
        else if (now_us - state_timer >= DEBOUNCE_TIME_US) { 
            state = BUTTON_PRESSED; 
            press_count++; 
            if (on_press_cb) on_press_cb(); 
        }
        break;
    case BUTTON_PRESSED:
        if (!raw_pressed) { state = BUTTON_RELEASING; state_timer = now_us; }
        break;
    case BUTTON_RELEASING:
        if (raw_pressed) state = BUTTON_PRESSED;
        else if (now_us - state_timer >= DEBOUNCE_TIME_US) state = BUTTON_RELEASED;
        break;
    }
}
