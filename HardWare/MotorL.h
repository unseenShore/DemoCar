#ifndef __MOTOR_L_H
#define __MOTOR_L_H
#include "stm32f10x.h"
#include "PWM.h"

void MotorL_Init(void);
void MotorL_SetVelocity(int8_t velocity);

#endif
