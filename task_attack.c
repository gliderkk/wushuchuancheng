/**
  ******************************************************************************
  * @file    task_attack.c
  * @author  GQ
  * @version 
  * @date    
  * @brief  
  ******************************************************************************
  * @attention
  *
  *
  ******************************************************************************
  */ 
  
#include "task_attack.h" 
#include "./motor/motor.h"
#include "./usart/usart.h"
#include "./k210/k210.h"
#include "./hw/hw.h" 


/**
 * @attack 向左转且超时退出
 */ 
void attack_findTarget_L(unsigned char speed,unsigned short int waittime)
{
	unsigned short int time=0;	
	GO_TURN_L (speed);
	while( robotStatus.isFORWARD  == 0 )
	{
		if(time>=waittime){time = 0;return;}
		else{time++;delay_ms(1);}
	}
	return;
}
/**
 * @attack 向右转且超时退出
 */
void attack_findTarget_R(unsigned char speed,unsigned short int waittime)
{
	unsigned short int time=0;
	GO_TURN_R (speed);
				
	while( robotStatus.isFORWARD  == 0)
	{
		if(time>=waittime){time = 0;return;}
		else{time++;delay_ms(1);}
	}
	return ;
}

///**
// * @attack 寻找并正对目标
// */
//unsigned char attack_turn_toForward(void)
//{
//	
//   if( F_HW1 == 1 && F_HW2 == 1) 
//	 {  
//		/**
//		 * 左边检测到处理
//		 */ 
//		 if( robotStatus.isLEFT45 == 1 ){GO_STOP ();delay_ms(100); STAGE_LEFT_TURN45();}
//		 else if( robotStatus.isLEFT68 == 1 ){GO_STOP ();delay_ms(100); STAGE_LEFT_TURN90();} //STAGE_LEFT_TURN68();
//		 else if( robotStatus.isLEFT == 1 ){GO_STOP ();delay_ms(100); STAGE_LEFT_TURN90();}
//		 else if( robotStatus.isLEFT113 == 1 ){GO_STOP ();delay_ms(100); STAGE_LEFT_TURN113();}
//		 else if( robotStatus.isLEFT135 == 1 ){GO_STOP ();delay_ms(100); STAGE_LEFT_TURN135();}
//		/**
//		 * 右边检测到处理
//		 */ 
//		 else if( robotStatus.isRIGHT45 == 1 ){GO_STOP ();delay_ms(100);STAGE_RIGHT_TURN45();	}
//		 else if( robotStatus.isRIGHT68 == 1 ){GO_STOP ();delay_ms(100);STAGE_RIGHT_TURN90();	} //STAGE_RIGHT_TURN68();
//     else if( robotStatus.isRIGHT == 1 ){GO_STOP ();delay_ms(100);STAGE_RIGHT_TURN90();	}
//		 else if( robotStatus.isRIGHT113 == 1 ){GO_STOP ();delay_ms(100);STAGE_RIGHT_TURN113();	}
//		 else if( robotStatus.isRIGHT135 == 1 ){GO_STOP ();delay_ms(100);STAGE_RIGHT_TURN135();	}
//		/**
//		 * 后边检测到处理
//		 */ 
//		 else if( robotStatus.isBACK == 1 ){GO_STOP ();delay_ms(200);STAGE_LEFT_TURN180() ; 	}
//		 else {return 0;}
//		}
//		
//		else{
//			SEARCH_PUSH ();
//			return 1;
//		}return 0;	
//}


/**
 * @attack 寻找并正对目标
 */
unsigned char attack_turn_toForward(void)
{
	
   if( F_HW1 == 1 && F_HW2 == 1) 
	 {  
		/**
		 * 左边检测到处理
		 */ 
		 if( robotStatus.isLEFT == 1 ){GO_STOP ();delay_ms(80);attack_findTarget_L(30,180);}	 
		/**
		 * 右边检测到处理
		 */ 
		 else if( robotStatus.isRIGHT == 1 ){GO_STOP ();delay_ms(80);attack_findTarget_R(30,180);	}
		/**
		 * 后边检测到处理
		 */ 
		 else if( robotStatus.isBACK == 1 ){GO_STOP ();delay_ms(80);STAGE_LEFT_TURN180() ; 	}
		 else {return 0;}
		}	 
		else{
			SEARCH_PUSH();
			return 1;
		}return 0;
}

void task_attack(void)
{	
	///正对处理使用变量
	unsigned long int time=0;
	unsigned char isTurnToForward=0;
	/*---寻找并正对目标----------------------*/
	//检测到目标停止，稳定后继续运行
	//寻找正对目标
  isTurnToForward = attack_turn_toForward();
	//检查是否成功正对目标
	if(isTurnToForward == 0){return ;}		
	while(isTurnToForward == 1) {
	robotStatus.isAttack = 1;
  	if(robotStatus.isAttack == 0 )
			{SEARCH_VOID();}//robotStatus.isAttack = 1;}
		else if(robotStatus.isAttack == 1){
			while(!robotStatus.isTOBOX){
				SEARCH_PUSH();
				if(time>=2000){time = 0;return;}
				else{
					if(robotStatus.isfindTarget == 1){return ;}				
					time++;delay_ms(1);
				}
			}
			while(robotStatus.isTOBOX){
				if(time>=2000)
					{SEARCH_REINFORCE();}
				else
					{
						SEARCH_PUSH();
					  if(robotStatus.isfindTarget == 1){time++;delay_ms(1);}			
			    }
		  }
    }
	  return;
  }
}

/*********************************************END OF FILE**********************/ 
