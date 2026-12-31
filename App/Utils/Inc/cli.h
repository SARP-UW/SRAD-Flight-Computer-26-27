/**
 * @file App/Utils/Inc/cli.h
 * @authors Michael Zheng
 * @brief Command-line interface for communicating between the FC and host over USB
 */

#pragma once

#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "state_machine.h"

/**************************************************************************************************
 * @section Function declarations
 **************************************************************************************************/

/**
 * @brief Stores chunks of data received over USB in the receive buffer.
 *        Called by CDC_Receive_FS as an interrupt.
 *
 * @param Buf Pointer to the received data.
 * @param Len Pointer to the number of bytes received.
 */
void USB_RxCallback(uint8_t *Buf, uint32_t *Len);

/**
 * @brief Transmits the contents of the USB transmit buffer to the host.
 *        This is a blocking function that waits up to CLI_TX_TIMEOUT_MS.
 *
 * @return HAL_OK on success, HAL_BUSY if a previous transfer is still in progress,
 *         HAL_TIMEOUT if the transfer did not finish in time, or HAL_ERROR if it could not be started.
 */
HAL_StatusTypeDef cli_transmit(void);

/**
 * @brief Appends a formatted string to the USB transmit buffer and transmits it.
 *
 * @param fmt printf-style format string, followed by its arguments.
 */
void cli_printf(const char *fmt, ...);

/**
 * @brief Processes the last complete message received over USB, if any, and sends a response.
 *
 * @param curr_state Current state of the state machine.
 * @param context Pointer to the State_Context struct.
 * @return HAL_OK, or an error from cli_transmit.
 */
HAL_StatusTypeDef cli_update(State curr_state, State_Context *context);