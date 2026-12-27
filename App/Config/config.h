// This file contains all the important values that the client may need to change based on the users preferences.

//#define ENABLE_SENSOR_EMULATION // Disables pyro firing and spoofs sensor data using what is sent over the CLI

/**
 * PYROTECHNIC CHARGE SETTINGS:
 * 
 */
#define APOGEE_PYRO_BACKUP_DELAY_MS 2000
#define MAIN_PYRO_ALTITUDE_M 500.0f 
#define MAIN_PYRO_BACKUP_DELAY_MS 2000

/**
 * POST-FLIGHT LOGGING:
 * 
 */
#define POST_FLIGHT_LOGGING_DURATION_MS 15000

/**
 * IDLE DESCENT STATE:
 * 
 */
#define LANDING_DETECTION_MAX_VELOCITY 3.0f // m/s
#define LANDING_DETECTION_INTERVAL_MS 5000U
#define LANDING_DETECTION_ACCELERATION_TOLERANCE 2.0f // m/s^2

/**
 * FLIGHT COMPUTER ORIENTATION:
 * 
 * The flight computer can be oriented in six distinct ways. The front of the 
 * flight computer, which is defined in its SOP, can be pointed along the x, y, or z axis
 * of the rocket in either the positive or negative direction. 
 * 
 * The FC_ORIENTATION value should reflect the orientation of the flight computer when its
 * mounted in the rocket. The six possible values indicate the following orientations:
 * 
 * FC_ORIENTATION = 1: Front of the flight computer is pointing in the +x direction of the rocket.
 * FC_ORIENTATION = 2: Front of the flight computer is pointing in the -x direction of the rocket.
 * FC_ORIENTATION = 3: Front of the flight computer is pointing in the +y direction of the rocket.
 * FC_ORIENTATION = 4: Front of the flight computer is pointing in the -y direction of the rocket.
 * FC_ORIENTATION = 5: Front of the flight computer is pointing in the +z direction of the rocket.
 * FC_ORIENTATION = 6: Front of the flight computer is pointing in the -z direction of the rocket.
 * 
 * Pictures showing each of these orientations can be found in the flight computers SOP (linked below).
 */
#define FC_ORIENTATION 5

/**
 * CLI SETTINGS:
 */
#define CLI_TX_TIMEOUT_MS 200
