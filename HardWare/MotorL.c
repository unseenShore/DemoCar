#include "stm32f10x.h"                  // Device header
#include "PWM.h"

/**
 * @brief  左电机模块初始化
 * @param  None
 * @retval None
 */
void MotorL_Init(void){

    /* 初始化PWM输出 */
    PWM_Init(100, 36);

    /* 初始化电机方向控制引脚 */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOA, &GPIO_InitStructure);

}

/**
 * @brief  设置左电机转速
 * @param  velocity 速度参数, 正负表示方向, 可以是 -100 ~ 100 内任意整数
 * @retval None
 */
void MotorL_SetVelocity(int8_t velocity){

    if (velocity >= 0){ //正转, PA4高电平, PA5低电平
        GPIO_SetBits(GPIOA, GPIO_Pin_4);
        GPIO_ResetBits(GPIOA, GPIO_Pin_5);

        PWM1_SetDutyCycle(velocity / 100.0); //将速度参数转换为占空比
    }
    else if (velocity < 0){ //反转, PA4低电平, PA5高电平
        GPIO_SetBits(GPIOA, GPIO_Pin_5);
        GPIO_ResetBits(GPIOA, GPIO_Pin_4);

        PWM1_SetDutyCycle(velocity / 100.0); //将速度参数转换为占空比
    }
}
