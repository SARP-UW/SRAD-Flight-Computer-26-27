/**
 * @file App/Utils/Src/cli.c
 * @authors Michael Zheng
 * @brief Command-line interface for communicating between the FC and host over USB
 */

#include "cli.h"
#include "config.h"

#include "state_machine.h"
#include "extern_flash.h"
#include "w25q128jv.h"
#include "pyro.h"
#include "bmi088.h"
#include "ms5611.h"

#include "usbd_cdc_if.h"
#include "usbd_def.h"
#include <string.h>
#include <stdarg.h>

#define USB_BUFLEN_BYTES 512

extern USBD_HandleTypeDef hUsbDeviceFS;

static uint8_t USB_TxBuf[USB_BUFLEN_BYTES];
static uint16_t USB_TxBufPosition = 0; // tracks the index of the next empty byte in USB_TxBuf

typedef enum {
	EMPTY,   // no data (the last command was processed)
	COMMAND, // text command
	PACKET,  // raw Packet struct
	UNKNOWN // invalid
} RxType;
static char USB_RxBuf[USB_BUFLEN_BYTES];
static uint16_t USB_RxBufPosition = 0; // tracks the index of the next empty byte in USB_RxBuf

static volatile RxType USB_RxType = EMPTY; // Describes the current contents of USB_RxBuf
static volatile uint8_t USB_RxFlag = 0; // 1 indicates that a complete command has been received

void USB_RxCallback(uint8_t *Buf, uint32_t *Len) {
	if (USB_RxFlag == 1) {
		// Ignore new data if the previous command hasn't been processed yet
		// TODO return something over usb to indicate
		return;
	}
	if (*Len == 0) return;

	if (USB_RxType == EMPTY && Buf[0] == 0x00) { // First byte of the received data is 0x00, indicating a Packet struct
		USB_RxType = PACKET;
	} else if (USB_RxType == EMPTY) { // Otherwise, treat it as a command
		USB_RxType = COMMAND;
	// } else {
	// 	USB_RxType = UNKNOWN; // TODO: we don't know what to do with it
	}

	// If the received data exceeds the buffer size, reset the buffer and type to avoid overflow
	if (USB_RxBufPosition + *Len > USB_BUFLEN_BYTES - 1) {
		USB_RxBufPosition = 0;
		USB_RxType = EMPTY;
		// TODO: throw warning
		return;
	}

	// Append contents of buffer to RxBuf
	uint16_t search_start = USB_RxBufPosition; 
	memcpy(&USB_RxBuf[USB_RxBufPosition], Buf, *Len);
	USB_RxBufPosition += *Len;

	// If received data is a packet, check if the next byte after the struct is '\n' to indicate the end of the packet
	if (USB_RxType == PACKET) {
		if (USB_RxBufPosition < sizeof(Packet) + 1) {
			return; // We haven't received the end of the packet yet
		}

		if (USB_RxBuf[sizeof(Packet)] != '\n') {
			USB_RxType = UNKNOWN; // Safety check, the byte after the struct must be '\n'
			// TODO: throw warning
		}

		// If the above two issues weren't detected, we have a complete packet
		USB_RxBufPosition = sizeof(Packet) + 1; // Drop anything after the '\n'
		USB_RxFlag = 1;
		return;
	}

	// If received data is a command, replace \n with \0
	if (USB_RxType == COMMAND) {
		USB_RxBuf[USB_RxBufPosition] = '\0'; // Mark an end for strchr to stop searching
		char *newline_ptr = strchr(&USB_RxBuf[search_start], '\n'); // Store pointer to the location of '\n'
		if (newline_ptr == NULL) {
			// We haven't received a complete command yet
			return;
		}
	
		*newline_ptr = '\0'; // Replace '\n' with '\0'
		USB_RxFlag = 1;
	}
}

// HAL_StatusTypeDef cli_append(const char *input) { // Appends data to the USB transmit buffer
// 	uint16_t len = (uint16_t)strlen(input);
// 	if (USB_TxBufPosition + len > USB_BUFLEN_BYTES) {
// 		return HAL_ERROR; // Buffer overflow
// 	}

// 	memcpy(&USB_TxBuf[USB_TxBufPosition], input, len);
// 	USB_TxBufPosition += len;
// 	return HAL_OK;
// }

HAL_StatusTypeDef cli_transmit() {
	uint8_t status = CDC_Transmit_FS(USB_TxBuf, USB_TxBufPosition);
	if (status == USBD_BUSY) {
		// handle busy state (e.g., wait and retry, or return an error)
		return HAL_BUSY;
	} else if (status != USBD_OK) {
		// TODO: handle transmission error (e.g., log it, retry, etc.)
		USB_TxBufPosition = 0; // Reset buffer position on error
		return HAL_ERROR;
	}

	// Wait for transmit to finish - https://community.st.com/stm32-mcus-embedded-software-32/way-to-be-notified-on-cdc-transmit-complete-85297
	USBD_CDC_HandleTypeDef *cdc = (USBD_CDC_HandleTypeDef *)hUsbDeviceFS.pClassData;
	uint32_t start_time = HAL_GetTick();
	while (cdc->TxState != 0) {
		if (HAL_GetTick() - start_time > CLI_TX_TIMEOUT_MS) { // Exceed configured timeout
			USB_TxBufPosition = 0; // Reset buffer position on timeout
			return HAL_TIMEOUT;
		}
	}

	USB_TxBufPosition = 0; // Reset buffer position after successful transmission
	return HAL_OK;
}

