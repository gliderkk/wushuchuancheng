#ifndef __TASK_UPSTAGE_H
#define __TASK_UPSTAGE_H	 

#ifdef __cplusplus
 extern "C" {
#endif


#include "./sys/sys.h" 
#include "./delay/delay.h"
#include "task_init.h"
/********************************************************************************
  功能：	
  参数：	无
  返回：	无
  备注：				
*********************************************************************************/


void GOTO_STAGE(void);	
void UP_STAGE_TEST(void);
void UP_STAGE(void);
#ifdef __cplusplus
}
#endif


#endif //__TASK_UPSTAGE_H

/*********************************************END OF FILE**********************/ 

