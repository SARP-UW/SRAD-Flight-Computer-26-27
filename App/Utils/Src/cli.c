/**
 * @file App/Utils/Src/cli.c
 * @authors Michael Zheng
 * @brief Command-line interface for communicating between the FC and host over USB
 */

#include "main.h"
#include "usbd_cdc_if.h"
#include <string.h>

#define USB_BUFLEN_BYTES 512

static uint8_t USB_TxBuf[USB_BUFLEN_BYTES];
static uint16_t USB_TxBufLen;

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

// ! wip
HAL_StatusTypeDef cli_append() { // Appends data to the USB transmit buffer
	if (USB_TxBufLen + len > USB_BUFLEN_BYTES) {
		return HAL_ERROR; // Buffer overflow
	}
	USBD_CDC_SetRxBuffer(&hUsbDeviceFS, USB_RxBuf);
	USBD_CDC_ReceivePacket(&hUsbDeviceFS);
	return HAL_OK;
}

// ! wip
HAL_StatusTypeDef cli_transmit() {
	HAL_StatusTypeDef status = CDC_Transmit_FS(USB_TxBuf, USB_TxBufLen)
	if (status == USBD_BUSY) {
		// handle busy state (e.g., wait and retry, or return an error)
		return HAL_BUSY;
	}
	else if (status != HAL_OK) {
		// handle transmission error (e.g., log it, retry, etc.)
		return HAL_ERROR;
	}
	return HAL_OK;
}

// Executes the last line received over USB
HAL_StatusTypeDef cli_update(State_Context *context) {
	if (!USB_RxFlag) {
		return HAL_ERROR;
	}	

	// After processing, reset the flag
	USB_RxFlag = 0;

	cli_append("> ");
	cli_transmit();

	// todo add command received msg

	// Reset for the next message
	USB_RxBufPosition = 0;
	USB_RxType = EMPTY;
	USB_RxFlag = 0;
}


	