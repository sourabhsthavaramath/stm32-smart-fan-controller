/*
 * fan_control.c
 *
 *  Created on: Mar 11, 2026
 *      Author: HP
 */

/** @file fan_control.c
 *  @brief Occupancy-based fan speed selection and PWM control.
 */

#include "main.h"

extern TIM_HandleTypeDef htim1;

/**
 * @brief Select the fan speed using occupancy thresholds.
 * @param people Current occupancy.
 * @return Fan speed for the specified occupancy.
 */
FanSpeed Fan_GetSpeedFromPeople(int people)
{
    if (people == 0)
        return FAN_OFF;

    else if (people <= 2)
        return FAN_LOW;

    else if (people <= 5)
        return FAN_MEDIUM;

    else
        return FAN_HIGH;
}

/**
 * @brief Apply the selected PWM compare value to TIM1 channel 1.
 * @param speed Selected fan speed.
 */
void Fan_SetSpeed(FanSpeed speed)
{
    switch (speed)
    {
        case FAN_OFF:

            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);
            break;

        case FAN_LOW:
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 250);   // 25%
            break;

        case FAN_MEDIUM:
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 500);   // 50%
            break;

        case FAN_HIGH:
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 900);   // 90%
            break;
    }
}
