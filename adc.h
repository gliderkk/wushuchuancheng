/**
********************************************************************************************************
* @file      ：_adc1.h
* @author    ：
* @version   ：
* @date      ：2022-xx-xx
* @brief     ：ADC1 配置作为红外测距传感器输入检测
********************************************************************************************************
* @attention ：
*             - ADC 功能主要用于 SHARP 红外传感器测距
*             - 使用 独立模式—多通道采集—DMA 模式
*             - 使用ADC1  DMA频道使用DMA2
********************************************************************************************************
*/ 
#ifndef    ADC1_H_
#define    ADC1_H_

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32f4xx.h"

/**
 * @public 通道数量
 */ 
#define ADC1_CHANNEL_NUM  4

/**
 * @public 存储ADC转换后的数值
 */ 
extern __IO uint16_t ADC_ConvertedValue[ADC1_CHANNEL_NUM];

/**
*********************************************************************************************************
*                                  硬件接口宏定义    
*********************************************************************************************************
*/
#define _adc1              ADC1
#define _adc1_CLK          RCC_APB2Periph_ADC1
/**
 * @ADC DR寄存器宏定义，ADC转换后的数字值则存放在这里
 */ 
#define _adc1_DR_ADDR    ((u32)ADC1+0x4c)
/**
 * @ADC  DMA 通道宏定义，这里我们使用DMA传输
 */ 
#define _adc1_DMA_CLK       RCC_AHB1Periph_DMA2
#define _adc1_DMA_CHANNEL   DMA_Channel_0
#define _adc1_DMA_STREAM    DMA2_Stream0
#define _adc1_DMA_IQR       DMA2_Stream0_IRQn
#define _adc1_DMA_IQRHandle DMA2_Stream0_IRQHandler

/**
 * @ADC  各个引脚宏定义
 */
#define _adc1_GPIO_PORT0    GPIOC
#define _adc1_GPIO_PIN0     GPIO_Pin_0
#define _adc1_CHANNEL10      ADC_Channel_10

#define _adc1_GPIO_PORT1    GPIOC
#define _adc1_GPIO_PIN1     GPIO_Pin_1
#define _adc1_CHANNEL11      ADC_Channel_11

#define _adc1_GPIO_PORT2    GPIOC
#define _adc1_GPIO_PIN2     GPIO_Pin_2
#define _adc1_CHANNEL12      ADC_Channel_12

#define _adc1_GPIO_PORT3    GPIOC
#define _adc1_GPIO_PIN3     GPIO_Pin_3
#define _adc1_CHANNEL13      ADC_Channel_13


/**
*********************************************************************************************************
*                                         @API
*********************************************************************************************************
*/
/**
 * @adc ADC初始化
 */ 
void ADC_init(void);

#ifdef __cplusplus
}
#endif

#endif   /*ADC1_H_*/
