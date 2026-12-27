/**
 * @file App/States/Inc/ascent.c
 * @authors Jude Merritt
 * @brief Ascent state draft
 */

/**
 * Notes:
 * - Still haven't decided what to do about errors in update_ascent.
 * - We'll fire backup apogee pyro in the descent state, after two seconds have elapsed since apogee was detected.
 * - ascent.h documentation should probably be improved to better describe the state operations.
 * - Write data to flash memory
 * - Process noise may need to be tuned for better performance.
 * - Make sure that sensors are calibrated.
 * - Take care that Q and R are tuned properly for the kalman fitler. (jude).
 * - The first time we read altitude it will likely be 0 because we have not requested data yet. This may be a very minor problem.
 * - PROBLEM: If there is an error in the baro or imu data is still procesed. Maybe be good to check for an error and/or
 *   bad data any only process it if it seems good. 
 * - Should have some other condition to prevent early apogee detection. Maybe some amount of time that needs to 
 *   pass before we can detect apogee. User could choose this time.
 * - Add arming check in pyro fire section?
 * - IMPORTANT: Change Kalman filter to rely on baro far less when high velocity, but not ignore it completely.
 *   Altus Metrum release notes state that ignoring the baro outright can cause early deployment when the
 *   rocket decelarates rapidly. 
 */

#include <stdint.h>
#include <stdbool.h>
#include "kalman_filter.h"
#include "stm32f4xx_hal.h"
#include "tim.h"
#include "bmi088.h"
#include "ms5611.h"
#include "pyro.h"
#include "ascent.h"
#include "linear_regression.h"
#include "baro_estimate_altitude.h"

/**
 * These values represent the initial state of the rocket upon entering
 * the ascent state. The units are m, m/s, and m/s^2.
 */
#define INITIAL_HEIGHT 5.0f
#define INITIAL_VELOCITY 2.0f
#define INITIAL_ACCELERATION 2.5f

/**
 * These values represent how uncertain we are about the initial state
 * of the rocket upon entering the ascent state. Note that these values are
 * estimates, and have not yet been tuned through experimentation and testing.
 */
#define INITIAL_HEIGHT_VAR 25.0f // 5m standard deviation
#define INITIAL_VELOCITY_VAR 4.0f // 2 m/s standard deviation
#define INITIAL_ACCELERATION_VAR 0.25f // 0.5 m/s^2 standard deviation

/** 
 * The process noise describes the noise produced by factors external to the flight
 * computer (e.g. the rocket's oscilations, sudden changes in pressure, temperature).
 * This matrix should be tuned through experimentation and testing. I is also possible
 * to have this matrix depend on time, but for now it is constant. 
 */
const float process_noise[3][3] = {
    {0.1f, 0.0f, 0.0f},
    {0.0f, 0.1f, 0.0f},
    {0.0f, 0.0f, 0.1f}
};

volatile float altitudes_m[WINDOW_SIZE] = {0}; // Array to hold the last WINDOW_SIZE altitude measurements
volatile uint8_t num_meas_in_array = 0;

static bmi088_data_t imu_data;
kalman_filter_t kalman_filter;
HAL_StatusTypeDef status;
volatile float altitude_m = 0;
bool state_initialized = false;

State update_ascent (State_Context *context) {
    context->prev_state = ASCENT;

    if (!state_initialized) {
        kalman_init(&kalman_filter, INITIAL_HEIGHT, INITIAL_VELOCITY, INITIAL_ACCELERATION, 
                    INITIAL_HEIGHT_VAR, INITIAL_VELOCITY_VAR, INITIAL_ACCELERATION_VAR, process_noise);

        __HAL_TIM_SET_COUNTER(&htim4, 0); // Reset the timer counter to 0
        HAL_TIM_Base_Start_IT(&htim4);

        state_initialized = true;
    }

    /**
     * A linear regression is performed on the last WINDOW_SIZE altitude measurements to determine the
     * slope of the altitude over time. If the slope is negative and below a certain threshold, it indicates
     * that the rocket has reached apogee and is now descending. In this case, the apogee pyro is fired, and
     * the state transitions to DESCENT.
     */
    if (num_meas_in_array == WINDOW_SIZE) {
        float slope = LinearRegressionGetSlope(altitudes_m, 0.01f); // 10ms interval between measurements

        if (slope < -2.0f) { // Threshold for detecting apogee (m/s)
            context->apogee_pyro_time = HAL_GetTick();
            fire_pyro(APOGEE);

            HAL_TIM_Base_Stop_IT(&htim4);
            return DESCENT;
        }
    }

    return ASCENT;
}

void ascent_interrupt_handler() {
    status = update_bmi088(&imu_data); //Get imu data
    if (status != HAL_OK) {
        // Do something
    }

    status = baro_estimate_altitude(&altitude_m); // Get barometer altitude data
    if (status != HAL_OK) {
        // Do something
    }

    if (num_meas_in_array < WINDOW_SIZE) {
        altitudes_m[num_meas_in_array] = altitude_m;
        num_meas_in_array++;
    } else {
        // Shift the array to make room for the latest measurement
        for (int i = 0; i < WINDOW_SIZE - 1; i++) {
            altitudes_m[i] = altitudes_m[i + 1];
        }

        altitudes_m[WINDOW_SIZE - 1] = altitude_m;
    }

    status = request_ms5611_data(); // Request new barometer data so that it will be ready for the next interrupt
    if (status != HAL_OK) {
        // Do something
    }

    // Update the Kalman filter with the latest measurements
    kalman_predict(&kalman_filter, 0.01f); // 10ms interval between calls
    kalman_update_accel(&kalman_filter, imu_data.accel_z);
    kalman_update_baro(&kalman_filter, altitude_m);
}