/**
 * @file Simulation/Mock Sensor Drivers/bmi088.c
 * @authors Shivani Palanikumar
 * @brief Mock IMU Driver
 */
#include "bmi088.h"
#include "stm32f4xx_hal.h"
#include <stddef.h>

static bmi088_data_t sim_data = {0};
static int sim_initialized = 0;

HAL_StatusTypeDef init_bmi088(void) {
    sim_data = (bmi088_data_t){0};
    sim_initialized = 1;
    return HAL_OK;
}

// RocketPy data in m/s^2 and rad/s; call every timestep
void bmi088_sim_set_data(float accel_x, float accel_y, float accel_z,
                         float gyro_x, float gyro_y, float gyro_z) {
    sim_data.accel_x = accel_x;
    sim_data.accel_y = accel_y;
    sim_data.accel_z = accel_z;
    sim_data.gyro_x  = gyro_x;
    sim_data.gyro_y  = gyro_y;
    sim_data.gyro_z  = gyro_z;
    sim_initialized  = 1;
}

HAL_StatusTypeDef update_bmi088(bmi088_data_t *data) {
    if (data == NULL || !sim_initialized) {
        return HAL_ERROR;
    }

    *data = sim_data;
    return HAL_OK;
}