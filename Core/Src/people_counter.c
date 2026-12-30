/** @file people_counter.c
 *  @brief Bidirectional occupancy counting using a dual-IR sensor FSM.
 */

#include "main.h"

#define MAX_PEOPLE 10
#define TIMEOUT 800

static int people = 0;

volatile uint8_t s1 = 1;
volatile uint8_t s2 = 1;

static uint8_t state = 0;
static uint32_t timer = 0;

/**
 * @brief Poll the two active-low IR sensors and update the entry/exit state machine.
 */
void PeopleCounter_Update(void)
{
    s1 = HAL_GPIO_ReadPin(GPIOA, IR_S1_Pin);
    s2 = HAL_GPIO_ReadPin(GPIOA, IR_S2_Pin);

    switch (state)
    {
        /* Idle: wait for the first sensor. */
        case 0:
            if (s1 == GPIO_PIN_RESET)
            {
                state = 1;              // possible entry
                timer = HAL_GetTick();
            }

            else if (s2 == GPIO_PIN_RESET)
            {
                state = 2;              // possible exit
                timer = HAL_GetTick();
            }

            break;

        /* Possible entry: wait for sensor 2. */
        case 1:
            if (s2 == GPIO_PIN_RESET)
            {
                if (people <= MAX_PEOPLE - 1)
                    people++;

                state = 3;
            }

            else if ((HAL_GetTick() - timer) > TIMEOUT)
            {
                state = 0;
            }

            break;

        /* Possible exit: wait for sensor 1. */
        case 2:
            if (s1 == GPIO_PIN_RESET)
            {
                if (people > 0)
                    people--;

                state = 3;
            }

            else if ((HAL_GetTick() - timer) > TIMEOUT)
            {
                state = 0;
            }

            break;

        /* Wait for both sensors to clear before rearming. */
        case 3:
            if (s1 == GPIO_PIN_SET && s2 == GPIO_PIN_SET)
            {
                HAL_Delay(150);
                state = 0;
            }

            break;
    }
}

/**
 * @brief Return the current room occupancy.
 * @return Current occupancy (0 to 10).
 */
int GetPeopleCount(void)
{
    return people;
}
