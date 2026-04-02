/**
********************************************************************************************************
* @file      ：adc _init.h
* @author    ：
* @version   ：
* @date      ：2023-xx-xx
* @brief     ：敌人检测、灰度检测传感器的信号
********************************************************************************************************
* @attention ：
*
********************************************************************************************************
*/
#ifndef ADC_INIT_H_
#define ADC_INIT_H_


#define IS_GRAY_FL      ((ADC_ConvertedValue[0] > _gray1_minVal) )
#define IS_GRAY_FR      ((ADC_ConvertedValue[1] > _gray2_minVal) )
#define IS_GRAY_BL      ((ADC_ConvertedValue[2] > _gray3_minVal) )
#define IS_GRAY_BR      ((ADC_ConvertedValue[3] > _gray4_minVal) )
#define IS_OFF_STAGE			((!IS_GRAY_FL && IS_GRAY_FR && IS_GRAY_FR && IS_GRAY_FR)||\
												  (IS_GRAY_FL && !IS_GRAY_FR && IS_GRAY_FR && IS_GRAY_FR)||\
												  (IS_GRAY_FL && IS_GRAY_FR && !IS_GRAY_FR && IS_GRAY_FR)||\
												  (IS_GRAY_FL && IS_GRAY_FR && IS_GRAY_FR && !IS_GRAY_FR)||\
												  (IS_GRAY_FL && IS_GRAY_FR && IS_GRAY_FR && IS_GRAY_FR)  )

#ifdef __cplusplus
 extern "C" {
#endif 
#include "./adc/adc.h"
/**
 * @sensor 信号处理及标志位
 */ 

/**
 * @sensor 传感器代号
 */ 

/**
 * @Private 灰度传感器测距阈值
 */ 
extern unsigned short int   _gray1_minVal ; //最小数值
extern unsigned short int   _gray2_minVal ; //最小数值
extern unsigned short int   _gray3_minVal ; //最小数值
extern unsigned short int   _gray4_minVal ; //最小数值
extern unsigned short int   _gray_maxVal ; //最大数值
/**
*********************************************************************************************************
*                             @DEFINE         
*********************************************************************************************************
*/
/**
 * @sensor 若需使用功能，打开对应注释即可
 */ 
#define USE_THE_DEFINE //传感器检测判定使用宏定义的方式

#if defined(USE_THE_DEFINE)

                       
#endif /*USE_THE_DEFINE*/
/**
*********************************************************************************************************
*                             @API         
*********************************************************************************************************
*/
/**
 * @sensor 初始化
 */ 
void sensor_init(void);
/**
 * @sensor 获取是否在范围内
 */ 
unsigned char sensor_isRange(unsigned char sensorID);
/**
 * @sensor 传感器获取转换值
 */ 
unsigned short int sensor_getConvertedVal(unsigned char sensorID);


/**
 * @sharp 设置最小数值
 */
void sensor_sharp_setMinVal(unsigned short int val_toSet);
/**
 * @sharp 设置最大数值
 */
void sensor_sharp_setMaxVal(unsigned short int val_toSet);
/**
 * @sharp 读取最小数值
 */
unsigned short int sensor_sharp_getMinVal(void);
/**
 * @sharp 读取最大数值
 */
unsigned short int sensor_sharp_getMaxVal(void);


/**
 * @gray 设置最小数值
 */
void sensor_gray_setMinVal(unsigned short int val_toSet);
/**
 * @gray 设置最大数值
 */
void sensor_gray_setMaxVal(unsigned short int val_toSet);
/**
 * @gray 读取最小数值
 */
unsigned short int sensor_gray_getMinVal(void);
/**
 * @gray 读取最大数值
 */
unsigned short int sensor_gray_getMaxVal(void);

#ifdef __cplusplus
}
#endif

#endif /*ADC_INIT_H_*/
