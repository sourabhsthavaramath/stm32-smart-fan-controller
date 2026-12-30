/*
 * fan_control.h
 *
 *  Created on: Mar 11, 2026
 *      Author: HP
 */

/** @file fan_control.h
 *  @brief Occupancy-based fan speed selection and PWM control.
 */

#ifndef FAN_CONTROL_H
#define FAN_CONTROL_H

typedef enum
{
    FAN_OFF = 0,
    FAN_LOW,
    FAN_MEDIUM,
    FAN_HIGH
} FanSpeed;

/**
 * @brief Select the fan speed using occupancy thresholds.
 * @param people Current occupancy.
 * @return Fan speed for the specified occupancy.
 */
FanSpeed Fan_GetSpeedFromPeople(int people);
/**
 * @brief Apply the selected PWM compare value to TIM1 channel 1.
 * @param speed Selected fan speed.
 */
void Fan_SetSpeed(FanSpeed speed);

#endif
