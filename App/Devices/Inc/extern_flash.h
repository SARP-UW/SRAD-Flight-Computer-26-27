/**
 * @file App/Devices/Inc/extern_flash.h
 * @authors Michael Zheng
 * @brief External flash interface for managing logging packets
 */

#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx_hal.h"
#include "bmi088.h"
#include "ms5611.h"
#include "states.h"

typedef struct {
    uint8_t header;            // Indicator to show that this is a packet: 0x00 if written, 0xFF if unwritten
    uint32_t packet_number;    // Packet number, increments with each new packet
    uint32_t timestamp;        // Timestamp of the data packet
    State state;               // Current state of the system
    bmi088_data_t bmi088_data; // Data from the bmi088 sensor (6-axis IMU)
    ms5611_data_t ms5611_data; // Data from the ms5611 sensor (barometer)
    bool pyro_fire;            // Was a pyro fired during this packet? True if yes, false if no
    bool backup_pyro_fire;     // Was a backup pyro fired during this packet? True if yes, false if no
    HAL_StatusTypeDef status;  // Status of the data packet

    uint8_t padding[3];        // Ensures size of the struct (excluding checksum and padding) is a multiple of 4 bytes
    uint32_t checksum;         // Checksum of the data packet for integrity verification
} __attribute__((packed)) Packet; // Attribute removes compiler padding so the struct size is constant

// Ensure CRC input length is a multiple of 4 bytes
_Static_assert(
    offsetof(Packet, checksum) % 4 == 0,
    "The size of the Packet struct (not including the checksum) must be a multiple of 4 bytes for CRC calculation"
);
// Ensure packet fits within a flash page
_Static_assert(
    sizeof(Packet) <= 256,
    "Packet exceeds flash page size (256 bytes)"
);

/**************************************************************************************************
 * @section Function declarations
 **************************************************************************************************/

/**
 * @brief Computes the CRC32 of a packet's data (excluding the checksum field) using the STM32 CRC peripheral.
 *
 * @param packet Pointer to the Packet struct.
 * @return The CRC32 value.
 */
uint32_t calculate_packet_checksum(Packet *packet);

/**
 * @brief Updates a packet's checksum and writes it to the specified flash page.
 *        The target page must be erased beforehand.
 *
 * @param address Start address of the target page, which must be the first byte of the page.
 * @param packet_data Pointer to the Packet struct.
 * @return HAL_OK if programming was started, HAL_BUSY if the flash is busy,
 *         HAL_ERROR if an argument is invalid or write enable failed, or a HAL SPI error code.
 */
HAL_StatusTypeDef write_packet(uint32_t address, Packet *packet_data);

/**
 * @brief Reads the packet stored at the specified flash page and verifies its checksum.
 *
 * @param address Start address of the page, which must be the first byte of the page.
 * @param packet_data Pointer to the Packet struct to be overwritten with flash data.
 * @return HAL_OK if the packet was read and its checksum matches, HAL_BUSY if the flash is busy
 *         (e.g. a write is still in progress), HAL_ERROR if an argument is invalid or the checksum
 *         does not match (including unwritten pages), or a HAL SPI error code.
 */
HAL_StatusTypeDef read_packet(uint32_t address, Packet *packet_data);

/**
 * @brief Binary searches the flash for the last written packet page.
 *        This is a blocking function.
 *
 * @param last_packet_address Set to the start address of the last written page. If the flash is full, returns the start address of the last page (0x00FFFF00). If no packets have been written, returns 0x00000000.
 * @return HAL_OK on success, HAL_BUSY if the flash is busy,
 *         HAL_ERROR if an argument is invalid or a page header is invalid,
 *         or a HAL SPI error code.
 */
HAL_StatusTypeDef find_last_packet_address(uint32_t *last_packet_address);