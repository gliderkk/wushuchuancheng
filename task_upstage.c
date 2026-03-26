/**
  ******************************************************************************
  * @file    task_upstage.c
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
  
#include "task_upstage.h" 
#include "./motor/motor.h"
#include "./hw/hw.h"


/**
  * @brief  上台
  * @param  无
  * @retval 无
  */
void GOTO_STAGE(void){
		GO_BACK (70,70);
		delay_ms(1000);
		GO_STOP();
		delay_ms(200);
		STAGE_LEFT_TURN90();
}

void UP_STAGE(void){

		unsigned short int time1, time2;
		SEARCHTO:
		if(robotStatus.isonStage){goto ATTACK;}
		time1=0;
		time2=0;
//		while( L_HW2 == 0 || R_HW2 == 0 ){ 
//		  GO_TURN_L(10);
//		}
		while( L_HW2 == 0 || R_HW2 == 0 )
    {
			if(time2 > 3000){ 	
			  if(F_UP1 == 0 || F_UP2 == 0){GO_BACK (20,20);delay_ms(500);}	
			  else {GO_FORWARD(20,20);delay_ms(500);}	
			  goto SEARCHTO;
			}
			else{
				GO_TURN_L(20);time2++;delay_ms(1);  //其他情况原地左转
			}				 
		}
		GO_STOP ();delay_ms (100);
		while( !(F_UP1 == 0 && F_UP2 == 0) )
			{	
				if(time1>=2000)
				{GO_BACK (20,20);delay_ms(50);GO_STOP ();delay_ms(50);STAGE_LEFT_TURN180();goto SEARCHTO;}
				else
				{	GO_FORWARD (20,20);time1++;delay_ms(1);}
			}	
		if(F_UP1 == 0 && F_UP2 == 0 ){
			GO_STOP ();delay_ms(50);
			GOTO_STAGE();

			}ATTACK:return ;
}

void UP_STAGE_TEST(void){
		UP_STAGE();
		STAGE_LEFT_TURN180();
		GO_FORWARD (30,30);
		delay_ms (1000);
		GO_BACK (30,30);
		delay_ms (1000);
		while(1){
		GO_STOP ();
		delay_ms (1000);
		}
	}


/*********************************************END OF FILE**********************/ 
