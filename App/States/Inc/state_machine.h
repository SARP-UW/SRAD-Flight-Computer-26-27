/**
 * @file App/States/Src/state_machine.c
 * @authors Jude Merritt
 * @brief State machine interface
 */

#pragma once

#include <stdint.h>
#include "states.h"
#include "kalman_filter.h"
#include "stm32f4xx_hal.h"

/**
 * @brief Structure to hold the context of the current state:
 *        - flight start time (time when the rocket was launched)
 *        - altitude (current altitude)
 *        - apogee pyro time (time when apogee pyro was fired)
 *        - main pyro time (time when main pyro was fired)
 *        - post flight start time (time when post flight state was entered)
 *        - imu_status (current imu status: HAL_OK, HAL_ERROR, etc.)
 *        - baro_status (current barometer status: HAL_OK, HAL_ERROR, etc.)
 *        - Prev_state (the state before the current state)
 */
typedef struct {
    uint32_t flight_start_time;
    float altitude;
    uint32_t apogee_pyro_time;
    uint32_t main_pyro_time;
    uint32_t post_flight_start_time; // Time when the rocket is grounded
    HAL_StatusTypeDef imu_status;
    HAL_StatusTypeDef baro_status;
    State prev_state; // Previous state before the current state
} __attribute__((packed)) State_Context;

/**
 * @brief Updates the state machine based on the next state and the current context.
 * 
 * @param next_state The next state to transition to.
 * @param context Pointer to the State_Context structure that holds the current state information.
 * @return The updated state after processing the next state.
 */
State update_state(State next_state, State_Context *context);