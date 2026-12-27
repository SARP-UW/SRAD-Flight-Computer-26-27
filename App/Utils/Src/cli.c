/**
 * @file App/Utils/Src/cli.c
 * @authors Michael Zheng
 * @brief Command-line interface for communicating between the FC and host over USB
 */

#include "cli.h"

#include "state_machine.h"
#include "extern_flash.h"
#include "w25q128jv.h"
#include "pyro.h"
#include "bmi088.h"
#include "ms5611.h"

#include "usbd_cdc_if.h"
#include <string.h>

#define USB_BUFLEN_BYTES 512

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
	
		*newline_ptr = '\0';
		USB_RxFlag = 1;
	}
}

HAL_StatusTypeDef cli_append(const char *input) { // Appends data to the USB transmit buffer
	uint16_t len = (uint16_t)strlen(input);
	if (USB_TxBufLen + len > USB_BUFLEN_BYTES) {
		return HAL_ERROR; // Buffer overflow
	}

	memcpy(&USB_TxBuf[USB_TxBufPosition], input, len);
	USB_TxBufPosition += len;
	return HAL_OK;
}

HAL_StatusTypeDef cli_transmit() {
	HAL_StatusTypeDef status = CDC_Transmit_FS(USB_TxBuf, USB_TxBufLen);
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

static void cli_printf(const char *fmt, ...) { // https://stackoverflow.com/questions/11302393/creating-a-customised-version-of-printf
	va_list args;
	va_start(args, format);
	int len = vsnprintf((char *)&USB_TxBuf[USB_TxBufPosition], USB_BUFLEN_BYTES - USB_TxBufPosition, format, args);
	va_end(args);

	if (len < 0 || USB_TxBufPosition + len >= USB_BUFLEN_BYTES) {
		// Handle error: output was truncated or buffer overflow
		return;
	}

	USB_TxBufPosition += len;
}

static void handle_packet() {
#if DEBUG_MODE == 0
	cli_printf("ignored: sensor emulation is disabled in Release builds\n");
	return;
#endif


}

// Executes the last line received over USB
HAL_StatusTypeDef cli_update(State_Context *context) {
	if (USB_RxFlag == 0) {
		return OK; // No new command received
	}

	if (USB_RxType == PACKET) {
		handle_packet();
	} else if (USB_RxType == COMMAND) {
		handle_command(state, context);
	} else {
		cli_printf("invalid message\n");
	}

	cli_printf("> ");
	HAL_StatusTypeDef status = cli_transmit();

	// Reset for the next message
	USB_RxBufPosition = 0;
	USB_RxType = EMPTY;
	USB_RxFlag = 0;

	return status;
}


	