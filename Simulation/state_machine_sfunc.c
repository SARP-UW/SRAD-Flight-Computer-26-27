/**
 * @file Simulation/state_machine_sfunc.c
 * @authors Shivani Palanikumar
 * @brief S-function that runs the state machine in a Simulink simulation environment.
 *
 * Output ports:
 *   Port 0 (width 1): Altitude from State_Context (`context.altitude`, in meters)
 *   Port 1 (width 1): Current flight computer state (`State` enum value)
 *   Port 2 (width 4): Pyro fired state [APOGEE, APOGEE_BACKUP, MAIN, MAIN_BACKUP]
 *                     (0.0 = not fired, 1.0 = fired)
 */
#define S_FUNCTION_NAME state_machine_sfunc
#define S_FUNCTION_LEVEL 2

#include "simstruc.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#include "state_machine.h"
#include "pyro.h"
#include "buzzer.h"
#include "led.h"
#include "bmi088.h"
#include "ms5611.h"
#include "stm32f4xx_hal.h"
void ascent_interrupt_handler(void);

#ifndef MATLAB_MEX_FILE
#error "This S-function is intended for desktop simulation only."
#endif

#define NUM_PYRO_CHANNELS 4

// Prints sensor values periodically.
#define DEBUG_SENSOR_INPUTS 1

// Prints each state transition.
#define DEBUG_STATE_TRANSITIONS 1

// Prints pyro firing events immediately when a channel transitions from not-fired to fired.
#define DEBUG_PYRO_EVENTS 1

// Prints output values periodically.
#define DEBUG_OUTPUTS 1

// Instance data stored across simulation steps
typedef struct {
    State curr_state;
    State_Context context;
    uint32_t update_count;
    bool prev_pyro_fired[NUM_PYRO_CHANNELS]; // Tracks prior fired state to log edge events once
} InstanceData;

// Helper to map PyroChannel index (0..3) to a readable label for debug logs
static const char *pyro_channel_name(int idx) {
    switch (idx) {
        case APOGEE:        return "APOGEE";
        case APOGEE_BACKUP: return "APOGEE_BACKUP";
        case MAIN:          return "MAIN";
        case MAIN_BACKUP:   return "MAIN_BACKUP";
        default:            return "UNKNOWN";
    }
}

// Update simulated sensors
static void update_simulated_sensors(
    const real_T *accel_data,
    const real_T *gyro_data,
    const real_T *baro_data,
    const real_T *env_data
) {
    bmi088_sim_set_data(
        (float)accel_data[1],  // ax
        (float)accel_data[2],  // ay
        (float)accel_data[3],  // az
        (float)gyro_data[1],   // wx
        (float)gyro_data[2],   // wy
        (float)gyro_data[3]    // wz
    );

    // Convert pressure from Pa to mbar for ms5611 mock driver
    ms5611_sim_set_data(
        (float)(baro_data[1] / 100.0),   // pressure (mbar)
        (float)env_data[2]               // temperature (K)
    );
}

// Initialize sizes of inputs and outputs
static void mdlInitializeSizes(SimStruct *S)
{
    ssSetNumSFcnParams(S, 0);

    if (ssGetNumSFcnParams(S) != ssGetSFcnParamsCount(S)) {
        return;
    }

    if (!ssSetNumInputPorts(S, 4)) {
        return;
    }

    ssSetInputPortWidth(S, 0, 4);
    ssSetInputPortWidth(S, 1, 4);
    ssSetInputPortWidth(S, 2, 2);
    ssSetInputPortWidth(S, 3, 3);

    for (int i = 0; i < 4; i++) {
        ssSetInputPortDataType(S, i, SS_DOUBLE);
        ssSetInputPortComplexSignal(S, i, COMPLEX_NO);
        ssSetInputPortDirectFeedThrough(S, i, 1);
        ssSetInputPortRequiredContiguous(S, i, 1);
    }

    // 3 outputs: [0] altitude (1), [1] state (1), [2] pyro fired flags (4)
    if (!ssSetNumOutputPorts(S, 3)) {
        return;
    }

    ssSetOutputPortWidth(S, 0, 1);
    ssSetOutputPortWidth(S, 1, 1);
    ssSetOutputPortWidth(S, 2, NUM_PYRO_CHANNELS);

    for (int i = 0; i < 3; i++) {
        ssSetOutputPortDataType(S, i, SS_DOUBLE);
        ssSetOutputPortComplexSignal(S, i, COMPLEX_NO);
    }

    ssSetNumSampleTimes(S, 1);
    ssSetSimStateCompliance(S, USE_DEFAULT_SIM_STATE);
    ssSetOptions(S, SS_OPTION_EXCEPTION_FREE_CODE);
}

