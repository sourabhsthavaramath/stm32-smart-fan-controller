/*
 * display.h
 *
 *  Created on: Mar 16, 2026
 *      Author: HP
 */

/** @file display.h
 *  @brief LCD presentation and room-status LED control.
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "main.h"

/**
 * @brief Read the LM35 temperature and display it at LCD address 0x8A.
 */
void DisplayTemperature(void);

/**
 * @brief Display the current room occupancy on the first LCD line.
 * @param people Current occupancy.
 */
void DisplayPeople(int people);

/**
 * @brief Display FULL or AVLB and update the room-status LEDs.
 * @param people Current occupancy.
 */
void DisplayRoomStatus(int people);

/**
 * @brief Display the selected fan speed on the second LCD line.
 * @param speed Selected fan speed.
 */
void DisplayFanSpeed(FanSpeed speed);

#endif /* INC_DISPLAY_H_ */
