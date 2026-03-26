/**
********************************************************************************************************
* @file      ：task_init.h
* @author    ：GQ
* @version   ：
* @date      ：2023-xx-xx.
* @brief     ：
********************************************************************************************************
* @attention ：
*
********************************************************************************************************
*/	
#ifndef TASK_INIT_H_
#define TASK_INIT_H_

#ifdef __cplusplus
 extern "C" {
#endif
#include "./delay/delay.h"
#include "task_upstage.h" 
#include "task_search.h" 
#include "task_attack.h" 

/********************************************************************************
  功能：	
  参数：	无
  返回：	无
  备注：				
*********************************************************************************/

#define  OK   1
/**
 * @global 存放机器人的所有状态信息
 */ 
typedef struct ROBOT_STATUS_STRUCT{
		
volatile	unsigned char   isonStage;      /*是否在台上---是，1；否，0*/
volatile    signed char   isAttack;       /*是否攻击对象---是，1；否，0*/	
volatile  unsigned char   isfindTarget;   /*是否发现目标---是，1；否，0*/
volatile	unsigned char   isonEdgeL;      /*是否检测到左边缘---是，1；否，0*/	
volatile	unsigned char   isonEdgeR;      /*是否检测到右边缘---是，1；否，0*/
volatile	unsigned char   isLEFT;					/*是否左方障碍---是，1；否，0*/
volatile	unsigned char   isRIGHT;				/*是否右方障碍---是，1；否，0*/
volatile	unsigned char   isFORWARD;			/*是否前方障碍---是，1；否，0*/
volatile	unsigned char   isBACK;					/*是否后方障碍---是，1；否，0*/
volatile	unsigned char   isTOBOX;				/*是否碰撞箱体---是，1；否，0*/
volatile	unsigned char   isLean;					/*是否车身倾斜---是，1；否，0*/
volatile	unsigned char   Bluetooth;			/*是否蓝牙连接---是，1；否，0*/	
}robotStatusStructTypeDef;

extern robotStatusStructTypeDef robotStatus;

#ifdef __cplusplus
}
#endif

#endif /*TASK_INIT_H_*/
