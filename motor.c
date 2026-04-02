/**
  ******************************************************************************
  * @file    motor.c
  * @author  GQ
  * @version 
  * @date    
  * @brief   
  ******************************************************************************
  * @attention
  *
  ******************************************************************************
  */

#include "./motor/motor.h"

/********************************************************************************
  功能：	电机方向速度初始化
  参数：	无
  返回：	无
  备注：	速度取值区间0-100，方向控制： MOTOR_FWD  ---  前进
																		    MOTOR_REV  ---  后退
	
*********************************************************************************/
/**
  * @brief  左电机方向速度初始化
  * @param  无
  * @retval 无
  */
void Set_L_motor_speed(uint16_t speed,motor_dir_t direction)
 {
	 dutyfactor = speed;
	if (direction == MOTOR_FWD){
		TIM_SetCompare1(TIMER,0);
		TIM_SetCompare2(TIMER,dutyfactor);
	}
	else{
		TIM_SetCompare1(TIMER,dutyfactor);
		TIM_SetCompare2(TIMER,0);
	}
 }
 /**
  * @brief  右电机方向速度初始化
  * @param  无
  * @retval 无
  */
void Set_R_motor_speed(uint16_t speed,motor_dir_t direction)
 {
	 dutyfactor = speed;
	if (direction == MOTOR_FWD){
		TIM_SetCompare3(TIMER,0);
		TIM_SetCompare4(TIMER,dutyfactor);
	}
	else{
		TIM_SetCompare3(TIMER,dutyfactor);
		TIM_SetCompare4(TIMER,0);
	}
 }
  /**
  * @brief  前进
  * @param  无
  * @retval 无
  */
void GO_FORWARD(uint16_t l_speed,uint16_t r_speed){
	Set_L_motor_speed(l_speed,MOTOR_FWD);
	Set_R_motor_speed(r_speed,MOTOR_FWD);
	
}
   /**
  * @brief  后退
  * @param  无
  * @retval 无
  */
void GO_BACK(uint16_t l_speed,uint16_t r_speed){
	
	Set_L_motor_speed(l_speed,MOTOR_REV);
	Set_R_motor_speed(r_speed,MOTOR_REV);
	
}
   /**
  * @brief  左转
  * @param  无
  * @retval 无
  */

void GO_TURN_L(unsigned char speed){
		
		Set_L_motor_speed(speed,MOTOR_REV);
		Set_R_motor_speed(speed,MOTOR_FWD );

}
	
   /**
  * @brief  右转
  * @param  无
  * @retval 无
  */

void GO_TURN_R(unsigned char speed){
		
		Set_R_motor_speed(speed,MOTOR_REV);
		Set_L_motor_speed(speed,MOTOR_FWD );

}	
	
	
/**
  * @brief  停车
  * @param  无
  * @retval 无
  */
void GO_STOP(void ){
	Set_L_motor_speed(0,MOTOR_REV);
	Set_R_motor_speed(0,MOTOR_REV);
	
}

 /**
  * @brief  台沿左转弯_45
  * @param  无
  * @retval 无
  */
void STAGE_LEFT_TURN45(void){

		Set_L_motor_speed(30,MOTOR_REV);
		Set_R_motor_speed(30,MOTOR_FWD ); //40*135 = 30*180
		delay_ms(190);	
}

 /**
  * @brief  台沿左转弯_68
  * @param  无
  * @retval 无
  */
void STAGE_LEFT_TURN68(void){

		Set_L_motor_speed(40,MOTOR_REV);
		Set_R_motor_speed(40,MOTOR_FWD ); 
		delay_ms(203);
}

 /**
  * @brief  台沿左转弯_90
  * @param  无
  * @retval 无
  */
void STAGE_LEFT_TURN90(void){

		Set_L_motor_speed(40,MOTOR_REV);
		Set_R_motor_speed(40,MOTOR_FWD ); //30*360 = 40*270
		delay_ms(270);
	
}

 /**
  * @brief  台沿左转弯_113
  * @param  无
  * @retval 无
  */
void STAGE_LEFT_TURN113(void){

		Set_L_motor_speed(40,MOTOR_REV);
		Set_R_motor_speed(40,MOTOR_FWD );
		delay_ms(338);
}

 /**
  * @brief  台沿左转弯_135
  * @param  无
  * @retval 无
  */
void STAGE_LEFT_TURN135(void){

		Set_L_motor_speed(40,MOTOR_REV);
		Set_R_motor_speed(40,MOTOR_FWD );
		delay_ms(405);
}

 /**
  * @brief  台沿左转弯_180
  * @param  无
  * @retval 无
  */
void STAGE_LEFT_TURN180(void){

		Set_L_motor_speed(40,MOTOR_REV);
		Set_R_motor_speed(40,MOTOR_FWD );
		delay_ms(480);	
}

/**
  * @brief  台沿右转弯_45 
  * @param  无
  * @retval 无
  */
void STAGE_RIGHT_TURN45(void){

		Set_R_motor_speed(30,MOTOR_REV);
		Set_L_motor_speed(30,MOTOR_FWD );
		delay_ms(190);	
}

/**
  * @brief  台沿右转弯_68 
  * @param  无
  * @retval 无
  */
void STAGE_RIGHT_TURN68(void){

		Set_R_motor_speed(40,MOTOR_REV);
		Set_L_motor_speed(40,MOTOR_FWD );
		delay_ms(203);	
}

/**
  * @brief  台沿右转弯_90 
  * @param  无
  * @retval 无
  */
void STAGE_RIGHT_TURN90(void){

		Set_R_motor_speed(40,MOTOR_REV);
		Set_L_motor_speed(40,MOTOR_FWD );
		delay_ms(270);	
}

/**
  * @brief  台沿右转弯_113 
  * @param  无
  * @retval 无
  */
void STAGE_RIGHT_TURN113(void){

		Set_R_motor_speed(40,MOTOR_REV);
		Set_L_motor_speed(40,MOTOR_FWD );
		delay_ms(338);	
}

/**
  * @brief  台沿右转弯_135 
  * @param  无
  * @retval 无
  */
void STAGE_RIGHT_TURN135(void){

		Set_R_motor_speed(40,MOTOR_REV);
		Set_L_motor_speed(40,MOTOR_FWD );
		delay_ms(405);	
}

/**
  * @brief  台沿右转弯_180 
  * @param  无
  * @retval 无
  */
void STAGE_RIGHT_TURN180(void){

		Set_R_motor_speed(40,MOTOR_REV);
		Set_L_motor_speed(40,MOTOR_FWD );
		delay_ms(480);	
}

/*********************************************END OF FILE**********************/ 

