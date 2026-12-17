#include "stm32f10x.h"                  // Device header
#include <stdint.h>
#include "PWM.h"

/**
 * @brief  PWM输出初始化
 * @param  None
 * @retval None
 */
void PWM_Init(uint16_t ARR, uint16_t PSC){
    //开启时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); //使能TIM2时钟
    TIM_InternalClockConfig(TIM2); //TIM2选择内部时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); //使能GPIOA时钟

    //时基单元初始化
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseStructInit(&TIM_TimeBaseInitStructure); //对结构体成员初始化
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式设置
    TIM_TimeBaseInitStructure.TIM_Period = ARR - 1; //计数周期ARR设置
    TIM_TimeBaseInitStructure.TIM_Prescaler = PSC - 1; //预分频器PSC设置
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    //输出比较单元初始化
    /* 通道1初始化 */
    TIM_OCInitTypeDef TIM_OCInitStructure1;
    TIM_OCStructInit(&TIM_OCInitStructure1); //对结构图成员初始化
    TIM_OCInitStructure1.TIM_OCMode = TIM_OCMode_PWM1; //输出比较模式选择
    TIM_OCInitStructure1.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性选择
    TIM_OCInitStructure1.TIM_OutputState = TIM_OutputState_Enable; //输出使能
    TIM_OCInitStructure1.TIM_Pulse = 0; //捕获比较寄存器CCR1设置
    TIM_OC1Init(TIM2, &TIM_OCInitStructure1);

    /* 通道2初始化 */
    TIM_OCInitTypeDef TIM_OCInitStructure2;
    TIM_OCStructInit(&TIM_OCInitStructure2); //对结构图成员初始化
    TIM_OCInitStructure2.TIM_OCMode = TIM_OCMode_PWM1; //输出比较模式选择
    TIM_OCInitStructure2.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性选择
    TIM_OCInitStructure2.TIM_OutputState = TIM_OutputState_Enable; //输出使能
    TIM_OCInitStructure2.TIM_Pulse = 0; //捕获比较寄存器CCR2设置
    TIM_OC2Init(TIM2, &TIM_OCInitStructure2);

    //GPIO输出初始化
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_StructInit(&GPIO_InitStructure); //结构体对象初始化
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //使能时基单元
    TIM_Cmd(TIM2, ENABLE);
}

/**
 * @brief  调节PWM Ch1输出占空比
 * @param  dutyCycle 设置PWM输出的占空比, 0 ~ 1, 计数寄存器小于此值输出高电平、
 * @retval None
 */
void PWM1_SetDutyCycle(double dutyCycle){

    /* 限制占空比在0-1之间 */
    if(dutyCycle > 1) {
        dutyCycle = 1;
    }
    if(dutyCycle < 0) {
        dutyCycle = 0;
    }

    /* CCR = DutyCycel * ARR */
    uint16_t CCR1 = (uint16_t)(dutyCycle * 100);
    TIM_SetCompare1(TIM2, CCR1);

}

/**
 * @brief  调节PWM CH2输出占空比
 * @param  dutyCycle 设置PWM输出的占空比, 0 ~ 1, 计数寄存器小于此值输出高电平、
 * @retval None
 */
void PWM2_SetDutyCycle(double dutyCycle){

    /* 限制占空比在0-1之间 */
    if(dutyCycle > 1) {
        dutyCycle = 1;
    }
    if(dutyCycle < 0) {
        dutyCycle = 0;
    }

    /* CCR = DutyCycel * ARR */
    uint16_t CCR2 = (uint16_t)(dutyCycle * 100);
    TIM_SetCompare2(TIM2, CCR2);

}
