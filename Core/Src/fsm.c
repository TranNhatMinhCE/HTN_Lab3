/*
 * fsm.c
 *
 *  Created on: Oct 14, 2025
 *      Author: LEGION
 */


#include "fsm.h"

uint8_t state_traffic_light = INIT;
uint8_t state_mode = NORMAL;

uint8_t current_value = 0;
uint8_t time_of_color[NUM_LIGHT] = {5, 2, 3};

uint8_t count_road1;
COLOR light_road1[NUM_LIGHT] = {red, yellow, green};
TrafficLight light1 = {&count_road1, light_road1};

uint8_t count_road2;
COLOR light_road2[NUM_LIGHT] = {red, yellow, green};
TrafficLight light2 = {&count_road2, light_road2};

uint8_t turn_on;

void change_color_all(COLOR* traffic_light, COLOR color) {
	for(uint8_t i = 0; i < NUM_LIGHT; i++)
		traffic_light[i] = color;
}

void FMS_trafficlight_run() {

	switch (state_traffic_light) {
		case INIT:
			change_color_all(light_road1, BLACK);
			change_color_all(light_road2, BLACK);
			light_road1[index_green] = GREEN;
			light_road2[index_red] = RED;
			count_road1 = time_of_color[index_green] - 1;
			count_road2 = time_of_color[index_red] - 1;
			state_traffic_light = GREEN_RED;
			break;
		case GREEN_RED:
			if(count_road1 > 0) {
				count_road1--;
				count_road2--;
			}
			else {
				light_road1[index_green] = BLACK;
				light_road1[index_yellow] = YELLOW;
				count_road1 = time_of_color[index_yellow] - 1;
				count_road2--;
				state_traffic_light = YELLOW_RED;
			}
			break;
		case YELLOW_RED:
			if(count_road1 > 0) {
				count_road1--;
				count_road2--;
			}
			else {
				light_road1[index_yellow] = BLACK;
				light_road2[index_red] = BLACK;
				light_road1[index_red] = RED;
				light_road2[index_green] = GREEN;
				count_road1 = time_of_color[index_red] - 1;
				count_road2 = time_of_color[index_green] - 1;
				state_traffic_light = RED_GREEN;
			}
			break;
		case RED_GREEN:
			if(count_road2 > 0) {
				count_road1--;
				count_road2--;
			}
			else {
				light_road2[index_green] = BLACK;
				light_road2[index_yellow] = YELLOW;
				count_road2 = time_of_color[index_yellow] - 1;
				count_road1--;
				state_traffic_light = RED_YELLOW;
			}
			break;
		case RED_YELLOW:
			if(count_road2 > 0) {
				count_road1--;
				count_road2--;
			}
			else {
				light_road1[index_red] = BLACK;
				light_road2[index_yellow] = BLACK;
				light_road1[index_green] = GREEN;
				light_road2[index_red] = RED;
				count_road1 = time_of_color[index_green] - 1;
				count_road2 = time_of_color[index_red] - 1;
				state_traffic_light = GREEN_RED;
			}
			break;
		default:
			break;
	}
}

void FMS_mode_run() {

	switch(state_mode) {
		case NORMAL:

			isButtonPressed(1);
			isButtonPressed(2);

			if(timer2_flag[1]) {
				timer2_set(1, 1000);
				FMS_trafficlight_run();
			}

			if(isButtonPressed(0)) {
				timer2_set(1, 250);
				change_color_all(light_road1, RED);
				change_color_all(light_road2, RED);
				turn_on = 1;
				count_road1 = count_road2 = current_value = time_of_color[index_red];
				state_mode = MOD_RED;
			}
			break;
		case MOD_RED:

			if(timer2_flag[1]) {
				timer2_set(1, 250);
				if(turn_on) {
					change_color_all(light_road1, BLACK);
					change_color_all(light_road2, BLACK);
				}
				else {
					change_color_all(light_road1, RED);
					change_color_all(light_road2, RED);
				}
				turn_on = !turn_on;
			}

			if(isButtonPressed(1))
				count_road1 = count_road2 = current_value = ++current_value < 100 ? current_value : 1;

			if(isButtonPressed(2))
				time_of_color[index_red] = current_value;

			if(isButtonPressed(0)) {
				timer2_set(1, 250);
				change_color_all(light_road1, YELLOW);
				change_color_all(light_road2, YELLOW);
				turn_on = 1;
				count_road1 = count_road2 = current_value = time_of_color[index_yellow];
				state_mode = MOD_YELLOW;
			}
			break;

		case MOD_YELLOW:

			if(timer2_flag[1]) {
				timer2_set(1, 250);
				if(turn_on) {
					change_color_all(light_road1, BLACK);
					change_color_all(light_road2, BLACK);
				}
				else {
					change_color_all(light_road1, YELLOW);
					change_color_all(light_road2, YELLOW);
				}
				turn_on = !turn_on;
			}

			if(isButtonPressed(1))
				count_road1 = count_road2 = current_value = ++current_value < 100 ? current_value : 1;

			if(isButtonPressed(2))
				time_of_color[index_yellow] = current_value;

			if(isButtonPressed(0)) {
				timer2_set(1, 250);
				change_color_all(light_road1, GREEN);
				change_color_all(light_road2, GREEN);
				turn_on = 1;
				count_road1 = count_road2 = current_value = time_of_color[index_green];
				state_mode = MOD_GREEN;
			}
			break;

		case MOD_GREEN:

			if(timer2_flag[1]) {
				timer2_set(1, 250);
				if(turn_on) {
					change_color_all(light_road1, BLACK);
					change_color_all(light_road2, BLACK);
				}
				else {
					change_color_all(light_road1, GREEN);
					change_color_all(light_road2, GREEN);
				}
				turn_on = !turn_on;
			}

			if(isButtonPressed(1))
				count_road1 = count_road2 = current_value = ++current_value < 100 ? current_value : 1;

			if(isButtonPressed(2))
				time_of_color[index_green] = current_value;

			if(isButtonPressed(0)) {
				timer2_set(1, 1000);
				state_traffic_light = INIT;
				state_mode = NORMAL;
			}
			break;

		default:
			break;
	}
}
