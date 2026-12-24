/**
 * @file    PWM.h
 * @author  Wenqi Zhang
 * @date    2026-12-17
 * @brief   PWM输出模块头文件
 */

/* Define to prevent recursive inclusion */
#ifndef __PWM_H
#define __PWM_H

/* Includes */
#include "stm32f10x.h"

/* PWM Export Functions */
void PWM_Init(void);
void PWM1_SetDutyCycle(double dutyCycle);
double PWM1_GetDutyCycle(void);
void PWM2_SetDutyCycle(double dutyCycle);
double PWM2_GetDutyCycle(void);

#endif