void cli_printf(const char *fmt, ...) { // https://stackoverflow.com/questions/11302393/creating-a-customised-version-of-printf
	va_list args;
	va_start(args, fmt);
	int len = vsnprintf((char *)&USB_TxBuf[USB_TxBufPosition], (USB_BUFLEN_BYTES - USB_TxBufPosition), fmt, args);
	va_end(args);

	if (len < 0 || USB_TxBufPosition + len >= USB_BUFLEN_BYTES) {
		// TODO: handle error, output was cut off or buffer overflow
		return;
	}

	USB_TxBufPosition += len;
	cli_transmit();
}

/**
 * Message handling
 */

static bool compare_command(int argc, char *argv[], const char *word1, const char *word2) {
	if (argc < 1 || strcmp(argv[0], word1) != 0) { // Checks if a command exists, and if its name matches
        return false;
    }
	if (word2 == NULL) { // Valid match if there are no arguments for the command
        return true;
    }
	if (argc >= 2 && strcmp(argv[1], word2) == 0) { // Check if the second argument matches
        return true;
    }

	// Else for no match, return false
    return false;
}

static void handle_packet(State_Context *context) {
#ifndef ENABLE_SENSOR_EMULATION
	cli_printf("sensor emulation is disabled in config.h\n");
	return;
#endif

	cli_printf("received\n");
	bmi088_data_t imu_data;
	ms5611_data_t baro_data;

	memcpy(&imu_data, &USB_RxBuf[offsetof(Packet, bmi088_data)], sizeof(bmi088_data_t));
	memcpy(&baro_data, &USB_RxBuf[offsetof(Packet, ms5611_data)], sizeof(ms5611_data_t));

	sensor_emulation_imu_data = imu_data;
	sensor_emulation_baro_data = baro_data;

	cli_printf("ok\n");
}

static void handle_command(State curr_state, State_Context *context) {
	// Split the command into space-separated arguments
	char *argv[10]; // Maximum of 10 arguments
	int argc = 0;
	char *tokens = strtok(USB_RxBuf, " ");
	while (tokens != NULL && argc < 10) {
		argv[argc] = tokens;
		argc++;
		tokens = strtok(NULL, " ");
	}

	cli_printf("received\n");

	if (compare_command(argc, argv, "state_context", NULL)) {
		memcpy(&USB_TxBuf[USB_TxBufPosition], context, sizeof(State_Context));
		USB_TxBufPosition += sizeof(State_Context);
		cli_transmit();
		cli_printf("\n");
	} else if (compare_command(argc, argv, "status", NULL)) {
		cli_printf("state,%d\n", curr_state);
		cli_printf("uptime,%lu\n", HAL_GetTick());
#ifdef ENABLE_SENSOR_EMULATION
		cli_printf("sensor_emulation,enabled\n");
#else
		cli_printf("sensor_emulation,disabled\n");
#endif
		for (int i = 0; i < 4; i++) {
			cli_printf("pyro_continuity_%d,%d\n", i, check_continuity((PyroChannel)i));
		}
	} else if (compare_command(argc, argv, "pyro", "fire")) {
		if (argc != 4 || strcmp(argv[3], "confirm") != 0 || curr_state != PRE_FLIGHT) { // Safety checks
			cli_printf("[ERROR] Pyro fire did not meet safety conditions\n");
			return;
		}
		int channel = atoi(argv[2]);
		fire_pyro((PyroChannel)channel);
	} else if (compare_command(argc, argv, "sensor", "read")) {
		if (strcmp(argv[2], "bmi088") == 0) {
			bmi088_data_t imu_data;
			update_bmi088(&imu_data);
			cli_printf("accel,%.3f,%.3f,%.3f\n", imu_data.accel_x, imu_data.accel_y, imu_data.accel_z);
			cli_printf("gyro_velocity,%.3f,%.3f,%.3f\n", imu_data.gyro_x, imu_data.gyro_y, imu_data.gyro_z);
		} else if (strcmp(argv[2], "ms5611") == 0) {
			ms5611_data_t baro_data;
			update_ms5611(&baro_data);
			cli_printf("pressure,%.3f\n", baro_data.pressure);
			cli_printf("temperature,%.3f\n", baro_data.temperature);
		}
	} else if (compare_command(argc, argv, "flash", "dump")) {
		for (uint32_t address = 0; address < EXTERN_FLASH_SIZE_BYTES; address += 256) {
			Packet packet_data;
			HAL_StatusTypeDef status = read_packet(address, &packet_data);
			if (status != HAL_OK) {
				cli_printf("[ERROR] Failed to read flash at 0x%lx\n", address);
				break;
			}
			// Transmit packet_data
			memcpy(&USB_TxBuf[USB_TxBufPosition], &packet_data, sizeof(Packet));
			USB_TxBufPosition += sizeof(Packet);
			cli_transmit();
		}
		cli_printf("\n");
	} else if (compare_command(argc, argv, "flash", "erase")) {
		chip_erase();
	} else {
		cli_printf("[ERROR] Unknown command\n");
	}
}

// Executes the last line received over USB
HAL_StatusTypeDef cli_update(State curr_state, State_Context *context) {
	if (USB_RxFlag == 0) {
		return HAL_OK; // No new command received
	}

	if (USB_RxType == PACKET) {
		handle_packet(context);
	} else if (USB_RxType == COMMAND) {
		handle_command(curr_state, context);
	} else {
		cli_printf("[ERROR] Invalid message\n");
	}

	cli_printf("> ");
	HAL_StatusTypeDef status = cli_transmit();

	// Reset for the next message
	USB_RxBufPosition = 0;
	USB_RxType = EMPTY;
	USB_RxFlag = 0;

	return status;
}


	