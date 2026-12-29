/**
 * @file App/States/Inc/ascent.h
 * @authors Jude Merritt
 * @brief Ascent state draft
 */

#pragma once

#include "state_machine.h"

/**
 * @brief Runs the ascent state operations, and returns either the ASCENT, or DESCENT
 *        state based on the current conditions. While in this state, the flight computer 
 *        reads the imu and barometer at 100Hz, and uses a Kalman Filter to estimate altitude,
 *        velocity, and acceleration. Using that data, at attempts to predict apogee, after which
 *        it fires a pyrotechnic charge to deploy the rockets parachute. 
 * 
 * @param context pointer to the State_Context structure that holds the current state information.
 * @return The updated state (ASCENT or DESCENT).
 */
State update_ascent(State_Context *context);

void ascent_interrupt_handler();