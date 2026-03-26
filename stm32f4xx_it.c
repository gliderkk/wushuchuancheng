/**
  ******************************************************************************
  * @file    FMC_SDRAM/stm32f4xx_it.c 
  * @author  MCD Application Team
  * @version V1.0.1
  * @date    11-November-2013
  * @brief   Main Interrupt Service Routines.
  *         This file provides template for all exceptions handler and
  *         peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2013 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <string.h>
#include "stm32f4xx_it.h"
#include "stm32f4xx.h"
#include "./led/led.h"
#include "./key/key.h"
#include "./hw/hw.h" 
#include "./oled/oled.h"
#include "./oled/bsp_i2c.h"
#include "./usart/usart.h"
#include "./mpu6050/mpu6050.h"
#include "./mpu6050/i2c.h"
#include "./delay/delay.h"
#include "./encoder/encoder_timer.h"
#include   "adc _init.h"
#include "./bluetooth/bluetooth.h"
#include "./bluetooth/bsp_usart3.h"
#include "./k210/bsp_usart4.h"
#include "./k210/k210.h"
#include "./timer/timer.h"
#include "./motor/motor.h"
#include "task_init.h"

extern uint16_t START_FLAG;
unsigned long int START_TIME;
extern robotStatusStructTypeDef robotStatus;
extern double Angle[3];

/** @addtogroup STM32F429I_DISCOVERY_Examples
  * @{
  */

/** @addtogroup FMC_SDRAM
  * @{
  */ 

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M4 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {}
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {}
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {}
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {}
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{}

/**
  * @brief  This function handles PendSV_Handler exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
static uint32_t systemTime = 0;	
	
void SysTick_Handler(void)
{
    systemTime++;
}

// 初始化SysTick定时器
void SystemTime_Init(void)
{
    // 设置SysTick每1ms触发一次中断
    if (SysTick_Config(SystemCoreClock / 1000)) {
        // 配置失败处理
        while (1);
    }
}

// 获取系统时间（毫秒）
uint32_t GetSystemTime(void)
{
    return systemTime;
}

/**
  * @brief  This function handles TIM3 IRQHandler.
  * @param  None
  * @retval None
  */
void TIM3_IRQHandler(void)
{ 		    		  			    
	if ( TIM_GetITStatus( TIM3 , TIM_IT_Update) != RESET ) 
	{	
		TIM_ClearITPendingBit(TIM3 , TIM_IT_Update);  		 
	}		    
}

/**
  * @brief  This function handles TIM4 IRQHandler.
  * @param  None
  * @retval None
  */
void TIM4_IRQHandler(void)
{ 		    		  			    
	if ( TIM_GetITStatus( TIM4 , TIM_IT_Update) != RESET ) 
	{	
		TIM_ClearITPendingBit(TIM4 , TIM_IT_Update);  		 
	}	 	    
}
/**
  * @brief  This function handles TIM7 IRQHandler.
  * @param  None
  * @retval None
  */
