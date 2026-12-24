#include "stm32f4xx_hal.h"

static uint32_t sim_tick_ms = 0;

uint32_t HAL_GetTick(void) {
    return sim_tick_ms;
}

void hal_sim_set_tick_ms(uint32_t tick_ms) {
    sim_tick_ms = tick_ms;
}

void hal_sim_reset(void) {
    sim_tick_ms = 0;
}