/*
 * LCD.h
 *
 *  Created on: Feb 18, 2026
 *      Author: HP
 */

/** @file LCD.h
 *  @brief 4-bit GPIO LCD driver.
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

/**
 * @brief Initialize the LCD in 4-bit mode.
 */
void KM_LCD_Init(void);
/**
 * @brief Write a command byte to the LCD.
 * @param command LCD command byte.
 */
void KM_LCD_Write_Cmd(unsigned char command);
/**
 * @brief Write a data byte to the LCD.
 * @param data LCD data byte.
 */
void KM_LCD_Write_Data(unsigned char data);
/**
 * @brief Send the upper four bits and pulse the LCD enable signal.
 * @param data Byte to transmit.
 */
void write_high_nibble(unsigned char data);
/**
 * @brief Send the lower four bits and pulse the LCD enable signal.
 * @param data Byte to transmit.
 */
void write_low_nibble(unsigned char data);

/**
 * @brief Write a null-terminated string to the LCD.
 * @param str String to display.
 */
void KM_LCD_Write_Str(char *str);

#endif /* INC_LCD_H_ */
