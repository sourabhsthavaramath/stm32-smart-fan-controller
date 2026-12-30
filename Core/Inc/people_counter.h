/*
 * people_counter.h
 *
 *  Created on: Mar 11, 2026
 *      Author: HP
 */

/** @file people_counter.h
 *  @brief Bidirectional occupancy counting using a dual-IR sensor FSM.
 */

#ifndef INC_PEOPLE_COUNTER_H_
#define INC_PEOPLE_COUNTER_H_

/**
 * @brief Poll the two active-low IR sensors and update the entry/exit state machine.
 */
void PeopleCounter_Update(void);
/**
 * @brief Return the current room occupancy.
 * @return Current occupancy (0 to 10).
 */
int GetPeopleCount(void);

#endif /* INC_PEOPLE_COUNTER_H_ */
