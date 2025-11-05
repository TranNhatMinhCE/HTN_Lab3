/*
 * software_timer.c
 */

/* Includes */
#include "software_timer.h"
#include "tim.h"

#include "led_7seg.h"

/* Variables */
uint8_t timer2_flag[NUM_TIMER] = {0};
uint16_t timer2_counter[NUM_TIMER] = {0};

/**
 * @brief  	Init timer interrupt
 * @param  	None
 * @retval 	None
 */
void timer2_init(void) {
	HAL_TIM_Base_Start_IT(&htim2);
}

/**
 * @brief	Set duration of software timer interrupt
 * @param	duration Duration of software timer interrupt
 * @retval 	None
 */
void timer2_set(uint8_t index, uint16_t ms) {
	timer2_counter[index] = ms / TIMER_CYCLE_2;
	timer2_flag[index] = 0;
}

void timer2_run(){
	for(uint8_t i = 0; i < NUM_TIMER; i++) {
		if(timer2_counter[i] > 0) {
			timer2_counter[i]--;
			if(timer2_counter[i] == 0)
				timer2_flag[i] = 1;
		}
	}
}

/**
 * @brief  	Timer interrupt routine
 * @param  	htim TIM Base handle
 * @note	This callback function is called by system
 * @retval 	None
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim->Instance == TIM2) {
		timer2_run();
	}
}

