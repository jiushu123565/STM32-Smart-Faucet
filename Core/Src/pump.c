/*
 * pump.c
 *
 *  Created on: Dec 31, 2026
 *      Author: huangjin
 */
#include "main.h"
#include "pump.h"
void pump_Init(){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}
void pump_Start(){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
}
void pump_Close(){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}
