#include "stm32f4xx.h"
#include "stm32f4xx_it.h"
#include "./led/led.h"
#include "./key/key.h"
#include "./hw/hw.h"
#include "./adc/adc _init.h"
#include "./oled/oled.h"
#include "./oled/bsp_i2c.h"
#include "./mpu6050/mpu6050.h"
#include "./usart/usart.h"	
#include "./mpu6050/i2c.h"
#include "./delay/delay.h"
#include "./encoder/encoder_timer.h"
#include "./bluetooth/bluetooth.h"
#include "./bluetooth/bsp_usart3.h"
#include "./timer/timer.h"
#include "./motor/motor.h"
#include "task_init.h"
#include "./k210/k210.h"
#include "./beep/beep.h"
#include "./motor/pwm.h"
#define USE_OLED_DISPLAY
robotStatusStructTypeDef robotStatus;
// 声明外部变量
double Angle[3];
int16_t START_FLAG = 0 ;
char  str[10];
extern unsigned int START_TIME;

/**
  * @brief  主函数
  * @param  无
  * @retval 无
  */
int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
	SystemTime_Init();
	Key_GPIO_Config();
	LED_GPIO_Config();
	BEEP_GPIO_Config();
	delay_init();
	i2c_init();
	oled_Init();
	PWM_Init();
	HW_init();
	sensor_init();
	timer_init();
	uart_init(115200);
  k210_init(115200);
  bsp_usart3_init(9600);
	oled_ShowStr(0,0,"INIT DONE",6,8);	
	
	robotStatus.isAttack = 0;
	robotStatus.Bluetooth = 1; //手动修改，是否要连接蓝牙
//	int apple = 0;

  while(1){		
//		if(robotStatus.Bluetooth == 0){
	/*********软启动*********/
//			while(START_FLAG == 0){GO_STOP();}
//			while(L_HW2 == 0 && R_HW2 == 0)
//       {
//				 GO_STOP();
//			 }		
//			GOTO_STAGE();
//			START_FLAG = 2;	
			if(robotStatus.Bluetooth == 0){
			while(1){
				#ifdef USE_OLED_DISPLAY
				char str[50];
				sprintf(&str[0],"START_FLAG:%d",START_FLAG);		
				sprintf (str,"L_HW = %d & %d & %d",L_HW1 ,L_HW2 ,L_HW3);
				oled_ShowStr(0,0,str,6,8);
				
				sprintf (str,"R_HW = %d & %d & %d",R_HW1 ,R_HW2 ,R_HW3);
				oled_ShowStr(0,1,str,6,8);
				
				sprintf (str,"B_BW = %d & %d",B_HW1 ,B_HW2);
				oled_ShowStr(0,2,str,6,8);
				
				sprintf (str,"F_HW = %d & %d",F_HW1 ,F_HW2);
				oled_ShowStr(0,3,str,6,8);
				
				sprintf (str,"F_UD = %d & %d & %d & %d",F_UP1 ,F_UP2, F_ES1 ,F_ES2);
				oled_ShowStr(0,4,str,6,8);
				
				sprintf (str,"StageFLAG = %d",robotStatus.isonStage);
				oled_ShowStr(0,5,str,6,8);
				
				sprintf (str,"START_TIME = %d",START_TIME);
				oled_ShowStr(0,6,str,6,8);
				#endif
//总任务
/*******************************************************************/
		if(START_FLAG == 2){
					if( robotStatus.isonStage ){
						if(robotStatus.isfindTarget ){task_attack ();}
						else if(!robotStatus.isfindTarget ){SEARCH_STAGE() ;}
					}
					else if( !robotStatus.isonStage ){GO_BACK (30,30);delay_ms(200);UP_STAGE ();}
	      }
	    }	
		}
/*******************************************************************/	
		
	 if(robotStatus.Bluetooth == 1){
		 while(1){
			if(robotStatus.isAttack ==1) GO_FORWARD(20,20);
			if(robotStatus.isAttack ==2) GO_BACK (20,20);
			if(robotStatus.isAttack ==3) GO_TURN_L(20);
			if(robotStatus.isAttack ==4) GO_TURN_R(20);
			if(robotStatus.isAttack ==0) GO_STOP();
			if(robotStatus.isAttack ==6) GO_FORWARD(60,60);//STAGE_LEFT_TURN90();
			if(robotStatus.isAttack ==7) STAGE_RIGHT_TURN45();//STAGE_RIGHT_TURN90();
			if(robotStatus.isAttack ==8) STAGE_LEFT_TURN180();//GO_FORWARD(60,60);
			if(robotStatus.isAttack ==9) STAGE_RIGHT_TURN180();//GO_BACK(70,70);
			
			sprintf(&str[0],"START_FLAG:%d",START_FLAG );
			oled_ShowStr(0,0,str,6,8);
			sprintf(&str[0],"Attack:%d",robotStatus.isAttack );
			oled_ShowStr(0,2,str,6,8);
	   }
	 }
	 
 //******hw_TEST******//
	 if(robotStatus.Bluetooth == 2){
		while(1){
			GO_STOP();delay_ms(1);

			#ifdef USE_OLED_DISPLAY
			char str[50];
//			sprintf(&str[0],"START_FLAG:%d",START_FLAG);		
//			sprintf (str,"L_HW = %d & %d & %d",L_HW1 ,L_HW2 ,L_HW3);
//			oled_ShowStr(0,0,str,6,8);
//			
//			sprintf (str,"R_HW = %d & %d & %d",R_HW1 ,R_HW2 ,R_HW3);
//			oled_ShowStr(0,1,str,6,8);
//			
//			sprintf (str,"B_BW = %d & %d",B_HW1 ,B_HW2);
//			oled_ShowStr(0,2,str,6,8);
//			
//			sprintf (str,"F_HW = %d & %d",F_HW1 ,F_HW2);
//			oled_ShowStr(0,3,str,6,8);
//			
//			sprintf (str,"F_UD = %d & %d & %d & %d",F_UP1 ,F_UP2, F_ES1 ,F_ES2);
//			oled_ShowStr(0,4,str,6,8);
//			
			sprintf(&str[0],"GRAY1:%d",ADC_ConvertedValue[0]);
			oled_ShowStr(0,0,str,6,8);
			sprintf(&str[0],"GRAY2:%d",ADC_ConvertedValue[1]);
			oled_ShowStr(0,1,str,6,8);		
			sprintf(&str[0],"GRAY3:%d",ADC_ConvertedValue[2]);
			oled_ShowStr(0,2,str,6,8);		
			sprintf(&str[0],"GRAY4:%d",ADC_ConvertedValue[3]);
			oled_ShowStr(0,3,str,6,8);
			sprintf(&str[0],"robot:onStage:%d",robotStatus.isonStage);
			oled_ShowStr(0,4,str,6,8);
			sprintf(&str[0],"Attack:%d",robotStatus.isAttack);
			oled_ShowStr(0,5,str,6,8);	
			#endif		
		}	 
  }
}
}

/*********************************************END OF FILE**********************/
