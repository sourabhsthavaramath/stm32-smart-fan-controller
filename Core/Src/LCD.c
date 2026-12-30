/*
 * LCD.c
 *
 *  Created on: Feb 18, 2026
 *      Author: HP
 */

/** @file LCD.c
 *  @brief 4-bit GPIO LCD driver.
 */

#include "main.h"

/**
 * @brief Initialize the LCD in 4-bit mode.
 */
void KM_LCD_Init(void)
{
    HAL_Delay(20);
    KM_LCD_Write_Cmd(0x33);
    HAL_Delay(1);
    KM_LCD_Write_Cmd(0x32);
    KM_LCD_Write_Cmd(0x0c);
    KM_LCD_Write_Cmd(0x01);
}

/**
 * @brief Write a command byte to the LCD.
 * @param command LCD command byte.
 */
void KM_LCD_Write_Cmd(unsigned char command)
{
    HAL_GPIO_WritePin(GPIOB, LCD_RS_Pin, GPIO_PIN_RESET);
    write_high_nibble(command);
    write_low_nibble(command);
}

/**
 * @brief Write a data byte to the LCD.
 * @param data LCD data byte.
 */
void KM_LCD_Write_Data(unsigned char data)
{
    HAL_GPIO_WritePin(GPIOB, LCD_RS_Pin, GPIO_PIN_SET);
    write_high_nibble(data);
    write_low_nibble(data);
}

/**
 * @brief Send the upper four bits and pulse the LCD enable signal.
 * @param data Byte to transmit.
 */
void write_high_nibble(unsigned char data)
{
    data >>= 4;
    data &= 0x0f;
    HAL_GPIO_WritePin(GPIOB, LCD_D4_Pin | LCD_D5_Pin | LCD_D6_Pin | LCD_D7_Pin | LCD_EN_Pin,
                      GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, LCD_D7_Pin, (data & 0x8));
    HAL_GPIO_WritePin(GPIOB, LCD_D6_Pin, (data & 0x4));
    HAL_GPIO_WritePin(GPIOB, LCD_D5_Pin, (data & 0x2));
    HAL_GPIO_WritePin(GPIOB, LCD_D4_Pin, (data & 0x1));

    HAL_GPIO_WritePin(GPIOB, LCD_EN_Pin, GPIO_PIN_SET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOB, LCD_EN_Pin, GPIO_PIN_RESET);
}

/**
 * @brief Send the lower four bits and pulse the LCD enable signal.
 * @param data Byte to transmit.
 */
void write_low_nibble(unsigned char data)
{
    data &= 0x0f;
    HAL_GPIO_WritePin(GPIOB, LCD_D4_Pin | LCD_D5_Pin | LCD_D6_Pin | LCD_D7_Pin | LCD_EN_Pin,
                      GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, LCD_D7_Pin, (data & 0x8));
    HAL_GPIO_WritePin(GPIOB, LCD_D6_Pin, (data & 0x4));
    HAL_GPIO_WritePin(GPIOB, LCD_D5_Pin, (data & 0x2));
    HAL_GPIO_WritePin(GPIOB, LCD_D4_Pin, (data & 0x1));
    HAL_GPIO_WritePin(GPIOB, LCD_EN_Pin, GPIO_PIN_SET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOB, LCD_EN_Pin, GPIO_PIN_RESET);
}

/**
 * @brief Write a null-terminated string to the LCD.
 * @param str String to display.
 */
void KM_LCD_Write_Str(char *str)
{
    register int i;
    for (i = 0; *(str + i); i++)
        KM_LCD_Write_Data(*(str + i));
}