// Sample times for Simulink
static void mdlInitializeSampleTimes(SimStruct *S)
{
    ssSetSampleTime(S, 0, INHERITED_SAMPLE_TIME);
    ssSetOffsetTime(S, 0, 0.0);
}

#define MDL_START

static void mdlStart(SimStruct *S)
{
    mexPrintf("\n========================================\n");
    mexPrintf("[S-FUNCTION] mdlStart called\n");
    mexPrintf("========================================\n");

    InstanceData *data = (InstanceData *)calloc(1, sizeof(InstanceData));

    if (data == NULL) {
        ssSetErrorStatus(S, "Failed to allocate InstanceData");
        return;
    }

    data->curr_state = PRE_FLIGHT;
    data->context = (State_Context){0};
    data->update_count = 0;
    for (int i = 0; i < NUM_PYRO_CHANNELS; i++) {
        data->prev_pyro_fired[i] = false;
    }

    ssSetUserData(S, data);

    mexPrintf("[INIT] Initial state: %d\n", (int)data->curr_state);
    mexPrintf("[INIT] Initial altitude: %f\n", (double)data->context.altitude);

    buzzer_sim_reset();
    led_sim_reset();
    pyro_sim_reset();
    hal_sim_reset();

    mexPrintf("[INIT] Simulated peripherals reset\n");
    mexPrintf("[INIT] Initialization complete\n\n");
}

// Update
#define MDL_UPDATE

static void mdlUpdate(SimStruct *S, int_T tid)
{
    (void)tid;
    InstanceData *data = (InstanceData *)ssGetUserData(S);

    if (data == NULL) {
        mexPrintf("[ERROR] mdlUpdate: InstanceData is NULL\n");
        ssSetErrorStatus(S, "InstanceData is NULL in mdlUpdate");
        return;
    }

    // Current simulation time in seconds
    double curr_time = ssGetT(S);
    data->update_count++;

    // Sets time in ms for HAL tick
    hal_sim_set_tick_ms((uint32_t)(curr_time * 1000.0));

    // Reading inputs
    const real_T *accel_data = (const real_T *)ssGetInputPortSignal(S, 0);
    const real_T *gyro_data  = (const real_T *)ssGetInputPortSignal(S, 1);
    const real_T *baro_data  = (const real_T *)ssGetInputPortSignal(S, 2);
    const real_T *env_data   = (const real_T *)ssGetInputPortSignal(S, 3);

    // Prints out sensor values periodically (~every 1 s)
    if (DEBUG_SENSOR_INPUTS && fmod(curr_time, 1.0) < 1e-6) {
        mexPrintf("\n[UPDATE %lu] Time: %.4f s\n",
                  (unsigned long)data->update_count,
                  curr_time);

        mexPrintf("  ACCEL: ax=%.4f ay=%.4f az=%.4f\n",
                  accel_data[1], accel_data[2], accel_data[3]);

        mexPrintf("  GYRO: wx=%.4f wy=%.4f wz=%.4f\n",
                  gyro_data[1], gyro_data[2], gyro_data[3]);

        mexPrintf("  BARO: pressure=%.4f\n",
                  baro_data[1] / 100.0);

        mexPrintf("  ENV: altitude=%.4f temperature=%.4f\n",
                  env_data[1], env_data[2]);
    }

    // Update sensors and peripherals
    update_simulated_sensors(accel_data, gyro_data, baro_data, env_data);
    pyro_sim_update(curr_time);
    buzzer_sim_step(curr_time);

    // Update state machine
    State previous_state = data->curr_state;

    // Assumes 10 ms simulation step aligns with ascent interrupt cadence
    if (data->curr_state == ASCENT) {
        ascent_interrupt_handler();
    }

    data->curr_state = update_state(data->curr_state, &data->context);

    // Log pyro firing events as soon as a channel fires
    const PyroChannelStatus *pyro = get_pyro_status();
    if (DEBUG_PYRO_EVENTS && pyro != NULL) {
        for (int i = 0; i < NUM_PYRO_CHANNELS; i++) {
            if (pyro[i].fired && !data->prev_pyro_fired[i]) {
                mexPrintf(
                    "[PYRO FIRED] Channel: %s (%d) | fire_time (pyro_time): %.4f s | Altitude: %.4f\n",
                    pyro_channel_name(i),
                    i,
                    pyro[i].fire_time,
                    (double)data->context.altitude
                );
                data->prev_pyro_fired[i] = true;
            }
        }
    }

    if (DEBUG_STATE_TRANSITIONS) {
        if (previous_state != data->curr_state) {
            mexPrintf(
                "[TRANSITION] %d -> %d at %.4f s\n",
                (int)previous_state,
                (int)data->curr_state,
                curr_time
            );
        }
    }
}

