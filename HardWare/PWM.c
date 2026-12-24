/**
 * @file    PWM.c
 * @author  Wenqi Zhang
 * @date    2026-12-17
 * @brief   PWM输出模块
 *          输出参数:
 *           - 输出端口: TIM2_CH1 -> PA0, TIM2_CH2 -> PA1
 *           - ARR: 1000
 *           - PSC: 72
 *           - 输出频率: f_pwm = 72MHz / (ARR * PSC) = 1kHz
 *           在宏定义中更改输出参数
 */


/* ---Includes START---------------------------------------------------- */
#include "stm32f10x.h"                  // Device header
#include "PWM.h"
 /* ---Includes END----------------------------------------------------- */


/* ---宏定义START-------------------------------------------------------- */
/* 定义PWM输出定时器TIMx, 默认使用TIMx_CH1 TIMx_CH2 */
#define PWM_TIMx            TIM2
#define PWM_TIMx_CLK        RCC_APB1Periph_TIM2 //默认时钟开启

/* 定义PWM输出端口 */
#define PWM_GPIOx           GPIOA
#define PWM_GPIOx_CLK       RCC_APB2Periph_GPIOA //默认时钟开启
#define PWM_GPIO_Pin1       GPIO_Pin_0 //TIM2_CH1 -> PA0
#define PWM_GPIO_Pin2       GPIO_Pin_1 //TIM2_CH2 -> PA1

/* 定义PWM参数 */
#define PWM_ARR             (uint16_t)(1000 - 1) //PWM自动重装寄存器ARR设置
#define PWM_PSC             (uint16_t)(72 - 1) //PWM预分频寄存器PSC设置
/* ---宏定义END---------------------------------------------------------- */


/* ---函数定义START------------------------------------------------------ */
/**
 * @brief  初始化PWM输出为1kHz, 50%占空比, 使能TIMx_CH1和TIMx_CH2输出
 * @param  None
 * @retval None
 */
void PWM_Init(void){
    
    /* 开启时钟 */
    //使能TIM2时钟
    RCC_APB1PeriphClockCmd(PWM_TIMx_CLK, ENABLE);
    TIM_InternalClockConfig(PWM_TIMx);
    //使能GPIOA时钟
    RCC_APB2PeriphClockCmd(PWM_GPIOx_CLK, ENABLE);

    /* 时基单元初始化 */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    //对结构体成员初始化
    TIM_TimeBaseStructInit(&TIM_TimeBaseInitStructure);
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式设置
    TIM_TimeBaseInitStructure.TIM_Period = PWM_ARR; //计数周期ARR设置
    TIM_TimeBaseInitStructure.TIM_Prescaler = PWM_PSC; //预分频器PSC设置
    TIM_TimeBaseInit(PWM_TIMx, &TIM_TimeBaseInitStructure);

    /* 输出比较单元初始化 */
    //CH1初始化
    TIM_OCInitTypeDef TIM_OCInitStructure1;
    TIM_OCStructInit(&TIM_OCInitStructure1); //对结构图成员初始化
    TIM_OCInitStructure1.TIM_OCMode = TIM_OCMode_PWM1; //输出比较模式选择
    TIM_OCInitStructure1.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性选择
    TIM_OCInitStructure1.TIM_OutputState = TIM_OutputState_Enable; //输出使能
    TIM_OCInitStructure1.TIM_Pulse = (PWM_ARR+1) / 2; //捕获比较寄存器CCR1设置
    TIM_OC1Init(PWM_TIMx, &TIM_OCInitStructure1);
    //CH2初始化
    TIM_OCInitTypeDef TIM_OCInitStructure2;
    TIM_OCStructInit(&TIM_OCInitStructure2); //对结构图成员初始化
    TIM_OCInitStructure2.TIM_OCMode = TIM_OCMode_PWM1; //输出比较模式选择
    TIM_OCInitStructure2.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性选择
    TIM_OCInitStructure2.TIM_OutputState = TIM_OutputState_Enable; //输出使能
    TIM_OCInitStructure2.TIM_Pulse = (PWM_ARR+1) / 2; //捕获比较寄存器CCR2设置
    TIM_OC2Init(PWM_TIMx, &TIM_OCInitStructure2);

    /* GPIO输出初始化 */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_StructInit(&GPIO_InitStructure); //结构体对象初始化
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 
    GPIO_InitStructure.GPIO_Pin = PWM_GPIO_Pin1 | PWM_GPIO_Pin2; //TIM2_CH1 -> PA0, TIM2_CH2 -> PA1
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PWM_GPIOx, &GPIO_InitStructure);

    /* 使能时基单元 */
    TIM_Cmd(PWM_TIMx, ENABLE);
}

/**
 * @brief  调节PWM的TIMx_CH1输出占空比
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
    uint16_t CCR1 = (uint16_t)(dutyCycle * (PWM_ARR + 1));
    TIM_SetCompare1(PWM_TIMx, CCR1);
}

/**
 * @brief  获取PWM的TIMx_CH1输出占空比
 * @param  None
 * @retval dutyCycle 返回PWM输出的占空比, 0 ~ 1
 */
double PWM1_GetDutyCycle(void){

    /* 获取此时的CCR1值 */
    uint16_t CCR1 = TIM_GetCapture1(PWM_TIMx);

    /* 计算并返回占空比 */
    double dutyCycle1 = (double)CCR1 / (PWM_ARR + 1);
    return dutyCycle1;
}

/**
 * @brief  调节PWM的TIMx_CH2输出占空比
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
    uint16_t CCR2 = (uint16_t)(dutyCycle * (PWM_ARR + 1));
    TIM_SetCompare2(PWM_TIMx, CCR2);
}

/**
 * @brief  获取PWM的TIMx_CH2输出占空比
 * @param  None
 * @retval dutyCycle 返回PWM输出的占空比, 0 ~ 1
 */
double PWM2_GetDutyCycle(void){

    /* 获取此时的CCR2值 */
    uint16_t CCR2 = TIM_GetCapture2(PWM_TIMx);
    
    /* 计算并返回占空比 */
    double dutyCycle2 = (double)CCR2 / (PWM_ARR + 1);
    return dutyCycle2;
}
/* ---函数定义END-------------------------------------------------------- */