#define USE_THE_TIM_INT
#if defined(USE_THE_TIM_INT)
void TIM7_IRQHandler(void)//1ms
{
	START_TIME++;
  if( TIM_GetITStatus(_tim7_,TIM_IT_Update) != RESET)
	{	
		if( START_FLAG == 0 && L_HW2 == 0 && R_HW2 == 0 ) {START_FLAG = 1;}
		
		if( F_ES1 == 1){ robotStatus.isonEdgeL = 1 ;}
		 else{ robotStatus.isonEdgeL = 0 ;}		 
		if( F_ES2 == 1){ robotStatus.isonEdgeR = 1 ;}
		 else{ robotStatus.isonEdgeR = 0 ;}			 
		 
//		if( L_HW1 == 0 && L_HW2 == 0 && L_HW3 == 0){ robotStatus.isLEFT = 1;}
//		 else{ robotStatus.isLEFT = 0 ;}
//    if( L_HW1 == 0 && L_HW2 == 0){ robotStatus.isLEFT68 = 1;}
//		 else{ robotStatus.isLEFT68 = 0 ;}
//		if( L_HW2 == 0 && L_HW3 == 0){ robotStatus.isLEFT113 = 1;}
//		 else{ robotStatus.isLEFT113 = 0 ;}
//    if( L_HW1 == 0 ){ robotStatus.isLEFT45 = 1;}
//		 else{ robotStatus.isLEFT45 = 0 ;}
//		if( L_HW2 == 0 ){ robotStatus.isLEFT = 1 ;}
//		 else{ robotStatus.isLEFT = 0 ;}
//		if( L_HW3 == 0 ){ robotStatus.isLEFT135 = 1 ;}
//		 else{ robotStatus.isLEFT135 = 0 ;}		 
		
//		if( R_HW1 == 0 && R_HW2 == 0 && R_HW3 == 0){ robotStatus.isRIGHT = 1;}
//		 else{ robotStatus.isRIGHT = 0 ;}
//    if( R_HW1 == 0 && R_HW2 == 0){ robotStatus.isRIGHT68 = 1;}
//		 else{ robotStatus.isRIGHT68 = 0 ;}
//		if( R_HW2 == 0 && R_HW3 == 0){ robotStatus.isRIGHT113 = 1;}
//		 else{ robotStatus.isRIGHT113 = 0 ;}
//		if( R_HW1 == 0 ){ robotStatus.isRIGHT45 = 1 ;}
//		 else{ robotStatus.isRIGHT45 = 0 ;}
//		if( R_HW2 == 0 ){ robotStatus.isRIGHT = 1 ;}
//		 else{ robotStatus.isRIGHT = 0 ;}
//		if( R_HW3 == 0 ){ robotStatus.isRIGHT135 = 1 ;}
//		 else{ robotStatus.isRIGHT135 = 0 ;}
		 
		if( L_HW1 == 0 || L_HW2 == 0 || L_HW3 == 0){ robotStatus.isLEFT = 1;}
   	 else{ robotStatus.isLEFT = 0 ;}
		if( R_HW1 == 0 || R_HW2 == 0 || R_HW3 == 0){ robotStatus.isRIGHT = 1;}
		 else{ robotStatus.isRIGHT = 0 ;} 

		if( F_HW1 == 0 && F_HW2 == 0 ){ robotStatus.isFORWARD  = 1;} 
		 else{ robotStatus.isFORWARD = 0 ;}	
		if( F_UP1 == 0 || F_UP2 == 0 || F_HW1 == 0 || F_HW2 == 0){ robotStatus.isTOBOX  = 1;} 
		 else{ robotStatus.isTOBOX  = 0 ;} 
//		if( F_HW1 == 0 && F_HW2 == 0 ){ robotStatus.isFORWARD  = 1 ;robotStatus.isTOBOX  = 1 ;} 
//		 else{ robotStatus.isFORWARD = 0 ;robotStatus.isTOBOX  = 0 ;}
//		if( F_UP1 == 0 && F_UP2 == 0 ){ robotStatus.isTOBOX  = 1 ;}
//		 else{ robotStatus.isTOBOX = 0 ;}
		if( B_HW1 == 0||B_HW2 == 0 ){ robotStatus.isBACK  = 1 ;}
		 else{ robotStatus.isBACK = 0 ;}		 		
		if(robotStatus.isTOBOX == 1 || robotStatus.isLEFT == 1 || robotStatus.isRIGHT == 1|| robotStatus.isBACK == 1) { robotStatus.isfindTarget = 1;}
		 else { robotStatus.isfindTarget = 0;}
		if(IS_OFF_STAGE == 0){ robotStatus.isonStage = 1;}
//		 else if(IS_OFF_STAGE == 1 && (!F_ES1 && !F_ES2)){ robotStatus.isonStage = 1;}
		 else{ robotStatus.isonStage = 0 ;}
		if((F_UP1 == 0 && F_UP2 ==0 && F_HW1 == 0 && F_HW2 == 0)){robotStatus.isGoStage = 1;}
     else{robotStatus.isGoStage = 0;}

			TIM_ClearITPendingBit(_tim7_, TIM_IT_Update); 
  }
}
#endif


