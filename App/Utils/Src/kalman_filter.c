/**
 * @file App/Utils/Src/kalman_filter.c
 * @authors Jude Merritt
 * @brief Kalman filter implementation
 */

/**
 * NOTES:
 * 1. The Q matrix, which represents the process noise covariance, should be tuned through
 *    exerimental testing.
 * 2. The R_BARO and R_ACCEL values, which represent the measurement noise covariance for the
 *    barometer and accelerometer respectively, should also be tuned through experimental testing.
 */

 /**
  * Helpful References:
  * - https://kalmanfilter.net/
  * - https://www.youtube.com/playlist?list=PLUeHTafWecAVRogm-cRiYfydRMFUpqJok
  * - https://www.youtube.com/playlist?list=PLX2gX-ftPVXU3oUFNATxGXY90AULiqnWT 
  */

#include "kalman_filter.h"
#include "matrix.h"

#include <stddef.h>

#define MAX_VELOCITY 200.0f  // Maximum velocity for trusting the barometer (m/s)

static const float R_BARO = 4.0f;  // 2 m standard deviation
static const float R_ACCEL = 0.09f; // 0.3 m/s² standard deviation

void kalman_init(kalman_filter_t *kf, float init_height, float init_velocity, float init_acceleration,
                 float height_var, float velocity_var, float acceleration_var, const float process_noise[3][3]) {
    if (kf == NULL || process_noise == NULL) {
        return;
    }

    // Initialize state vector
    kf->x[0] = init_height;
    kf->x[1] = init_velocity;
    kf->x[2] = init_acceleration;

    // Initialize covariance and process noise matrices
    matrix_zero(kf->P, 3, 3);

    // Set initial state variances
    kf->P[0] = height_var;
    kf->P[4] = velocity_var;
    kf->P[8] = acceleration_var;

    // Initialize process noise matrix
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            kf->Q[i * 3 + j] = process_noise[i][j];
        }
    }

    kf->initialized = true;
}

void kalman_predict(kalman_filter_t *kf, float dt) {
    if (kf == NULL || !kf->initialized || dt <= 0.0f) {
        return;
    }

    float dt2 = dt * dt;

    // State transition matrix
    float F[9] = {
        1.0f, dt, 0.5f * dt2,
        0.0f, 1.0f, dt,
        0.0f, 0.0f, 1.0f
    };

    // Temporary matrix storage
    float Ft[9];
    float FP[9];
    float FPFT[9];
    float Pnew[9];

    float xnew[3];

    // Predict state: x = F * x
    matrix_multiply(F, kf->x, xnew, 3, 3, 1);

    // Transpose state transition matrix
    matrix_transpose(F, Ft, 3, 3);

    // Predict process covariance: P = F * P * F^T + Q
    matrix_multiply(F, kf->P, FP, 3, 3, 3);
    matrix_multiply(FP, Ft, FPFT, 3, 3, 3);
    matrix_add(FPFT, kf->Q, Pnew, 3, 3);

    matrix_copy(xnew, kf->x, 3, 1);
    matrix_copy(Pnew, kf->P, 3, 3);
}

static void kalman_update(kalman_filter_t *kf, float z, float R, int index) {
    if (kf == NULL || !kf->initialized || R <= 0.0f) {
        return;
    }

    float S = kf->P[index * 3 + index] + R;

    if (S <= 0.0f) {
        return;
    }

    // Kalman gain
    float K[3];

    for (int i = 0; i < 3; i++) {
        K[i] = kf->P[i * 3 + index] / S;
    }


    float innovation = z - kf->x[index];

    // Update state estimate
    for (int i = 0; i < 3; i++) {
        kf->x[i] += K[i] * innovation;
    }

    // Save relevant covariance row
    float row[3];

    for (int j = 0; j < 3; j++) {
        row[j] = kf->P[index * 3 + j];
    }

    // Update covariance
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            kf->P[i * 3 + j] -= K[i] * row[j];
        }
    }
}

void kalman_update_baro(kalman_filter_t *kf, float height) {
    if (kf == NULL || !kf->initialized)
        return;

    /**
     * Ignore barometer measurements above maximum velocity. This is done
     * to prevent the Kalman filter from being influenced by erroneous barometer
     * readings while the rocket is near or above mach 1.
     */
    if (kf->x[1] > MAX_VELOCITY)
        return;

    kalman_update(kf, height, R_BARO, 0);
}

void kalman_update_accel(kalman_filter_t *kf, float acceleration) {
    kalman_update(kf, acceleration, R_ACCEL, 2);
}