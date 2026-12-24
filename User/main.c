/**
 * @file    main.c
 * @author  Wenqi Zhang
 * @date    2026-12-17
 * @brief   主函数
 */

 /* Includes */
#include "stm32f10x.h"                  // Device header
//#include "Delay.h"
#include "OLED.h"
#include "Motor.h"

/* 全局变量 */
int8_t velocity_L;
int8_t velocity_R;

int main(void){

	/* 外设初始化 */
	OLED_Init(); //OLED初始化
	MotorL_Init(); //左电机初始化
	MotorR_Init(); //右电机初始化

	/* 电机速度设置*/
	velocity_L = 100;
	velocity_R = 100;
	MotorL_SetVelocity(velocity_L); //设置左电机速度
	MotorR_SetVelocity(velocity_R); //设置右电机速度

	OLED_ShowString(1, 4, "PWM Motor"); //显示标题

	while(1){
		
	}
}
