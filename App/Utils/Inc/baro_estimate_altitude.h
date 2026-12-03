/**
 * @file App/Utils/Inc/estimate_altitude.h
 * @authors Jude Merritt
 * @brief Altitude estimation algorithm based only on barometer readings
 */

#pragma once

#include "stm32f4xx_hal.h"

/**
 * @brief Configures the ground reference pressure and temperature for altitude estimation. 
 * 
 * IMPORTANT: This function should be called throughout the pre-flight state, and
 * should not be called during any other state. Note that the request_ms5611_data() funciton
 * MUST be called before this function, and that enough time must be allowed for the barometer
 * to complete its measurements. Conversion time depends on the barometer's oversampling ratio (OSR).
 * 
 * @return HAL_StatusTypeDef HAL_OK if the configuration was successful, or an error code otherwise.
 */
HAL_StatusTypeDef baro_configure_ground_pressure(void);

/**
 * @brief Estimates the altitude based on the current barometer readings and the configured ground reference.
 * Note that the request_ms5611_data() funciton MUST be called before this function, and that enough time must be allowed for the barometer
 * to complete its measurements. Conversion time depends on the barometer's oversampling ratio (OSR).
 * 
 * @param altitude pointer to a float variable to store the estimated altitude in meters.
 * @return HAL_StatusTypeDef HAL_OK if the estimation was successful, or an error code otherwise.
 */
HAL_StatusTypeDef baro_estimate_altitude(float *altitude);

/**
 * @brief Estimates the altitude based on the current barometer readings and the configured ground reference.
 * This funciton is the blocking version of baro_estimate_altitude(). It will block until the barometer has 
 * completed its measurements.
 * 
 * @param altitude pointer to a float variable to store the estimated altitude in meters.
 * @return HAL_StatusTypeDef HAL_OK if the estimation was successful, or an error code otherwise.
 */
HAL_StatusTypeDef baro_estimate_altitude_blk(float *altitude);