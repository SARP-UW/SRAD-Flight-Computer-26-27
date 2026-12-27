/**
 * @file Simulation/Mock Hardware Drivers/led.c
 * @authors Shivani Palanikumar
 * @brief Mock LED driver
 */

#include "led.h"

static int led_states[NUM_LEDS] = {0, 0, 0, 0, 0};

// conver LED name to index (helper function)
static int led_to_index(led_t led)
{
    switch (led) {
        case LED_MCU:
            return 0;
        case LED_APOGEE:
            return 1;
        case LED_APOGEE_BACKUP:
            return 2;
        case LED_MAIN:
            return 3;
        case LED_MAIN_BACKUP:
            return 4;
        default:
            return -1;
    }
}


void led_on(led_t led)
{
    int index = led_to_index(led);

    if (index >= 0) {
        led_states[index] = 1;
    }
}


void led_off(led_t led)
{
    int index = led_to_index(led);

    if (index >= 0) {
        led_states[index] = 0;
    }
}


void led_toggle(led_t led)
{
    int index = led_to_index(led);

    if (index >= 0) {
        led_states[index] = !led_states[index];
    }
}


// Return pointer to LED state array
const int *get_led_states(void)
{
    return led_states;
}


// Reset all leds
void led_sim_reset(void)
{
    for (int i = 0; i < NUM_LEDS; i++) {
        led_states[i] = 0;
    }
}
