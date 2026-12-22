/**
 * @file App/Utils/Src/cli.c
 * @authors Michael Zheng
 * @brief Command-line interface for communicating between the FC and host over USB
 */

#include "main.h"
#include "usbd_cdc_if.h"

#define USB_BUFLEN_BYTES 512

static uint8_t USB_TxBuf[USB_BUFLEN_BYTES];
static uint16_t USB_TxBufLen;

typedef enum {
	EMPTY,   // no data (the last command was processed)
	COMMAND, // text command
	PACKET,  // raw Packet struct
	UNKNOWN
} RxType;
static char USB_RxBuf[USB_BUFLEN_BYTES];
static uint16_t USB_RxBufPosition = 0; // tracks current index in the USB_RxBuf for appending new data

static volatile RxType USB_RxType = EMPTY; // Describes the current contents of USB_RxBuf
static volatile uint8_t USB_RxFlag = 0; // 1 indicates that a complete command has been received

void USB_RxCallback(uint8_t *Buf, uint32_t *Len) {
	if (USB_RxFlag == 1) {
		// Ignore new data if the previous command hasn't been processed yet
		// TODO return something over usb to indicate
		return;
	}

	if (USB_RxType == EMPTY && Buf[0] == 0x00) { // First byte of the received data is 0x00, indicating a Packet struct
		USB_RxType = PACKET;
	} else if (USB_RxType == EMPTY) { // Otherwise, treat it as a command
		USB_RxType = COMMAND;
	// } else {
	// 	USB_RxType = UNKNOWN; // TODO: we don't know what to do with it
	}

	// Handle if the received data exceeds the buffer size
	if (USB_RxBufPosition + *Len > USB_BUFLEN_BYTES - 1) {
		USB_RxBufPosition = 0;
		USB_RxType = BLANK;
		return;
	}
	// Append contents of buffer to RxBuf
	memcpy(&USB_RxBuf[USB_RxBufPosition], Buf, *Len);
	USB_RxBufPosition += *Len;


	USB_RxBuf[USB_RxBufPosition] = '\0'; // Null-terminate the received string for strcmp
	memcpy(USB_RxBuf, Buf, *Len);
	USB_RxBufPosition = *Len;
	RxBuf[USB_RxBufPosition] = '\0'; // Null-terminate the received string for strcmp
		
	USB_RxFlag = 1; // Set flag to indicate a complete command has been received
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

	// Reset for the next message
	USB_RxBufPosition = 0;
	USB_RxType = BLANK;
	USB_RxFlag = 0;
}


	