// Outputs for Simulink
static void mdlOutputs(SimStruct *S, int_T tid)
{
    (void)tid;
    double curr_time = ssGetT(S);

    InstanceData *data = (InstanceData *)ssGetUserData(S);

    real_T *altitude_output = ssGetOutputPortRealSignal(S, 0);
    real_T *state_output    = ssGetOutputPortRealSignal(S, 1);
    real_T *pyro_output     = ssGetOutputPortRealSignal(S, 2);

    if (data == NULL) {
        mexPrintf("[ERROR] mdlOutputs: InstanceData is NULL\n");
        altitude_output[0] = -999.0;
        state_output[0]    = -999.0;
        for (int i = 0; i < NUM_PYRO_CHANNELS; i++) {
            pyro_output[i] = -999.0;
        }
        return;
    }

    altitude_output[0] = (real_T)data->context.altitude;
    state_output[0]    = (real_T)data->curr_state;

    // Output 0.0 (not fired) or 1.0 (fired) for each pyro channel
    const PyroChannelStatus *pyro = get_pyro_status();
    for (int i = 0; i < NUM_PYRO_CHANNELS; i++) {
        pyro_output[i] = (pyro != NULL && pyro[i].fired) ? 1.0 : 0.0;
    }

    // Prints out altitude, state, and pyro status periodically (~every 1 s)
    if (DEBUG_OUTPUTS && fmod(curr_time, 1.0) < 1e-6) {
        mexPrintf(
            "[OUTPUT] Altitude: %.4f | State: %.4f | Pyro [AP, AP_B, MN, MN_B]: [%.0f, %.0f, %.0f, %.0f]\n",
            (double)altitude_output[0],
            (double)state_output[0],
            (double)pyro_output[0],
            (double)pyro_output[1],
            (double)pyro_output[2],
            (double)pyro_output[3]
        );
    }
}

// Terminate
static void mdlTerminate(SimStruct *S)
{
    mexPrintf("\n[S-FUNCTION] mdlTerminate called\n");

    InstanceData *data = (InstanceData *)ssGetUserData(S);

    if (data != NULL) {
        mexPrintf("[TERMINATE] Total updates: %lu\n",
                  (unsigned long)data->update_count);

        free(data);
        ssSetUserData(S, NULL);
    }
}

#ifdef MATLAB_MEX_FILE
#include "simulink.c"
#else
#include "cg_sfun.h"
#endif