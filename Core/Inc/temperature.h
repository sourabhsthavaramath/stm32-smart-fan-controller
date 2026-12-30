/*
 * temperature.h
 *
 *  Created on: Mar 11, 2026
 *      Author: HP
 */

/** @file temperature.h
 *  @brief LM35 temperature measurement using ADC1.
 */

#ifndef INC_TEMPERATURE_H_
#define INC_TEMPERATURE_H_

/**
 * @brief Read ADC1 and convert the LM35 voltage to an integer temperature.
 * @return Temperature in degrees Celsius.
 */
int GetTemperature(void);

#endif /* INC_TEMPERATURE_H_ */
