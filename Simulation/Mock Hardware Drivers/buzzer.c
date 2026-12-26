/**
 * @file Simulation/Mock Hardware Drivers/buzzer.c
 * @authors Shivani Palanikumar
 * @brief Mock Buzzer Driver
 */

#include "buzzer.h"
#include <stdbool.h>

static bool buzzer_enabled = false;
static uint32_t buzzer_frequency ;
static float buzzer_duty_cycle = 0.0f;

// Simulated timing
static double sim_time = 0.0;
static double buzzer_start_time = 0.0;
static double buzzer_duration = 0.0;

static bool buzzer_timed = false;


// Set buzzer frequency
void buzzer_set_frequency_hz(uint32_t frequency_hz)
{
    buzzer_frequency = frequency_hz;
    buzzer_duty_cycle = 0.5f;
}


// Manually turn buzzer on
void buzzer_on(void)
{
    buzzer_enabled = true;
    buzzer_timed = false;
}


// Manually turn buzzer off
void buzzer_off(void)
{
    buzzer_enabled = false;
    buzzer_timed = false;
}



void buzzer_beep(void)
{
    buzzer_set_frequency_hz(4800);
    buzzer_on();
}


// Beep with duration (simplified to one timed beep)
void buzzer_beep_set(uint32_t duration_on_ms,uint32_t duration_off_ms)
{
    buzzer_set_frequency_hz(4800);
    buzzer_sound_for(duration_on_ms);
}


// Turn buzzer on for a specified duration
void buzzer_sound_for(uint32_t duration_ms)
{
    buzzer_set_frequency_hz(4000);

    buzzer_enabled = true;

    buzzer_start_time = sim_time;
    buzzer_duration = duration_ms / 1000.0;

    buzzer_timed = true;

    if (duration_ms == 0) {
        buzzer_enabled = false;
        buzzer_timed = false;
    }
}


// Stop buzzer
void buzzer_stop_beeping(void)
{
    buzzer_off();
}


// Called every simulation timestep
void buzzer_sim_step(double current_time)
{
    sim_time = current_time;

    if (buzzer_timed && (sim_time - buzzer_start_time >= buzzer_duration)) // for buzzer_sound_for
    {
        buzzer_enabled = false;
        buzzer_timed = false;
    }
}


// Reset simulation state
void buzzer_sim_reset(void)
{
    buzzer_enabled = false;
    buzzer_frequency = 0;
    buzzer_duty_cycle = 0.0f;

    sim_time = 0.0;
    buzzer_start_time = 0.0;
    buzzer_duration = 0.0;

    buzzer_timed = false;
}


// Getter functions
bool buzzer_is_on(void)
{
    return buzzer_enabled;
}

