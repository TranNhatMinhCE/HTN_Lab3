/*
 * fsm.h
 *
 *  Created on: Oct 14, 2025
 *      Author: LEGION
 */

#ifndef INC_FSM_H_
#define INC_FSM_H_

#include <stdint.h>
#include "button.h"
#include "software_timer.h"
#include "lcd.h"

/*-------------- Traffic light -----------------*/

typedef	uint16_t		COLOR;
#define	NUM_LIGHT	3

#define red			0
#define	yellow		1
#define	green		2
#define black		3

#define index_red	 0
#define index_yellow 1
#define index_green  2

// Traffic light state
#define INIT			0
#define GREEN_RED 		2
#define	YELLOW_RED		3
#define	RED_GREEN		4
#define	RED_YELLOW		5

// Cấu trúc lưu trạng thái đèn giao thông
typedef struct {
    uint8_t* time;  // Thời gian đếm ngược (giây)
    COLOR* colorset; // Màu hiện tại (RED, YELLOW, GREEN)
} TrafficLight;

/*--------------------- FMS Mode --------------------*/

#define NORMAL		10
#define MOD_RED		11
#define MOD_YELLOW	12
#define MOD_GREEN	13

extern TrafficLight light1;
extern TrafficLight light2;

//extern uint8_t count_road1;
//extern uint8_t light_road1[NUM_LIGHT];
//extern uint8_t count_road2;
//extern uint8_t light_road2[NUM_LIGHT];

void FMS_mode_run(void);

#endif /* INC_FSM_H_ */
