/**
 * @file    Motor.c
 * @author  Wenqi Zhang
 * @date    2026-12-17
 * @brief   小车左右直流电机驱动模块
 */

 /* Includes */
#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "Delay.h"
#include <stdint.h>

/* 宏定义 */
#define MOTORL_PCON_PIN GPIO_Pin_4 //左电机正控制引脚 PA4
#define MOTORL_NCON_PIN GPIO_Pin_5 //左电机负控制引脚 PA5
#define MOTORR_PCON_PIN GPIO_Pin_6 //右电机正控制引脚 PA6
#define MOTORR_NCON_PIN GPIO_Pin_7 //右电机负控制引脚 PA7
#define MOTOR_TURN_SPEED (uint16_t)(50) //小车转向时电机转速, -100 ~ 100
#define MOTOR_TURN_TIME_REF (uint16_t)(1000) //小车转向90度角的时间, 单位: ms

/**
 * @brief  左电机模块初始化, 初始转速: 0, 控制引脚: PA4, PA5
 * @param  None
 * @retval None
 */
void MotorL_Init(void){

    /* 初始化PWM输出 */
    PWM_Init();
    PWM1_SetDutyCycle(0); //初始化占空比为0, 电机不转动

    /* 初始化电机方向控制引脚PA4和PA5 */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_StructInit(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = MOTORL_PCON_PIN | MOTORL_NCON_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/**
 * @brief  右电机模块初始化, 初始转速: 0, 控制引脚: PA6, PA7
 * @param  None
 * @retval None
 */
void MotorR_Init(void){

    /* 初始化PWM输出 */
    PWM_Init();
    PWM2_SetDutyCycle(0); //初始化占空比为0, 电机不转动

    /* 初始化电机方向控制引脚PA6和PA7 */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_StructInit(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = MOTORR_PCON_PIN | MOTORR_NCON_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/**
 * @brief  设置左电机转速
 * @param  velocity 速度参数, 正负表示方向, 可以是 -100 ~ 100 内任意整数
 * @retval None
 */
void MotorL_SetVelocity(int16_t velocity){

    //正转, PA4高电平, PA5低电平
    if (velocity >= 0){
        GPIO_SetBits(GPIOA, MOTORL_PCON_PIN);
        GPIO_ResetBits(GPIOA, MOTORL_NCON_PIN);

        PWM1_SetDutyCycle(velocity / 100.0); //将速度参数转换为占空比
    }
    //反转, PA4低电平, PA5高电平
    else if (velocity < 0){
        GPIO_SetBits(GPIOA, MOTORL_NCON_PIN);
        GPIO_ResetBits(GPIOA, MOTORL_PCON_PIN);

        PWM1_SetDutyCycle(velocity / 100.0); //将速度参数转换为占空比
    }
}

/**
 * @brief  设置右电机转速
 * @param  velocity 速度参数, 正负表示方向, 可以是 -100 ~ 100 内任意整数
 * @retval None
 */
void MotorR_SetVelocity(int16_t velocity){

    //正转, PA6高电平, PA7低电平
    if (velocity >= 0){
        GPIO_SetBits(GPIOA, MOTORR_PCON_PIN);
        GPIO_ResetBits(GPIOA, MOTORR_NCON_PIN);

        PWM2_SetDutyCycle(velocity / 100.0); //将速度参数转换为占空比
    }
    //反转, PA6低电平, PA7高电平
    else if (velocity < 0){
        GPIO_SetBits(GPIOA, MOTORR_NCON_PIN);
        GPIO_ResetBits(GPIOA, MOTORR_PCON_PIN);

        PWM2_SetDutyCycle(velocity / 100.0); //将速度参数转换为占空比
    }
}

/**
 * @brief  小车直行函数
 * @param  velocity 速度参数, 正负表示方向, 可以是 -100 ~ 100 内任意整数
 * @retval None
 */
void Motor_GoStraight(int16_t velocity){

    /* 左右电机正(反)转 */
    MotorL_SetVelocity(velocity);
    MotorR_SetVelocity(velocity);
}

/**
 * @brief  小车转向函数
 * @param  turnDegree 转向角度, -180 ~ 180, 整数
 * @retval None
 */
void Motor_Turn(int16_t turnDegree){

    /* 参数校验 */
    if(turnDegree > 180){
        turnDegree = 180;
    }
    if (turnDegree < -180){
        turnDegree = -180;
    }

    /* 判断左右旋转 */
    /* 左转, 左电机反转, 右电机正转 */
    if (turnDegree > 0){
        
        /* 电机转动开始转向 */
        MotorL_SetVelocity(-MOTOR_TURN_SPEED); //左电机反转
        MotorR_SetVelocity(MOTOR_TURN_SPEED); //右电机正转

        /* 电机转动时间 */
        uint32_t turnTime = (uint32_t)(MOTOR_TURN_TIME_REF * (turnDegree / 90.0)); //计算转向时间
        Delay_ms(turnTime); //延时

        /* 转向完成, 电机停止 */
        MotorL_SetVelocity(0); //左电机停止
        MotorR_SetVelocity(0); //右电机停止
    }
    /* 右转, 左电机正转, 右电机反转 */
    else if (turnDegree < 0){
        
        /* 电机转动开始转向 */
        MotorL_SetVelocity(MOTOR_TURN_SPEED); //左电机正转
        MotorR_SetVelocity(-MOTOR_TURN_SPEED);  //右电机反转

        /* 电机转动时间 */
        uint32_t turnTime = (uint32_t)(MOTOR_TURN_TIME_REF * ((-turnDegree) / 90.0)); //计算转向时间
        Delay_ms(turnTime); //延时

        /* 转向完成, 电机停止 */
        MotorL_SetVelocity(0); //左电机停止
        MotorR_SetVelocity(0); //右电机停止
    }
}
