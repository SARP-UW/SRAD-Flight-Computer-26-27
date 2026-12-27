/**
 * @file Simulation/Mock Hardware Drivers/pyro.h
 * @authors Shivani Palanikumar
 * @brief Mock Pyro 
 */

 #pragma once

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    APOGEE,
    APOGEE_BACKUP,
    MAIN,
    MAIN_BACKUP,
} PyroChannel;

typedef struct {
    bool fired;
    double fire_time;
} PyroChannelStatus;

void pyro_sim_reset(void);

bool check_continuity(PyroChannel channel);

void fire_pyro(PyroChannel channel);

void pyro_sim_update(double current_time);

const PyroChannelStatus *get_pyro_status(void);

