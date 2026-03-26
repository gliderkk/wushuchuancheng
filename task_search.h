#ifndef __TASK_SEARCH_H
#define __TASK_SEARCH_H	 

#ifdef __cplusplus
 extern "C" {
#endif


#include "./sys/sys.h" 
#include "./delay/delay.h"
#include "task_init.h"

void SEARCH_STAGE(void );
void SEARCH_TEST(void);
void SEARCH_VOID(void );
void SEARCH_PUSH(void );
void SEARCH_REINFORCE(void );
#ifdef __cplusplus
}
#endif


#endif //__TASK_SEARCH_H

/*********************************************END OF FILE**********************/ 