#define USE_THE_TIM_ENCODER
#if defined(USE_THE_TIM_ENCODER)
void TIM6_DAC_IRQHandler(void)//1s
{
//char st[50];
//		float tmp_Lspeed=0.0,tmp_Rspeed=0.0;
  if( TIM_GetITStatus(_tim6_,TIM_IT_Update) != RESET)
	{	
			LED1_TOGGLE ;
			START_TIME ++;
			MPU6050_ReturnAngle(Angle);
			if( Angle[2]>=25 ){ robotStatus.isLean    = 1 ;}
			else{ robotStatus.isLean = 0 ;}

//			sprintf(&st[0],"L_HW1: %d",L_HW1);
//		sprintf(&str[1],"L_HW2: %d",L_HW2);
//		sprintf(&str[2],"L_HW3: %d",L_HW3);
//		sprintf(&str[3],"R_HW1: %d",R_HW1);
//		sprintf(&str[4],"R_HW1: %d",R_HW2);
//		sprintf(&str[5],"R_HW1: %d",R_HW3);
//		sprintf(&str[6],"F_HW1: %d",F_HW1);
//		sprintf(&str[7],"F_HW1: %d",F_HW2);
//		sprintf(&str[8],"B_HW1: %d",B_HW1);
//		sprintf(&str[9],"B_HW2: %d",B_HW2);
//		sprintf(&str[10],"F_UP1: %d",F_UP1);
//		sprintf(&str[11],"F_UP2: %d",F_UP2);
//		sprintf(&str[12],"F_ES1: %d",F_ES1);
//		sprintf(&str[13],"F_ES2: %d",F_ES2);				 
//		oled_ShowStr (0,2,st,6,8);

			
	  TIM_ClearITPendingBit(_tim6_, TIM_IT_Update);
  }
}

#endif
#define USE_THE_BLE
#if defined(USE_THE_BLE)
/**
  * @brief  This function handles USART3 Handler.
  * @param  None
  * @retval None
  */
void USART3_IRQHandler(void)
{
	  unsigned char ucCh; 
//		robotStatus.isAttack = 1;
    if(USART_GetITStatus(usart3_, USART_IT_RXNE) != RESET)
    {
      ucCh = USART_ReceiveData(usart3_);
      if(usart3_dataNum < 1024)
        {
          if((ucCh != 0x0a) && (ucCh != 0x0d)) /*不接收换行回车*/
          {
						usart3_dataBuf[usart3_dataNum]= ucCh;             
            usart3_dataNum++;
          }
        }         
    }
		if(USART_GetITStatus( usart3_, USART_IT_IDLE ) == SET ) /*数据帧接收完毕*/
    {
        usart3_dataRecFlag = 1;
        USART_ReceiveData( usart3_ );    /*由软件序列清除中断标志位(先读USART_SR，然后读USART_DR)*/	
       	/*将缓冲区最后一个新增的元素置0防止bug*/
		    usart3_dataBuf[usart3_dataNum] = 0;	
			
//			if(usart3_dataBuf[0]=='1') {robotStatus.isAttack = 1;usart3_dataNum = 0;}	
//			if(usart3_dataBuf[0]=='0') {robotStatus.isAttack = 0;usart3_dataNum = 0;}	
			if( strstr((char *)(usart3_dataBuf),"1")) {robotStatus.isAttack = 1;}	//	
			if( strstr((char *)(usart3_dataBuf),"0")) {robotStatus.isAttack = 0;}	//
			if( strstr((char *)(usart3_dataBuf),"2")) {robotStatus.isAttack = 2;}	//
			if( strstr((char *)(usart3_dataBuf),"3")) {robotStatus.isAttack = 3;}	//
			if( strstr((char *)(usart3_dataBuf),"4")) {robotStatus.isAttack = 4;}	//
			if( strstr((char *)(usart3_dataBuf),"5")) {robotStatus.isAttack = 5;}	//
			if( strstr((char *)(usart3_dataBuf),"6")) {robotStatus.isAttack = 6;}	//
			if( strstr((char *)(usart3_dataBuf),"7")) {robotStatus.isAttack = 7;}	//
			if( strstr((char *)(usart3_dataBuf),"8")) {robotStatus.isAttack = 8;}	//
			if( strstr((char *)(usart3_dataBuf),"9")) {robotStatus.isAttack = 9;}	//
//			
			usart3_dataNum = 0;
//  		usart3_dataRecFlag = 0;/*接收数据标志清零*/
	}	
}
#endif /*USE_THE_BLE*/

