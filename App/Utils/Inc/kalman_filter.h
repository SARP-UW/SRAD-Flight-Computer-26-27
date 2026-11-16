#pragma once

#include <stdbool.h>

typedef struct {
    float x[3];       // Height, velocity, acceleration
    float P[9];       // State covariance (3x3)
    float Q[9];       // Process noise covariance (3x3)
    bool initialized;
} KalmanFilter;

void kalman_init(KalmanFilter *kf,
                 float height,
                 float velocity,
                 float acceleration,
                 float height_var,
                 float velocity_var,
                 float acceleration_var,
                 const float process_noise[3][3]);


void kalman_predict(KalmanFilter *kf, float dt);

void kalman_update_baro(KalmanFilter *kf, float height);

void kalman_update_accel(KalmanFilter *kf, float acceleration);
