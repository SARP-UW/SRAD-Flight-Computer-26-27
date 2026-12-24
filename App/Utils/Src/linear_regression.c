/**
 * @file App/Utils/Src/linear_regression.c
 * @authors Jude Merritt
 * @brief Linear regression implementation
 */

#include "linear_regression.h"

float LinearRegressionGetSlope(const float data[WINDOW_SIZE], float timeDiff) {
    float meanAltitude = 0.0f;

    for (int i = 0; i < WINDOW_SIZE; i++) {
        meanAltitude += data[i];
    }

    meanAltitude /= WINDOW_SIZE;

    float numerator = 0.0f;
    float denominator = 0.0f;

    for (int i = 0; i < WINDOW_SIZE; i++) {
        float dt = i * timeDiff;
        float dh = data[i] - meanAltitude;

        numerator += dt * dh;
        denominator += dt * dt;
    }

    if (denominator == 0.0f) {
        return 0.0f;
    }

    return numerator / denominator;
}