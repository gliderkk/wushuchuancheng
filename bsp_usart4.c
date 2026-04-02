/**
********************************************************************************************************
* @file      ：bsp_usart3.c
* @author    ：
* @version   ：
* @date      ：2022-xx-xx
* @brief     ：USART3串口通讯模块
********************************************************************************************************
* @attention ：
*
********************************************************************************************************
*/
#include "./k210/bsp_usart4.h"

/**
 * 
 */ 
int  usart4_dataNum ;
char usart4_dataBuf[1024] ;
char usart4_dataRecFlag  ;
/**
  **********************************************************************************************************
  * @brief     ：配置 USART 引脚
  *  
  * @param     ：无  
  *        
  *
  * @retval    ：无
  *
  * @attention ：无  
  **********************************************************************************************************
  */
static void bsp_usart4_gpioConfig(void)
{
		
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/*使能 GPIO 端口时钟*/	
  RCC_AHB1PeriphClockCmd(usart4_RX_GPIO_CLK | usart4_TX_GPIO_CLK , ENABLE);   
	
  /*GPIO推挽输出*/	 
  GPIO_InitStructure.GPIO_OType                           = GPIO_OType_PP;                           
	/*GPIO输出上拉*/
  GPIO_InitStructure.GPIO_PuPd                            = GPIO_PuPd_UP;                            
	/*GPIO引脚频率*/
  GPIO_InitStructure.GPIO_Speed                           = GPIO_Speed_50MHz;                        
	/*GPIO复用功能*/
  GPIO_InitStructure.GPIO_Mode                            = GPIO_Mode_AF;                            
	
	/*配置Tx引脚为复用功能*/ 
  GPIO_InitStructure.GPIO_Pin                             = usart4_TX_PIN;                               
  GPIO_Init(usart4_TX_GPIO_PORT, &GPIO_InitStructure);
	
  /*配置Rx引脚为复用功能*/
  GPIO_InitStructure.GPIO_Pin                             = usart4_RX_PIN;          
  GPIO_Init(usart4_RX_GPIO_PORT, &GPIO_InitStructure);   
    
	/*连接 PXx 到 USARTx_Rx*/
  GPIO_PinAFConfig(usart4_RX_GPIO_PORT,usart4_RX_SOURCE,usart4_RX_AF);
  
	/*连接 PXx 到 USARTx_Tx*/
  GPIO_PinAFConfig(usart4_TX_GPIO_PORT,usart4_TX_SOURCE,usart4_TX_AF);

}
/**
  **********************************************************************************************************
  * @brief     ：配置 USART 工作模式
  *  
  * @param     ：
  *              USARTx  ：USART 外设号
  *              BaudRate：波特率，例9600/115200/38400
  *        
  *
  * @retval    ：无
  *
  * @attention ：无  
  **********************************************************************************************************
  */
static void bsp_usart4_modeConfig(USART_TypeDef* USARTx,uint32_t BaudRate)
{

	USART_InitTypeDef USART_InitStructure;
	  
	/*波特率设置*/
  USART_InitStructure.USART_BaudRate                     = BaudRate; 	
  /*字长(数据位+校验位)：8*/
  USART_InitStructure.USART_WordLength                   = USART_WordLength_8b;  	
  /*停止位：1个停止位*/
  USART_InitStructure.USART_StopBits                     = USART_StopBits_1;      	
  /*校验位选择：不使用校验*/   
  USART_InitStructure.USART_Parity                       = USART_Parity_No;
  /*硬件流控制：不使用硬件流*/
  USART_InitStructure.USART_HardwareFlowControl          = USART_HardwareFlowControl_None;           
  /*USART模式控制：同时使能接收和发送*/
  USART_InitStructure.USART_Mode                         = USART_Mode_Rx | USART_Mode_Tx;            
  /*完成USART初始化配置*/
  USART_Init(USARTx, &USART_InitStructure);                                           
}

/**
  **********************************************************************************************************
  * @brief     ：配置 USART 中断
  *  
  * @param     ：  
  *              USARTx                              ：USART 外设号
  *              NVIC_PriorityGroup                  ：嵌套向量中断控制器组号
  *              NVIC_IRQChannel                     ：中断源
  *              NVIC_IRQChannelPreemptionPriority   ：抢断优先级
  *              NVIC_IRQChannelSubPriority          ：子优先级
  *
  * @retval    ：
  *
  * @attention ：  
  **********************************************************************************************************
  */
static void bsp_usart4_nvicConfig(USART_TypeDef* USARTx,
                               uint8_t  NVIC_IRQChannel,
                               uint8_t  NVIC_IRQChannelPreemptionPriority,
                               uint8_t  NVIC_IRQChannelSubPriority )
{
	NVIC_InitTypeDef NVIC_InitStructure;                                         
  /*配置 IRQChannel 为中断源*/
  NVIC_InitStructure.NVIC_IRQChannel                       = NVIC_IRQChannel;            
  /*抢断优先级*/
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority     = NVIC_IRQChannelPreemptionPriority; 
  /*子优先级*/
  NVIC_InitStructure.NVIC_IRQChannelSubPriority            = NVIC_IRQChannelSubPriority; 
  /*使能中断*/
  NVIC_InitStructure.NVIC_IRQChannelCmd                    = ENABLE;                                 
  /*初始化配置 NVIC */
  NVIC_Init(&NVIC_InitStructure);   
	/*使能串口总线空闲中断*/ 
	USART_ITConfig(USARTx, USART_IT_IDLE, ENABLE );                                     
	/*使能串口接收中断*/		
	USART_ITConfig(USARTx, USART_IT_RXNE, ENABLE);                                                                         
}



/**
  **********************************************************************************************************
  * @brief     ：USART的初始化函数
  *  
  * @param     ：  
  *              BaudRate：波特率，例9600/115200/38400
  *
  * @retval    ：无
  *
  * @attention ：无 
  **********************************************************************************************************
  */
void bsp_usart4_init(uint32_t BaudRate)
{
  /*使能 USART 外设时钟*/
  RCC_APB1PeriphClockCmd(usart4_CLK, ENABLE);
   
	/*配置 USART 引脚*/
  bsp_usart4_gpioConfig();
	
	/*配置 USART 工作模式*/
	bsp_usart4_modeConfig(usart4_,BaudRate);
	
	/*配置 USART 中断*/
	bsp_usart4_nvicConfig(usart4_,usart4_IRQ,0,2);
	
  /*使能串口*/
  USART_Cmd(usart4_, ENABLE);                                 	
}

/**
  **********************************************************************************************************
  * @brief     ：串口发送字符串
  *  
  * @param     ：  
  *              str：要传输的字符串
  *              len：要传输的字符串的长度
  *
  * @retval    ：无
  *
  * @attention ：无  
  **********************************************************************************************************
  */
void bsp_usart4_sendString(uint8_t* str,uint8_t len)
{
	 while (len--) {
		
    while (USART_GetFlagStatus(usart4_,USART_FLAG_TXE) == RESET){
			 /* 避免警告专用花括号 */	
		 };				
		 USART_SendData(usart4_,*str++);	
	}	
}


