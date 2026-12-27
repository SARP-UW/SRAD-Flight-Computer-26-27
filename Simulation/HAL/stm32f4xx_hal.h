#pragma once
#include <stdint.h>

#ifndef HAL_STATUS_TYPEDEF_DEFINED
#define HAL_STATUS_TYPEDEF_DEFINED

typedef enum {
    HAL_OK      = 0x00U,
    HAL_ERROR   = 0x01U,
    HAL_BUSY    = 0x02U,
    HAL_TIMEOUT = 0x03U
} HAL_StatusTypeDef;

#endif /* HAL_STATUS_TYPEDEF_DEFINED */

uint32_t HAL_GetTick(void);
void hal_sim_set_tick_ms(uint32_t tick_ms);
void hal_sim_reset(void);

static inline void HAL_Delay(uint32_t Delay) { (void)Delay; }