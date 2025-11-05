/*
 * software_timer.h
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

/* Includes */
#include "stdint.h"

/* Includes */
#define TIMER_CYCLE_2 	1
#define TIMER_CYCLE_4 	1
#define NUM_TIMER		10

/* Variables */
extern uint8_t timer2_flag[];

/* Functions */
extern void timer2_init(void);
extern void timer2_set(uint8_t index, uint16_t ms);

#endif /* INC_SOFTWARE_TIMER_H_ */
