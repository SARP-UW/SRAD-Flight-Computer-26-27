/**
 * @file App/Devices/Src/extern_flash.c
 * @authors Michael Zheng
 * @brief External flash interface for managing logging packets
 */

#include <string.h>
#include <stddef.h>

#include "w25q128jv.h"
#include "extern_flash.h"

extern CRC_HandleTypeDef hcrc;

// * The CRC peripheral requires the input data length to be aligned to multiples of 32-bits
uint32_t calculate_packet_checksum(Packet *packet_data) {
    // Copy into an aligned uint32_t array for HAL.
    uint32_t words[offsetof(Packet, checksum) / 4];
    memcpy(words, packet_data, offsetof(Packet, checksum));

    return HAL_CRC_Calculate(
        &hcrc,
        words,
        sizeof(words) / sizeof(uint32_t)
    );
}

HAL_StatusTypeDef write_packet(uint32_t address, Packet *packet_data) {
    if (packet_data == NULL) {
        return HAL_ERROR;
    }
    // Datasheet page 34:
    // "If an entire 256 byte page is to be programmed, the last address byte (the 8 least significant address bits) should be set to 0"

    // Ensure page address is aligned to 256 bytes (page size)
    if (address % 256 != 0) {
        return HAL_ERROR;
    }

    packet_data->header = 0x00; // Set header to 0x00 to indicate that the packet is written

    // Calculate checksum
    uint32_t checksum = calculate_packet_checksum(packet_data);
    packet_data->checksum = checksum;

    uint8_t buffer[sizeof(Packet)];
    memcpy(buffer, packet_data, sizeof(Packet));

    HAL_StatusTypeDef status = write_data(
        address,
        buffer,
        sizeof(Packet)
    );
    return status;
}

HAL_StatusTypeDef read_packet(uint32_t address, Packet *packet_data) {
    if (packet_data == NULL) {
        return HAL_ERROR;
    }
    // Ensure page address is aligned to 256 bytes (page size)
    if (address % 256 != 0) {
        return HAL_ERROR;
    }

    extern_flash_wait_until_ready(10); // Wait for flash to be ready
    uint8_t buffer[sizeof(Packet)];
    HAL_StatusTypeDef status = read_data(
        address,
        buffer,
        sizeof(Packet)
    );
    if (status != HAL_OK) {
        return status;
    }

    memcpy(packet_data, buffer, sizeof(Packet));

    // Verify checksum
    uint32_t calculated_checksum = calculate_packet_checksum(packet_data);
    if (calculated_checksum != packet_data->checksum) {
        // More error handling needed
        return HAL_ERROR; // Checksum mismatch
    }

    return HAL_OK;
}

HAL_StatusTypeDef find_last_packet_address(uint32_t *last_packet_address) {
    if (last_packet_address == NULL) {
        return HAL_ERROR;
    }
    // Runs binary search to find the last written page address in the flash memory
    // ! This is a blocking search function
    uint32_t start = 0U;
    uint32_t end = EXTERN_FLASH_SIZE_BYTES;
    uint32_t mid;
    uint8_t buffer[1];

    while (start < end) {
        mid = start + (end - start) / 2;
        mid -= mid % 256; // Align to start of the current page

        HAL_StatusTypeDef status = read_data(mid, buffer, 1); // Read first byte
        if (status != HAL_OK) {
            return status;
        }

        if (buffer[0] == 0xFF) { // 0xFF indicates unwritten
            end = mid; // Search left half
        } else if (buffer[0] == 0x00) { // 0x00 indicates written
            start = mid + 256; // Search right half
        } else {
            return HAL_ERROR; // Unexpected value, possibly corrupted data?
        }
    }

    if (start == 0) {
        // No packets have been written yet
        *last_packet_address = 0x00000000; // Indicate no packets found
        return HAL_OK;
    }
    // After the loop, start points to the first unwritten page, so the last written page addr is (start - 256)
    *last_packet_address = start - 256;
    return HAL_OK;
}