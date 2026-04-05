#ifndef VOFA_H
#define VOFA_H

#include "stm32f4xx_hal.h"
#include "RobotArm.h"
#include "usart.h"
#include "stdio.h"
#include "pid.h"   
#include "LRE_Move.h"
#include "End_Effector.h"
#include "BSP_CAN.h"
#include "RemoteControl.h"



typedef union 
{
	float f;
	uint8_t arr[4];
}vofa_f;

void SendWave(void);

#endif

