/**
 * @file Simulation/Mock Sensor Drivers/ms5611.c
 * @authors Shivani Palanikumar
 * @brief Mock Baro Driver
 */
#include "ms5611.h"
#include "stm32f4xx_hal.h"
#include <stddef.h>

static ms5611_data_t sim_data = {0};
static int sim_initialized = 0;

HAL_StatusTypeDef init_ms5611(ms5611_osr_t selected_osr) {
    (void)selected_osr;
    sim_data = (ms5611_data_t){0};
    sim_initialized = 1;
    return HAL_OK;
}

// Call every timestep
void ms5611_sim_set_data(float pressure, float temperature) {
    sim_data.pressure = pressure;
    sim_data.temperature = temperature;
    sim_initialized = 1;
}

HAL_StatusTypeDef request_ms5611_data(void) {
    return sim_initialized ? HAL_OK : HAL_ERROR;
}

HAL_StatusTypeDef update_ms5611(ms5611_data_t *data) {
    if (data == NULL || !sim_initialized) {
        return HAL_ERROR;
    }

    *data = sim_data;
    return HAL_OK;
}