/**
********************************************************************************************************
* @file      ：adc _init.c
* @author    ：
* @version   ：
* @date      ：2022-xx-xx
* @brief     ：敌人检测、灰度检测传感器的信号
********************************************************************************************************
* @attention ：
*
********************************************************************************************************
*/
#include <math.h>
#include "./adc/adc _init.h"

/**
 * @Public  信号处理及标志位
 */ 
 
/**
 * @Private 灰度传感器测距阈值
 */ 

unsigned short int   _gray1_minVal = 3400; //最小数值  左后
unsigned short int   _gray2_minVal = 2800; //最小数值  左前
unsigned short int   _gray3_minVal = 3200; //最小数值  右后
unsigned short int   _gray4_minVal = 2500; //最小数值  右前
unsigned short int   _gray_maxVal = 10000; //最大数值
/**
 * @sensor Kalman滤波参数
 */ 
typedef struct 
{
    float LastP;//上次估算协方差 初始化值为0.02
	
    float Now_P;//当前估算协方差 初始化值为0
	
    float out;//卡尔曼滤波器输出 初始化值为0
	
    float Kg;//卡尔曼增益 初始化值为0
	
    float Q;//过程噪声协方差 初始化值为0.001
	
    float R;//观测噪声协方差 初始化值为0.543
	
}KFP ;//Kalman Filter parameter
/**
 * @Private 卡尔曼滤波参数
 */ 
KFP Kfp_Init = {0.02,0,0,0,0.001,0.543};

	/**
  **********************************************************************************************************
  * @brief     ：卡尔曼滤波函数
  *  
  * @param     ：  
  *             *kfp ：传入一个 KFP类型的初始化数组
  *             input：传入将要进行处理的数据
  *
  * @retval    ：滤波处理后的数据
  *
  * @attention ：无  
  **********************************************************************************************************
  */
unsigned short int KFP_Deal( KFP *kfp,  unsigned short int input)
{
     //预测协方差方程：k时刻系统估算协方差 = k-1时刻的系统协方差 + 过程噪声协方差
     kfp->Now_P = kfp->LastP + kfp->Q;
	 
     //卡尔曼增益方程：卡尔曼增益 = k时刻系统估算协方差 / （k时刻系统估算协方差 + 观测噪声协方差）
     kfp->Kg = kfp->Now_P  / (kfp->Now_P  + kfp->R);
	 
     //更新最优值方程：k时刻状态变量的最优值 = 状态变量的预测值 + 卡尔曼增益 * （测量值 - 状态变量的预测值）
     kfp->out = kfp->out + kfp->Kg * (input -kfp->out);//因为这一次的预测值就是上一次的输出值
	 
     //更新协方差方程: 本次的系统协方差付给 kfp->LastP 威下一次运算准备。
     kfp->LastP = (1-kfp->Kg) * kfp->Now_P;
	 
     return kfp->out ;
}

/**
*********************************************************************************************************
*@SENSOR 传感器                                     
*********************************************************************************************************
*/
/**
 * @sensor 传感器初始化
 */ 
void sensor_init(void)
{
  ADC_init();
}
/**
 * @sensor 获取原始ADC转换值
 */ 
unsigned short int sensor_getConvertedVal(unsigned char sensorID)
{
  unsigned short int tmp_val;
	
//	if(sensorID == 4){	  
//     tmp_val = KFP_Deal(&Kfp_Init,(unsigned short int)ADC_ConvertedValue[4]);	
//	}
//	else{
	   tmp_val = (unsigned short int)ADC_ConvertedValue[sensorID];
//	}
 return tmp_val;
}
/**
 * @sensor 获取是否在范围内 
 */ 


/**
*********************************************************************************************************
*@GRAY  灰度                               
*********************************************************************************************************
*/
/**
 * @gray 设置最小数值
 */
void sensor_gray_setMinVal(unsigned short int val_toSet)
{
//   _gray_minVal = val_toSet;
}
/**
 * @gray 设置最大数值
 */
void sensor_gray_setMaxVal(unsigned short int val_toSet)
{
   _gray_maxVal = val_toSet;
}
/**
 * @gray 读取最小数值
 */
unsigned short int sensor_gray_getMinVal(void)
{
  return _gray1_minVal;
}
/**
 * @gray 读取最大数值
 */
unsigned short int sensor_gray_getMaxVal(void)
{
  return _gray_maxVal;
}

