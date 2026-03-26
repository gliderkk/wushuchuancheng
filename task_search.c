/**
  ******************************************************************************
  * @file    task_search.c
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
  
#include "task_search.h" 
#include "motor.h"

void SEARCH_STAGE(void ){

	if( !robotStatus.isonEdgeL && !robotStatus.isonEdgeR ){
			 GO_FORWARD (30,30);  //20
		}
	else 
	if( robotStatus.isonEdgeL && robotStatus.isonEdgeR ){
				 GO_STOP ();
				 delay_ms(40);
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms(40);		
			   STAGE_RIGHT_TURN180();
		}
	else	
	if( robotStatus.isonEdgeL==1 && robotStatus.isonEdgeR==0){
				 GO_STOP ();
				 delay_ms(40);
				 Set_L_motor_speed(40,MOTOR_REV);
		     Set_R_motor_speed(40,MOTOR_FWD);
		     delay_ms(90);		
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms(40);
				 Set_R_motor_speed(40,MOTOR_REV);
		     Set_L_motor_speed(40,MOTOR_FWD);
		     delay_ms(450);				
		}
	else
	if( robotStatus.isonEdgeL==0 && robotStatus.isonEdgeR==1){
				 GO_STOP ();
				 delay_ms(40);
				 Set_R_motor_speed(40,MOTOR_REV);
		     Set_L_motor_speed(40,MOTOR_FWD);
		     delay_ms(90);		
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms(40);
				 Set_L_motor_speed(40,MOTOR_REV);
		     Set_R_motor_speed(40,MOTOR_FWD);
		     delay_ms(450);		
		}
}


void SEARCH_PUSH(void){

	if( !robotStatus.isonEdgeL && !robotStatus.isonEdgeR ){
			 GO_FORWARD (45,45);
		}
	else
	if( robotStatus.isonEdgeL && robotStatus.isonEdgeR ){
				 GO_STOP ();
				 delay_ms (40);
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);		
			   STAGE_RIGHT_TURN180();
		}
	else	
	if( robotStatus.isonEdgeL==1 && robotStatus.isonEdgeR==0 ){
				 GO_STOP ();
				 delay_ms (40);
				 Set_L_motor_speed(40,MOTOR_REV);
		     Set_R_motor_speed(40,MOTOR_FWD);
		     delay_ms(90);		
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);
				 Set_R_motor_speed(45,MOTOR_REV);
		     Set_L_motor_speed(45,MOTOR_FWD );
		     delay_ms(400);				
		}
	else
	if( robotStatus.isonEdgeL==0 && robotStatus.isonEdgeR==1 ){
				 GO_STOP ();
				 delay_ms (40);
				 Set_R_motor_speed(40,MOTOR_REV);
		     Set_L_motor_speed(40,MOTOR_FWD);
		     delay_ms(90);		
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms(40);
				 Set_L_motor_speed(45,MOTOR_REV);
		     Set_R_motor_speed(45,MOTOR_FWD );
		     delay_ms(400);		
		}
}

void SEARCH_REINFORCE(void ){
	
	if( !robotStatus.isonEdgeL && !robotStatus.isonEdgeR ){
			 GO_FORWARD (55,55);
		}
	else
	if( robotStatus.isonEdgeL && robotStatus.isonEdgeR ){
				 GO_STOP ();
				 delay_ms (40);
				 GO_BACK (60,60);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);		
			   STAGE_RIGHT_TURN180();
		}
	else	
	if( robotStatus.isonEdgeL==1 && robotStatus.isonEdgeR==0 ){
				 GO_STOP ();
				 delay_ms (40);
				 Set_L_motor_speed(40,MOTOR_REV);
		     Set_R_motor_speed(40,MOTOR_FWD );
		     delay_ms(90);		
				 GO_BACK (60,60);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);
				 Set_R_motor_speed(50,MOTOR_REV);
		     Set_L_motor_speed(50,MOTOR_FWD );
		     delay_ms(360);				
		}
	else
	if( robotStatus.isonEdgeL==0 && robotStatus.isonEdgeR==1 ){
				 GO_STOP ();
				 delay_ms (40);
				 Set_R_motor_speed(40,MOTOR_REV);
		     Set_L_motor_speed(40,MOTOR_FWD );
		     delay_ms(90);		
				 GO_BACK (60,60);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);
				 Set_L_motor_speed(50,MOTOR_REV);
		     Set_R_motor_speed(50,MOTOR_FWD );
		     delay_ms(360);		
		}
}


void SEARCH_VOID(void ){
	unsigned long int time=0;
	while( !robotStatus.isonEdgeL && !robotStatus.isonEdgeR ){
			if( robotStatus.isFORWARD ==1 ){STAGE_LEFT_TURN90();}
			else{
				SEARCH_PUSH ();
				if(time>=1000){time = 0;return;}
				else{	time++;delay_ms(1);}
			}
		}
	if( robotStatus.isonEdgeL && robotStatus.isonEdgeR ){
				 GO_STOP ();
				 delay_ms (40);
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);		
			   STAGE_RIGHT_TURN180();
		}
	else	
	if( robotStatus.isonEdgeL==1 && robotStatus.isonEdgeR==0 ){
				 GO_STOP ();
				 delay_ms (40);
				 Set_L_motor_speed(40,MOTOR_REV);
		     Set_R_motor_speed(40,MOTOR_FWD );
		     delay_ms(90);		
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);
				 Set_R_motor_speed(40,MOTOR_REV);
		     Set_L_motor_speed(40,MOTOR_FWD );
		     delay_ms(450);				
		}
	else
	if( robotStatus.isonEdgeL==0 && robotStatus.isonEdgeR==1 ){
				 GO_STOP ();
				 delay_ms (40);
				 Set_R_motor_speed(40,MOTOR_REV);
		     Set_L_motor_speed(40,MOTOR_FWD );
		     delay_ms(90);		
				 GO_BACK (50,50);
				 delay_ms(200);
				 GO_STOP ();
				 delay_ms (40);
				 Set_L_motor_speed(40,MOTOR_REV);
		     Set_R_motor_speed(40,MOTOR_FWD );
		     delay_ms(450);		
		}
}



void SEARCH_TEST(void){
	
extern uint16_t START_FLAG;
extern unsigned long int START_TIME;
	
			if(START_FLAG == 1 ){
			UP_STAGE ();
			START_FLAG = 2;

		}
		else if(START_FLAG == 2){
			if(START_TIME == 20000){
				GO_STOP ();
				while(1){
					delay_ms (1);
				}
				}			
			else {
				SEARCH_STAGE();
				}
		
			}


}

/*********************************************END OF FILE**********************/ 
