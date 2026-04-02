/**
********************************************************************************************************
* @file      ：adc.c
* @author    ：
* @version   ：
* @date      ：2023-xx-xx
* @brief     ：ADC1 配置作为红外测距传感器输入检测
********************************************************************************************************
* @attention ：
*             - ADC 功能主要用于 SHARP 红外传感器测距
*             - 使用 独立模式—多通道采集—DMA 模式
*             - 使用 ADC1--DMA2 频道
********************************************************************************************************
*/	

#include "./adc/adc.h"

/**
 * @public 存储ADC转换后的数值
 */ 
__IO uint16_t ADC_ConvertedValue[ADC1_CHANNEL_NUM];
/**
  **********************************************************************************************************
  * @brief     ：ADC1 引脚配置
  *  
  * @param     ：无  
  *        
  *
  * @retval    ：无 
  *
  * @attention ：无   
  **********************************************************************************************************
  */
static void ADC_gpioConfig(void)	
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);  // 使能 GPIOA/B/C 时钟	

	/**
   * @channel 1 2 3 4
   */
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AIN;                    //模拟输入 
  GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL ;                //不上拉不下拉	
  GPIO_InitStructure.GPIO_Pin   = _adc1_GPIO_PIN0 | _adc1_GPIO_PIN1 | _adc1_GPIO_PIN2 | _adc1_GPIO_PIN3 ; 
	GPIO_Init(GPIOC, &GPIO_InitStructure);	 
}
/**
  **********************************************************************************************************
  * @brief     ：ADC1 工作模式配置
  *  
  * @param     ：无  
  *        
  *
  * @retval    ：无
  *
  * @attention ：无  
  **********************************************************************************************************
  */
