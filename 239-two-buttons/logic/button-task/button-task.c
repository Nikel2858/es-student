#include "button-task.h"
#include "systime/systime.h"

#define DEBOUNCE_TIME_US 20000

typedef enum {
    BUTTON_RELEASED,
    BUTTON_PRESSING,
    BUTTON_PRESSED,
    BUTTON_RELEASING
} button_state_t;

typedef struct {
    button_state_t state;
    uint32_t press_count;
    uint64_t state_timer;
    button_task_callback_t on_press_cb;
} button_context_t;

static button_context_t buttons[PLATFORM_BUTTON_COUNT];

void button_task_init(platform_button_t button, button_task_callback_t on_press)
{
    buttons[button].on_press_cb = on_press;
    buttons[button].state = BUTTON_RELEASED;
    buttons[button].press_count = 0;
    buttons[button].state_timer = 0;
}

bool button_task_is_pressed(platform_button_t button)
{
    return buttons[button].state == BUTTON_PRESSED || buttons[button].state == BUTTON_RELEASING;
}

uint32_t button_task_get_press_count(platform_button_t button)
{
    return buttons[button].press_count;
}

void button_task_handle(void)
{
    uint64_t now_us = systime_us();

    for (int i = 0; i < PLATFORM_BUTTON_COUNT; i++)
    {
        bool raw_pressed = platform_button_read((platform_button_t)i);
        switch (buttons[i].state)
        {
        case BUTTON_RELEASED:
            if (raw_pressed) { buttons[i].state = BUTTON_PRESSING; buttons[i].state_timer = now_us; }
            break;
        case BUTTON_PRESSING:
            if (!raw_pressed) buttons[i].state = BUTTON_RELEASED;
            else if (now_us - buttons[i].state_timer >= DEBOUNCE_TIME_US) { 
                buttons[i].state = BUTTON_PRESSED; 
                buttons[i].press_count++; 
                if (buttons[i].on_press_cb) buttons[i].on_press_cb(); 
            }
            break;
        case BUTTON_PRESSED:
            if (!raw_pressed) { buttons[i].state = BUTTON_RELEASING; buttons[i].state_timer = now_us; }
            break;
        case BUTTON_RELEASING:
            if (raw_pressed) buttons[i].state = BUTTON_PRESSED;
            else if (now_us - buttons[i].state_timer >= DEBOUNCE_TIME_US) buttons[i].state = BUTTON_RELEASED;
            break;
        }
    }
}