/**
  * @brief  This function handles UART4 Handler.
  * @param  None
  * @retval None
  */
#define USE_THE_K230
#if defined(USE_THE_K230)

#define UART4_RX_BUFFER_SIZE 512  // 增大缓冲区大小

// 处理接收到的完整帧
void ProcessUart4Frame(uint8_t* buffer, uint8_t length)
{
    // 添加字符串结束符
    buffer[length] = '\0';
    
    // 精确匹配命令
    if(length >= 1)
    {
        switch(buffer[0])
        {   
					/*蓝方能量块为“1”、黄方能量块为“2”、中立能量块为“0”*/
					
					  case '!': // 敌方小车
                robotStatus.isAttack = 1;
                break;
						
            case '1': // 能量方块（我方）
                robotStatus.isAttack = 1;
                break;
                
            case '2': // 能量方块（敌方）
                robotStatus.isAttack = 1;
                break;
                
            case '0': // 中立方块
                robotStatus.isAttack = 1;
                break;
                
            default: // 未知命令
                robotStatus.isAttack = 1;
                break;
        }
    }
}

void UART4_IRQHandler(void)
{
    static uint8_t usart4_dataBuf[UART4_RX_BUFFER_SIZE];
    static uint8_t usart4_dataNum = 0;
    static uint8_t lastCharTime = 0;
    const uint8_t MAX_IDLE_TIME = 5;  // 帧超时时间(系统滴答)
    
    uint8_t ucCh;
    uint32_t currentTime = GetSystemTime();  // 假设存在获取系统时间的函数
    
    // 处理接收超时(帧结束判断的另一种方式)
    if(usart4_dataNum > 0 && (currentTime - lastCharTime) > MAX_IDLE_TIME)
    {
        ProcessUart4Frame(usart4_dataBuf, usart4_dataNum);
        usart4_dataNum = 0;
    }
    
    // 接收字符中断处理
    if(USART_GetITStatus(usart4_, USART_IT_RXNE) != RESET)
    {
        // 清除RXNE标志
        ucCh = USART_ReceiveData(usart4_);
        lastCharTime = currentTime;
        
        // 忽略换行和回车符
        if(ucCh != 0x0A && ucCh != 0x0D)
        {
            // 防止缓冲区溢出
            if(usart4_dataNum < UART4_RX_BUFFER_SIZE - 1)
            {
                usart4_dataBuf[usart4_dataNum++] = ucCh;
            }
            else
            {
                // 缓冲区已满，处理并清空缓冲区
                ProcessUart4Frame(usart4_dataBuf, usart4_dataNum);
                usart4_dataNum = 0;
            }
        }
    }
    
    // 帧接收完成中断处理
    if(USART_GetITStatus(usart4_, USART_IT_IDLE) == SET)
    {
        // 清除IDLE标志
        (void)USART_GetITStatus(usart4_, USART_IT_IDLE);
        (void)USART_ReceiveData(usart4_);
        
        // 处理接收到的帧
        if(usart4_dataNum > 0)
        {
            ProcessUart4Frame(usart4_dataBuf, usart4_dataNum);
            usart4_dataNum = 0;
        }
    }
}

#endif /*USE_THE_K230*/

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