static void ADC_modeConfig(void)
{	
	DMA_InitTypeDef       DMA_InitStructure;
	ADC_InitTypeDef       ADC_InitStructure;
  ADC_CommonInitTypeDef ADC_CommonInitStructure;
	/**
   * DMA Init 结构体参数 初始化
	 * ADC1使用DMA2，数据流0，通道0，这个是手册固定死的
   */ 
  RCC_AHB1PeriphClockCmd(_adc1_DMA_CLK, ENABLE);                                  // 开启DMA时钟	
  DMA_DeInit(_adc1_DMA_STREAM);                                                   // 复位初始化DMA数据流 
  while (DMA_GetCmdStatus(_adc1_DMA_STREAM) != DISABLE)  {
		/* 确保DMA数据流复位完成 */
  }
	DMA_InitStructure.DMA_PeripheralBaseAddr           = _adc1_DR_ADDR;	            // 外设基址为：ADC 数据寄存器地址  
	DMA_InitStructure.DMA_Memory0BaseAddr              = (u32)ADC_ConvertedValue;   // 存储器地址，实际上就是一个内部SRAM的变量	 
	DMA_InitStructure.DMA_DIR                          = DMA_DIR_PeripheralToMemory;// 数据传输方向为外设到存储器		
	DMA_InitStructure.DMA_BufferSize                   = ADC1_CHANNEL_NUM;	        // 缓冲区大小为，指一次传输的数据量	
	DMA_InitStructure.DMA_PeripheralInc                = DMA_PeripheralInc_Disable; // 外设寄存器只有一个，地址不用递增 
	DMA_InitStructure.DMA_MemoryInc                    = DMA_MemoryInc_Enable;      // 存储器地址递增  
	DMA_InitStructure.DMA_PeripheralDataSize           = DMA_PeripheralDataSize_HalfWord; // 外设数据大小为半字，即两个字节   
	DMA_InitStructure.DMA_MemoryDataSize               = DMA_MemoryDataSize_HalfWord;	    // 存储器数据大小也为半字，跟外设数据大小相同	
	DMA_InitStructure.DMA_Mode                         = DMA_Mode_Circular;         // 循环传输模式  
	DMA_InitStructure.DMA_Priority                     = DMA_Priority_High;         // DMA 传输通道优先级为高，当使用一个DMA通道时，优先级设置不影响  
  DMA_InitStructure.DMA_FIFOMode                     = DMA_FIFOMode_Disable;      // 禁止DMA FIFO	，使用直连模式  
  DMA_InitStructure.DMA_FIFOThreshold                = DMA_FIFOThreshold_HalfFull;// FIFO 大小，FIFO模式禁止时，这个不用配置	
  DMA_InitStructure.DMA_MemoryBurst                  = DMA_MemoryBurst_Single;
  DMA_InitStructure.DMA_PeripheralBurst              = DMA_PeripheralBurst_Single;  
  DMA_InitStructure.DMA_Channel                      = _adc1_DMA_CHANNEL ;        // 选择 DMA 通道，通道存在于流中  
	DMA_Init(_adc1_DMA_STREAM, &DMA_InitStructure);                                 // 初始化DMA流，流相当于一个大的管道，管道里面有很多通道	
	DMA_ClearFlag(_adc1_DMA_STREAM,DMA_FLAG_TCIF0);                                 // 清除 DMA 数据流传输完成标志位
  DMA_Cmd(_adc1_DMA_STREAM, ENABLE);                                              // 使能DMA流 
  while(DMA_GetCmdStatus(_adc1_DMA_STREAM) != ENABLE) {
		/* 等待DMA数据流有效*/
  }
	/**
	 * ADC Common 结构体 参数 初始化
	 */ 		
	RCC_APB2PeriphClockCmd(_adc1_CLK , ENABLE);                                         // 开启ADC时钟	
  ADC_CommonInitStructure.ADC_Mode                   = ADC_Mode_Independent;          // 独立ADC模式 
  ADC_CommonInitStructure.ADC_Prescaler              = ADC_Prescaler_Div6;            // 时钟为fpclk x分频	  
  ADC_CommonInitStructure.ADC_DMAAccessMode          = ADC_DMAAccessMode_Disabled;    // 禁止DMA直接访问模式	  
  ADC_CommonInitStructure.ADC_TwoSamplingDelay       = ADC_TwoSamplingDelay_20Cycles; // 采样时间间隔		
  ADC_CommonInit(&ADC_CommonInitStructure);
	/**
	 * ADC Init 结构体 参数 初始化
	 */  	
	ADC_StructInit(&ADC_InitStructure); 
  ADC_InitStructure.ADC_Resolution                   = ADC_Resolution_12b;            // ADC 分辨率  
  ADC_InitStructure.ADC_ScanConvMode                 = ENABLE;                        // 扫描模式，多通道采集需要	 
  ADC_InitStructure.ADC_ContinuousConvMode           = ENABLE;                        // 连续转换	  
  ADC_InitStructure.ADC_ExternalTrigConvEdge         = ADC_ExternalTrigConvEdge_None; //禁止外部边沿触发  
  ADC_InitStructure.ADC_ExternalTrigConv             = ADC_ExternalTrigConv_T1_CC1;   //外部触发通道，本例子使用软件触发，此值随便赋值即可 
  ADC_InitStructure.ADC_DataAlign                    = ADC_DataAlign_Right;           //数据右对齐	 
  ADC_InitStructure.ADC_NbrOfConversion              = ADC1_CHANNEL_NUM;              //转换通道  
  ADC_Init(_adc1, &ADC_InitStructure);
	/**
	 * 配置 ADC 通道转换顺序和采样时间周期
	 */ 
	ADC_RegularChannelConfig(_adc1, _adc1_CHANNEL10, 1,  ADC_SampleTime_144Cycles);
	ADC_RegularChannelConfig(_adc1, _adc1_CHANNEL11, 2,  ADC_SampleTime_144Cycles); 												 
	ADC_RegularChannelConfig(_adc1, _adc1_CHANNEL12, 3,  ADC_SampleTime_144Cycles); 
	ADC_RegularChannelConfig(_adc1, _adc1_CHANNEL13, 4,  ADC_SampleTime_144Cycles);
	 
  ADC_DMARequestAfterLastTransferCmd(_adc1, ENABLE);// 使能DMA请求 after last transfer (Single-ADC mode) 
  ADC_DMACmd(_adc1, ENABLE);         // 使能ADC DMA	
  ADC_Cmd(_adc1, ENABLE);            // 使能ADC
  ADC_SoftwareStartConv(_adc1);      //开始adc转换，软件触发
}

/**
  **********************************************************************************************************
  * @brief     ：ADC1 初始化
  *  
  * @param     ：无  
  *        
  *
  * @retval    ：无
  *
  * @attention ：无  
  **********************************************************************************************************
  */
void ADC_init(void)
{
	
	ADC_gpioConfig();
  ADC_modeConfig();
}


