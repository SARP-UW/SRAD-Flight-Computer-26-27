/**
 * @file App/Utils/Inc/linear_regression.h
 * @authors Jude Merritt
 * @brief The purpose of this linear regression implementation is to predict
 * the apogee of a rocket's flight based on altitude measurements that are recieved
 * every timeDiff seconds.
 */

// The WINDOW_SIZE constant defines the number of altitude measurements to use for linear regression.
#define WINDOW_SIZE 20

/**
 * @brief Computes the slope of the best-fit line for the given altitude data using linear regression.
 * 
 * @param data An array of altitude measurements.
 * @param timeDiff The time difference in seconds between each measurement.
 * @return The slope of the best-fit line.
 */
float LinearRegressionGetSlope(const float data[WINDOW_SIZE], float timeDiff);