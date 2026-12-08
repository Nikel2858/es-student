#include "platform.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#define LED_PIN 25
#define BUTTON1_PIN 15
#define BUTTON2_PIN 14

void platform_init(void)
{
    stdio_init_all();
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_init(BUTTON1_PIN);
    gpio_set_dir(BUTTON1_PIN, GPIO_IN);
    gpio_pull_up(BUTTON1_PIN);

    gpio_init(BUTTON2_PIN);
    gpio_set_dir(BUTTON2_PIN, GPIO_IN);
    gpio_pull_up(BUTTON2_PIN);
}

void platform_led_set(bool on)
{
    gpio_put(LED_PIN, on);
}

bool platform_button_read(platform_button_t button)
{
    if (button == PLATFORM_BUTTON_1) return !gpio_get(BUTTON1_PIN);
    if (button == PLATFORM_BUTTON_2) return !gpio_get(BUTTON2_PIN);
    return false;
}
