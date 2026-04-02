/**
********************************************************************************************************
* @file      ：bsp_usart3.h
* @author    ：
* @version   ：
* @date      ：2022-xx-xx
* @brief     ：USART3串口通讯模块
********************************************************************************************************
* @attention ：
*
********************************************************************************************************
*/
#ifndef USART4_H_
#define USART4_H_

#ifdef __cplusplus
 extern "C" {
#endif 

#include "stm32f4xx.h"

/**
*********************************************************************************************************
*                                      @Define
*********************************************************************************************************
*/
#define usart4_                            UART4
#define usart4_CLK                         RCC_APB1Periph_UART4

#define usart4_RX_GPIO_PORT                GPIOC
#define usart4_RX_GPIO_CLK                 RCC_AHB1Periph_GPIOC
#define usart4_RX_PIN                      GPIO_Pin_11
#define usart4_RX_SOURCE                   GPIO_PinSource11
#define usart4_RX_AF                       GPIO_AF_UART4

#define usart4_TX_GPIO_PORT                GPIOC
#define usart4_TX_GPIO_CLK                 RCC_AHB1Periph_GPIOC
#define usart4_TX_PIN                      GPIO_Pin_10
#define usart4_TX_SOURCE                   GPIO_PinSource10
#define usart4_TX_AF                       GPIO_AF_UART4

#define usart4_IRQHandler                  UART4_IRQHandler
#define usart4_IRQ                 				 UART4_IRQn

/**
*********************************************************************************************************
*                                            @API                     
*********************************************************************************************************
*/
/**
 * @usart 串口初始化
 */ 
void bsp_usart4_init(uint32_t BaudRate);
/**
 * @usart 串口发送字符串
 */
void bsp_usart4_sendString(uint8_t* str,uint8_t len);

#ifdef __cplusplus
}
#endif

#endif /*USART4_H_*/
