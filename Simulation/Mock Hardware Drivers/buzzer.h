/**
 * @file Simulation/Mock Hardware Drivers/buzzer.h
 * @authors Shivani Palanikumar
 * @brief Mock Buzzer Driver
 */

#pragma once
#include <stdint.h>
#include <stdbool.h>


void buzzer_set_frequency_hz(uint32_t frequency_hz);
void buzzer_on(void);
void buzzer_off(void);

void buzzer_beep(void);
void buzzer_beep_set(uint32_t duration_on_ms,uint32_t duration_off_ms);
void buzzer_sound_for(uint32_t duration_ms);
void buzzer_stop_beeping(void);

// sim  functions
void buzzer_sim_step(double current_time);
void buzzer_sim_reset(void);

//getters for output
bool buzzer_is_on(void);



