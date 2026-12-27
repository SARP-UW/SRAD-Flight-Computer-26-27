/**
 * @file Simulation/Mock Sensor Drivers/bmi088.h
 * @authors Shivani Palanikumar
 * @brief Mock IMU Driver
 */

#pragma once
#include "stm32f4xx_hal.h"
#include <stdint.h>



typedef struct {
    float accel_x; // Acceleration in the X direction (m/s^2)
    float accel_y; // Acceleration in the Y direction (m/s^2)
    float accel_z; // Acceleration in the Z direction (m/s^2)
    float gyro_x;  // Angular velocity around the X axis (rad/s)
    float gyro_y;  // Angular velocity around the Y axis (rad/s)
    float gyro_z;  // Angular velocity around the Z axis (rad/s)
} bmi088_data_t;

HAL_StatusTypeDef init_bmi088(void);
void bmi088_sim_set_data(float accel_x, float accel_y, float accel_z,
                         float gyro_x, float gyro_y, float gyro_z);
HAL_StatusTypeDef update_bmi088(bmi088_data_t *data);