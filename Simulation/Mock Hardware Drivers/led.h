
/**
 * @file Simulation/Mock Hardware Drivers/led.h
 * @authors Shivani Palanikumar
 * @brief Mock LED driver
 */

#pragma once
typedef enum {
    LED_MCU,
    LED_APOGEE,
    LED_APOGEE_BACKUP,
    LED_MAIN,
    LED_MAIN_BACKUP
} led_t;

#define NUM_LEDS 5

void led_on(led_t led);
void led_off(led_t led);
void led_toggle(led_t led);

// Simulation functions
const int *get_led_states(void);
void led_sim_reset(void);


