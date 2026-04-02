#ifndef __PWM_H
#define	__PWM_H

#include "stm32f4xx.h"

/********************************************************************************
  功能：	电机输出宏定义
  参数：	无
  返回：	无
  备注：	TIM8 CH1 CH2 CH3 CH4 
        MOTOR_L_PWM1  ---  CH1  PC6
        MOTOR_L_PWM2  ---  CH2  PC7
        MOTOR_R_PWM1  ---  CH1  PC8
        MOTOR_L_PWM2  ---  CH2  PC9			
*********************************************************************************/
#define TIMER_CLK       		    				RCC_APB2Periph_TIM8
#define TIMER 													TIM8

//CH1
#define TIMER_OCPWM1_PIN             		GPIO_Pin_6              
#define TIMER_OCPWM1_GPIO_PORT       		GPIOC                      
#define TIMER_OCPWM1_GPIO_CLK        		RCC_AHB1Periph_GPIOC
#define TIMER_OCPWM1_PINSOURCE					GPIO_PinSource6
#define TIMER_OCPWM1_AF									GPIO_AF_TIM8
#define TIMER_OCPWM1                    PCout(6) 

//CH2
#define TIMER_OCPWM2_PIN             		GPIO_Pin_7              
#define TIMER_OCPWM2_GPIO_PORT       		GPIOC                      
#define TIMER_OCPWM2_GPIO_CLK        		RCC_AHB1Periph_GPIOC
#define TIMER_OCPWM2_PINSOURCE					GPIO_PinSource7
#define TIMER_OCPWM2_AF									GPIO_AF_TIM8

//CH3
#define TIMER_OCPWM3_PIN             		GPIO_Pin_8              
#define TIMER_OCPWM3_GPIO_PORT       		GPIOC                      
#define TIMER_OCPWM3_GPIO_CLK        		RCC_AHB1Periph_GPIOC
#define TIMER_OCPWM3_PINSOURCE					GPIO_PinSource8
#define TIMER_OCPWM3_AF									GPIO_AF_TIM8

//CH4
#define TIMER_OCPWM4_PIN             		GPIO_Pin_9              
#define TIMER_OCPWM4_GPIO_PORT       		GPIOC                      
#define TIMER_OCPWM4_GPIO_CLK        		RCC_AHB1Periph_GPIOC
#define TIMER_OCPWM4_PINSOURCE					GPIO_PinSource9
#define TIMER_OCPWM4_AF									GPIO_AF_TIM8



void PWM_Init(void);

#endif /* __PWM_H */

