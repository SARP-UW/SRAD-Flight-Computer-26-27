#include "pyro.h"

static PyroChannelStatus pyro_status[4];
static double sim_time = 0.0;

static bool is_valid_channel(PyroChannel channel) {
    return (channel >= APOGEE) && (channel <= MAIN_BACKUP);
}

void pyro_sim_reset(void) {
    for (int i = 0; i < 4; i++) {
        pyro_status[i].fired = false;
        pyro_status[i].fire_time = 0.0;
    }
    sim_time = 0.0;
}

bool check_continuity(PyroChannel channel) {
    if (!is_valid_channel(channel)) {
        return false;
    }
    // Mock continuity check: channel is connected/valid in simulation
    return true;
}

void fire_pyro(PyroChannel channel) {
    if (!is_valid_channel(channel)) {
        return;
    }
    if (!pyro_status[channel].fired) {
        pyro_status[channel].fired = true;
        pyro_status[channel].fire_time = sim_time;
    }
}

void pyro_sim_update(double current_time) {
    sim_time = current_time;
}

const PyroChannelStatus *get_pyro_status(void) {
    return pyro_status;
}