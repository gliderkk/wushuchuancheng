#ifndef __MOTOR_H
#define	__MOTOR_H

#include "stm32f4xx.h"
#include "./motor/pwm.h"
#include "./delay/delay.h"

typedef enum
{
		MOTOR_FWD = 0,
		MOTOR_REV,
	}motor_dir_t;

static motor_dir_t direction = MOTOR_FWD;
static uint16_t dutyfactor = 0; 

void Set_L_motor_speed(uint16_t speed,motor_dir_t direction);
void Set_R_motor_speed(uint16_t speed,motor_dir_t direction);
void GO_FORWARD(uint16_t l_speed,uint16_t r_speed);
void GO_BACK(uint16_t l_speed,uint16_t r_speed);
void GO_TURN_L(unsigned char speed);
void GO_TURN_R(unsigned char speed);
void GO_STOP(void );
void STAGE_LEFT_TURN45(void);
void STAGE_LEFT_TURN68(void);
void STAGE_LEFT_TURN90(void);
void STAGE_LEFT_TURN113(void);
void STAGE_LEFT_TURN135(void);
void STAGE_LEFT_TURN180(void);
void STAGE_RIGHT_TURN45(void);
void STAGE_RIGHT_TURN68(void);
void STAGE_RIGHT_TURN90(void);
void STAGE_RIGHT_TURN113(void);
void STAGE_RIGHT_TURN135(void);	
void STAGE_RIGHT_TURN180(void);
#endif /* __MOTOR_H */

