/**
 * @file App/Utils/Src/timer_callbacks.c
 * @authors Jude Merritt
 * @brief The purpose of this file is to handle timer interrupts for the buzzer and ascent state.
 */

#include "stm32f411xe.h"
#include "buzzer.h"
#include "ascent.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3) {
        buzzer_interrupt_handler();
    }

    else if (htim->Instance == TIM4) {
        ascent_interrupt_handler();
    }
}