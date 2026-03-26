/**
  ******************************************************************************
  * @file    hw.c
  * @author  
  * @version 
  * @date    
  * @brief  
  ******************************************************************************
  * @attention
  *
  *
  ******************************************************************************
  */ 
  
#include "./hw/hw.h" 


/**
  * @brief  配置红外用到的I/O口
  * @param  无
  * @retval 无
  */
void HW_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_AHB1PeriphClockCmd(L_HW1_GPIO_CLK|L_HW2_GPIO_CLK|L_HW3_GPIO_CLK,ENABLE);
	RCC_AHB1PeriphClockCmd(R_HW1_GPIO_CLK|R_HW2_GPIO_CLK|R_HW3_GPIO_CLK,ENABLE);
	RCC_AHB1PeriphClockCmd(F_HW1_GPIO_CLK|F_HW2_GPIO_CLK,ENABLE);
	RCC_AHB1PeriphClockCmd(B_HW1_GPIO_CLK|B_HW2_GPIO_CLK,ENABLE);
	RCC_AHB1PeriphClockCmd(F_ES1_GPIO_CLK|F_ES2_GPIO_CLK,ENABLE);
	RCC_AHB1PeriphClockCmd(F_UP1_GPIO_CLK|F_UP1_GPIO_CLK,ENABLE);

	GPIO_InitStructure.GPIO_Speed      = GPIO_Speed_100MHz; 
	GPIO_InitStructure.GPIO_Mode       = GPIO_Mode_IN; 
  GPIO_InitStructure.GPIO_PuPd       = GPIO_PuPd_UP;

	GPIO_InitStructure.GPIO_Pin        = L_HW1_PIN; 
	GPIO_Init(L_HW1_GPIO_PORT, &GPIO_InitStructure);	
	GPIO_InitStructure.GPIO_Pin  			 = L_HW2_PIN; 
	GPIO_Init(L_HW2_GPIO_PORT, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin   		 = L_HW3_PIN; 
	GPIO_Init(L_HW3_GPIO_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin  			 = R_HW1_PIN; 
	GPIO_Init(R_HW1_GPIO_PORT, &GPIO_InitStructure);	
	GPIO_InitStructure.GPIO_Pin  			 = R_HW2_PIN; 
	GPIO_Init(R_HW2_GPIO_PORT, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin  			 = R_HW3_PIN; 
	GPIO_Init(R_HW3_GPIO_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin  			 = F_HW1_PIN; 
	GPIO_Init(F_HW1_GPIO_PORT, &GPIO_InitStructure);	
	GPIO_InitStructure.GPIO_Pin  			 = F_HW2_PIN; 
	GPIO_Init(F_HW2_GPIO_PORT, &GPIO_InitStructure);
 
	GPIO_InitStructure.GPIO_Pin  			 = B_HW1_PIN; 
	GPIO_Init(B_HW1_GPIO_PORT, &GPIO_InitStructure);	
	GPIO_InitStructure.GPIO_Pin  			 = B_HW2_PIN; 
	GPIO_Init(B_HW2_GPIO_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin  			 = F_ES1_PIN; 
	GPIO_Init(F_ES1_GPIO_PORT, &GPIO_InitStructure);	
	GPIO_InitStructure.GPIO_Pin  			 = F_ES2_PIN; 
	GPIO_Init(F_ES2_GPIO_PORT, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin  			 = F_UP1_PIN; 
	GPIO_Init(F_UP1_GPIO_PORT, &GPIO_InitStructure);	
	GPIO_InitStructure.GPIO_Pin  			 = F_UP2_PIN; 
	GPIO_Init(F_UP2_GPIO_PORT, &GPIO_InitStructure);
}


void HW_init(void){

	HW_GPIO_Config();

}

/*********************************************END OF FILE**********************/
