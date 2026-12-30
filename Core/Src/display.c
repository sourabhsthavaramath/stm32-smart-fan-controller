/*
 * display.c
 *
 *  Created on: Mar 16, 2026
 *      Author: HP
 */

/** @file display.c
 *  @brief LCD presentation and room-status LED control.
 */

#include "main.h"
#include <stdio.h>

extern int temp;
extern char lcd_buff[];

#define MAX_PEOPLE 10

/**
 * @brief Read the LM35 temperature and display it at LCD address 0x8A.
 */
void DisplayTemperature(void)
{
    temp = GetTemperature();
    KM_LCD_Write_Cmd(0x8A);
    sprintf(lcd_buff, "T:%d%cC", temp, 0xDF);
    KM_LCD_Write_Str(lcd_buff);
}

/**
 * @brief Display the current room occupancy on the first LCD line.
 * @param people Current occupancy.
 */
void DisplayPeople(int people)
{
    KM_LCD_Write_Cmd(0x80);
    sprintf(lcd_buff, "People:%2d", people);
    KM_LCD_Write_Str(lcd_buff);
}

/**
 * @brief Display FULL or AVLB and update the room-status LEDs.
 * @param people Current occupancy.
 */
void DisplayRoomStatus(int people)
{
    if (people >= MAX_PEOPLE)
    {
        KM_LCD_Write_Cmd(0xCC);
        KM_LCD_Write_Str("FULL");
        HAL_GPIO_WritePin(GPIOB, RED_LED_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GREEN_LED_Pin, GPIO_PIN_SET);
    }
    else
    {
        KM_LCD_Write_Cmd(0xCC);
        KM_LCD_Write_Str("AVLB");
        HAL_GPIO_WritePin(GPIOB, RED_LED_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, GREEN_LED_Pin, GPIO_PIN_RESET);
    }
}

/**
 * @brief Display the selected fan speed on the second LCD line.
 * @param speed Selected fan speed.
 */
void DisplayFanSpeed(FanSpeed speed)
{
    KM_LCD_Write_Cmd(0xC0);

    switch (speed)
    {
        case FAN_OFF:
            KM_LCD_Write_Str("FAN:OFF");
            break;

        case FAN_LOW:
            KM_LCD_Write_Str("FAN:LOW");
            break;

        case FAN_MEDIUM:
            KM_LCD_Write_Str("FAN:MED");
            break;

        case FAN_HIGH:
            KM_LCD_Write_Str("FAN:HIGH");
            break;
    }
}
