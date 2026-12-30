/*
 * temperature.c
 *
 *  Created on: Mar 11, 2026
 *      Author: HP
 */

/** @file temperature.c
 *  @brief LM35 temperature measurement using ADC1.
 */

#include "main.h"

extern ADC_HandleTypeDef hadc1;

/**
 * @brief Read ADC1 and convert the LM35 voltage to an integer temperature.
 * @return Temperature in degrees Celsius.
 */
int GetTemperature(void)
{
    uint16_t adc;
    int temp;

    HAL_ADC_PollForConversion(&hadc1, 10);

    adc = HAL_ADC_GetValue(&hadc1);

    temp = (adc * 3.3 * 100) / 4095;

    return temp;
}
