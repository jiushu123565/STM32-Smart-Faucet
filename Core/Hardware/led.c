/*
 * led.c
 *
 *  Created on: Dec 26, 2026
 *      Author: huangjin
 */

#include "main.h"
 void led_Start(){

	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,GPIO_PIN_RESET);


}
void led_Close(){
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,GPIO_PIN_SET);

}
void led_Blink(void)
{
    // static：函数退出后保留变量的值
    static uint32_t last_tick = 0;

    // 获取当前系统时间
    uint32_t current_tick = HAL_GetTick();

    // 判断是否经过500ms
    if(current_tick - last_tick >= 500)
    {
        // 翻转LED
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_11);

        // 更新上一次执行时间
        last_tick = current_tick;
    }
}
