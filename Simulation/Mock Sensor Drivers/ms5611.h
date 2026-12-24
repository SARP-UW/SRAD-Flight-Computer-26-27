/**
 * @file Simulation/Mock Sensor Drivers/ms5611.h
 * @authors Shivani Palanikumar
 * @brief Mock Baro Driver
 */

#pragma once
#include "stm32f4xx_hal.h"
#include <stdint.h>



typedef enum {
    MS5611_OSR_256 = 0,
    MS5611_OSR_512,
    MS5611_OSR_1024,
    MS5611_OSR_2048,
    MS5611_OSR_4096
} ms5611_osr_t;

typedef struct {
    float pressure;    // Pressure in mbar
    float temperature; // Temperature in Kelvin
} ms5611_data_t;

HAL_StatusTypeDef init_ms5611(ms5611_osr_t osr);
void ms5611_sim_set_data(float pressure, float temperature);
HAL_StatusTypeDef request_ms5611_data(void);
HAL_StatusTypeDef update_ms5611(ms5611_data_t *data);