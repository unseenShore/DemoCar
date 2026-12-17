#ifndef __MOTOR_R_H
#define __MOTOR_R_H
#include "stm32f10x.h"
#include "PWM.h"

void MotorR_Init(void);
void MotorR_SetVelocity(int8_t velocity);

#endif
