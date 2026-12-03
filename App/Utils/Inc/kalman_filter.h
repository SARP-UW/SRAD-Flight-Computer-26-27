/**
 * @file App/Utils/Inc/kalman_filter.h
 * @authors Jude Merritt
 * @brief The purpose of this Kalman fitler implementation is to estimate the
 * height, velocity, and acceleration of the rocket in order to predict apogee.
 * Most importantly, this filter should be able to filter out bad input from the
 * barometer when the rocket is supersonic, and account for noise in accelerometer
 * and barometer readings. 
 */

#pragma once

#include <stdbool.h>

/**
 * - X: The state vector, which contains the height, velocity, and acceleration of the rocket.
 *      As the Kalman filter is updated, this vector will be updated to provdie an estimate
 *      of the rocket's current state.
 * - P: The state covariance matrix, which represents the uncertainty in the state estimate. P grows
 *      when the Kalman filter is predicting the state, and shrinks when it updates it's predictions
 *      with measured data.
 * - Q: The process noise covariance matrix, which represents the uncertainty in the process model. A
 *      larger Q value indicates that the process model is less reliable, and the Kalman filter will
 *      rely more on the measurements.
 */
typedef struct {
    float x[3]; // Height, vertical velocity, vertical acceleration
    float P[9]; // State covariance (3x3)
    float Q[9]; // Process noise covariance (3x3)
    bool initialized;
} kalman_filter_t;

/**
 * @brief Initializes the Kalman filter with the given initial state and covariance values.
 * 
 * @param kf The Kalman filter structure to initialize.
 * @param init_height The initial height.
 * @param init_velocity The initial vertical velocity.
 * @param init_acceleration The initial vertical acceleration.
 * @param height_var The variance of the height measurement.
 * @param velocity_var The variance of the vertical velocity measurement.
 * @param acceleration_var The variance of the vertical acceleration measurement.
 * @param process_noise The process noise covariance matrix.
 */
void kalman_init(kalman_filter_t *kf, float init_height, float init_velocity, float init_acceleration,
                 float height_var, float velocity_var, float acceleration_var, const float process_noise[3][3]);

/**
 * @brief Predicts the next state of the Kalman filter based on the current state and the time step.
 * 
 * @param kf The Kalman filter structure updated based on the prediction.
 * @param dt The time step in seconds since the last prediction.
 */
void kalman_predict(kalman_filter_t *kf, float dt);

/**
 * @brief Updates the Kalman filter with a new barometer measurement.
 * 
 * @param kf The Kalman filter structure to update based on the new measurement.
 * @param height The new height measurement.
 */
void kalman_update_baro(kalman_filter_t *kf, float height);

/**
 * @brief Updates the Kalman filter with a new accelerometer measurement.
 * 
 * @param kf The Kalman filter structure to update based on the new measurement.
 * @param acceleration The new vertical acceleration measurement.
 */
void kalman_update_accel(kalman_filter_t *kf, float acceleration);
