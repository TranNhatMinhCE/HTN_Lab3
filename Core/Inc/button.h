/*
 * button.h
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

/* Includes */
#include <stdint.h>


#define MAX_BUTTON 		3
#define TIME_OUT 		50
#define NORMAL_STATE 	0
#define PRESSED_STATE 	1

/* Variables */
extern uint16_t button_count[16];

/* Functions */
extern void button_init();
extern void button_scan();

void getKeyInput();
int isButtonPressed(int number);

#endif /* INC_BUTTON_H_ */
