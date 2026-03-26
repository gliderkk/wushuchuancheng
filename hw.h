#ifndef __HW_H
#define __HW_H	 
#include "./sys/sys.h" 

/********************************************************************************
  功能：	光电输入宏定义
  参数：	无
  返回：	无
  备注：  	L_HW  ---  左侧红外    ---  HW8  	HW7  	 HW9  	 ---  PD1 PD0 PD2
					R_HW  ---  右侧红外    ---  HW15  HW14   HW13     ---  PE10 PE9 PE8
					F_HW  ---  前侧红外    ---  HW17  HW12            ---  PE12 PD5
					B_HW  ---  后侧红外    ---  HW6   HW5             ---  PA5 PA4
					F_ES  ---  前侧防掉台  ---  HW10  HW16            ---  PD3 PE11
					F_UP  ---  前侧上台    ---  HW18  HW11            ---  PE13 PD4					
*********************************************************************************/

#define R_HW1_PIN                  GPIO_Pin_3                 
#define R_HW1_GPIO_PORT            GPIOD                      
#define R_HW1_GPIO_CLK             RCC_AHB1Periph_GPIOD 


#define R_HW2_PIN                  GPIO_Pin_5                 
#define R_HW2_GPIO_PORT            GPIOD                      
#define R_HW2_GPIO_CLK             RCC_AHB1Periph_GPIOD


#define R_HW3_PIN                  GPIO_Pin_4                 
#define R_HW3_GPIO_PORT            GPIOD                       
#define R_HW3_GPIO_CLK             RCC_AHB1Periph_GPIOD 


#define L_HW1_PIN                  GPIO_Pin_0                 
#define L_HW1_GPIO_PORT            GPIOA                     
#define L_HW1_GPIO_CLK             RCC_AHB1Periph_GPIOA


#define L_HW2_PIN                  GPIO_Pin_1                 
#define L_HW2_GPIO_PORT            GPIOA                      
#define L_HW2_GPIO_CLK             RCC_AHB1Periph_GPIOA


#define L_HW3_PIN                  GPIO_Pin_2                 
#define L_HW3_GPIO_PORT            GPIOA                       
#define L_HW3_GPIO_CLK             RCC_AHB1Periph_GPIOA

#define F_HW1_PIN                  GPIO_Pin_13                 
#define F_HW1_GPIO_PORT            GPIOE                      
#define F_HW1_GPIO_CLK             RCC_AHB1Periph_GPIOE


#define F_HW2_PIN                  GPIO_Pin_8                 
#define F_HW2_GPIO_PORT            GPIOE                      
#define F_HW2_GPIO_CLK             RCC_AHB1Periph_GPIOE


#define B_HW1_PIN                  GPIO_Pin_2                 
#define B_HW1_GPIO_PORT            GPIOD                       
#define B_HW1_GPIO_CLK             RCC_AHB1Periph_GPIOD


#define B_HW2_PIN                  GPIO_Pin_4                 
#define B_HW2_GPIO_PORT            GPIOA                      
#define B_HW2_GPIO_CLK             RCC_AHB1Periph_GPIOA


#define F_ES1_PIN                  GPIO_Pin_11                 
#define F_ES1_GPIO_PORT            GPIOE                      
#define F_ES1_GPIO_CLK             RCC_AHB1Periph_GPIOE


#define F_ES2_PIN                  GPIO_Pin_1                 
#define F_ES2_GPIO_PORT            GPIOD                      
#define F_ES2_GPIO_CLK             RCC_AHB1Periph_GPIOD


#define F_UP1_PIN                  GPIO_Pin_12                 
#define F_UP1_GPIO_PORT            GPIOE                      
#define F_UP1_GPIO_CLK             RCC_AHB1Periph_GPIOE


#define F_UP2_PIN                  GPIO_Pin_9                 
#define F_UP2_GPIO_PORT            GPIOE                      
#define F_UP2_GPIO_CLK             RCC_AHB1Periph_GPIOE


#define L_HW1 		GPIO_ReadInputDataBit(L_HW1_GPIO_PORT,L_HW1_PIN) 
#define L_HW2 		GPIO_ReadInputDataBit(L_HW2_GPIO_PORT,L_HW2_PIN)	
#define L_HW3 		GPIO_ReadInputDataBit(L_HW3_GPIO_PORT,L_HW3_PIN) 
//左边三个

#define R_HW1 		GPIO_ReadInputDataBit(R_HW1_GPIO_PORT,R_HW1_PIN) 
#define R_HW2 		GPIO_ReadInputDataBit(R_HW2_GPIO_PORT,R_HW2_PIN)	
#define R_HW3 		GPIO_ReadInputDataBit(R_HW3_GPIO_PORT,R_HW3_PIN) 
//右边三个

#define F_HW1 		GPIO_ReadInputDataBit(F_HW1_GPIO_PORT,F_HW1_PIN) 
#define F_HW2 		GPIO_ReadInputDataBit(F_HW2_GPIO_PORT,F_HW2_PIN)
//正前方第二排

#define B_HW1 		GPIO_ReadInputDataBit(B_HW1_GPIO_PORT,B_HW1_PIN) 
#define B_HW2 		GPIO_ReadInputDataBit(B_HW2_GPIO_PORT,B_HW2_PIN)	
//后面两个

#define F_ES1			GPIO_ReadInputDataBit(F_ES1_GPIO_PORT,F_ES1_PIN)
#define F_ES2			GPIO_ReadInputDataBit(F_ES2_GPIO_PORT,F_ES2_PIN)
//铲子上的两个

#define F_UP1			GPIO_ReadInputDataBit(F_UP1_GPIO_PORT,F_UP1_PIN)
#define F_UP2			GPIO_ReadInputDataBit(F_UP2_GPIO_PORT,F_UP2_PIN)
//正前方第一排

void HW_init(void);	


#endif //_HW_H

/*********************************************END OF FILE**********************/  

