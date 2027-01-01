/*
 * Infrared.c
 *
 *  Created on: Dec 26, 2026
 *      Author: huangjin
 */

#include "main.h"
#include "led.h"

uint8_t Infrared_State(){
	GPIO_PinState inf_State;
	inf_State=HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9);
	if(inf_State==GPIO_PIN_RESET){
		return 1;
	}
	else{
		return 0;
	}
}
