/**
 * @file    Motor.h
 * @author  Wenqi Zhang
 * @date    2026-12-17
 * @brief   小车左右直流电机驱动模块头文件
 */

/* Define to prevent recursive inclusion */
#ifndef __MOTOR_H
#define __MOTOR_H

/* Includes */
#include "stm32f10x.h"

/* Motor Export Functions */
void MotorL_Init(void);
void MotorR_Init(void);
void MotorL_SetVelocity(int16_t velocity);
void MotorR_SetVelocity(int16_t velocity);
void Motor_GoStraight(int16_t velocity);
void Motor_Turn(double turnDegree, uint16_t velocity_L, uint16_t velocity_R, uint32_t ref_time);

#endif
