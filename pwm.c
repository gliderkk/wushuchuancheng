/**
  ******************************************************************************
  * @file    pwm.c
  * @author  GQ
  * @version 
  * @date    
  * @brief   
  ******************************************************************************
  * @attention
  *
  ******************************************************************************
  */
  
#include "./motor/pwm.h"

/********************************************************************************
  功能：	TIM8_PWM输出电机初始化
  参数：	无
  返回：	无
  备注：	用于控制左右电机
					CH1  --  MOTOR_L_PWM1
					CH2  --  MOTOR_L_PWM2
					CH3  --  MOTOR_R_PWM1
					CH4  --  MOTOR_R_PWM2					
*********************************************************************************/	
	
/**
  * @brief  TIM8_GPIO初始化
  * @param  无
  * @retval 无
  */
static void TIMER_GPIO_Config(void) 
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_AHB1PeriphClockCmd (TIMER_OCPWM1_GPIO_CLK, ENABLE); 
	RCC_AHB1PeriphClockCmd (TIMER_OCPWM2_GPIO_CLK, ENABLE);
	RCC_AHB1PeriphClockCmd (TIMER_OCPWM3_GPIO_CLK, ENABLE);
	RCC_AHB1PeriphClockCmd (TIMER_OCPWM4_GPIO_CLK, ENABLE);
	
	GPIO_PinAFConfig(TIMER_OCPWM1_GPIO_PORT,TIMER_OCPWM1_PINSOURCE,TIMER_OCPWM1_AF); 
	GPIO_PinAFConfig(TIMER_OCPWM2_GPIO_PORT,TIMER_OCPWM2_PINSOURCE,TIMER_OCPWM2_AF); 
	GPIO_PinAFConfig(TIMER_OCPWM3_GPIO_PORT,TIMER_OCPWM3_PINSOURCE,TIMER_OCPWM3_AF); 
	GPIO_PinAFConfig(TIMER_OCPWM4_GPIO_PORT,TIMER_OCPWM4_PINSOURCE,TIMER_OCPWM4_AF); 
																   
	GPIO_InitStructure.GPIO_Pin 			= TIMER_OCPWM1_PIN|TIMER_OCPWM2_PIN|TIMER_OCPWM3_PIN|TIMER_OCPWM4_PIN;	
	GPIO_InitStructure.GPIO_Mode 			= GPIO_Mode_AF;    
	GPIO_InitStructure.GPIO_OType 		= GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd 			= GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed 		= GPIO_Speed_100MHz; 
	
	GPIO_Init(TIMER_OCPWM1_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(TIMER_OCPWM2_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(TIMER_OCPWM3_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(TIMER_OCPWM4_GPIO_PORT, &GPIO_InitStructure);

}

/**
  * @brief  TIM8_PWM初始化
  * @param  无
  * @retval 无
  */
static void TIMER_PWM_Config(void)
{
	TIM_TimeBaseInitTypeDef  	TIM_TimeBaseStructure;
  TIM_OCInitTypeDef  				TIM_OCInitStructure;
	
  RCC_APB2PeriphClockCmd(TIMER_CLK, ENABLE); 
	
  TIM_TimeBaseStructure.TIM_Period 						= 100-1;
  TIM_TimeBaseStructure.TIM_Prescaler 				= 168-1;	
  TIM_TimeBaseStructure.TIM_ClockDivision			= TIM_CKD_DIV1;
  TIM_TimeBaseStructure.TIM_CounterMode				= TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;	 
	TIM_TimeBaseInit(TIMER, &TIM_TimeBaseStructure);
	
  TIM_OCInitStructure.TIM_OCMode              = TIM_OCMode_PWM1;         
  TIM_OCInitStructure.TIM_OutputState         = TIM_OutputState_Enable;	 
	TIM_OCInitStructure.TIM_OutputNState        = TIM_OutputNState_Disable;
  TIM_OCInitStructure.TIM_Pulse               = 0;                       
  TIM_OCInitStructure.TIM_OCPolarity          = TIM_OCPolarity_High;    
  TIM_OCInitStructure.TIM_OCNPolarity         = TIM_OCNPolarity_High;    
  TIM_OCInitStructure.TIM_OCIdleState         = TIM_OCIdleState_Reset;   
  TIM_OCInitStructure.TIM_OCNIdleState        = TIM_OCNIdleState_Reset;  
  TIM_OC1Init(TIMER, &TIM_OCInitStructure);
  TIM_OC2Init(TIMER, &TIM_OCInitStructure);
  TIM_OC3Init(TIMER, &TIM_OCInitStructure);
  TIM_OC4Init(TIMER, &TIM_OCInitStructure);	
  
	TIM_OC1PreloadConfig(TIMER, TIM_OCPreload_Enable);
	TIM_OC2PreloadConfig(TIMER, TIM_OCPreload_Enable);
	TIM_OC3PreloadConfig(TIMER, TIM_OCPreload_Enable);
	TIM_OC4PreloadConfig(TIMER, TIM_OCPreload_Enable);

	TIM_ARRPreloadConfig(TIMER,ENABLE);
	TIM_Cmd(TIMER, ENABLE);	
  TIM_CtrlPWMOutputs(TIMER, ENABLE);
}

/**
  * @brief  PWM_INIT
  * @param  
  * @retval 
  */
void PWM_Init(void)
{  
	TIMER_GPIO_Config();
	
  TIMER_PWM_Config();
}

/*********************************************END OF FILE**********************/
