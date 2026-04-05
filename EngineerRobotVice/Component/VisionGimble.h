#ifndef VISIONGIMBLE_H
#define VISIONGIMBLE_H
#include "stm32f4xx_hal.h"
#include "tim.h"
#include "BSP_CAN.h"
#include "Trapezoidal_AD.h"
#include <string.h>


void Servo_PitchYaw(uint16_t PitchSet,uint16_t YawSet);
void VisionGimble_LiftSend(float  LiftSet);          //gimble中发送
void PID_TrapezoidalInit_VisionGimbl(void);
void VisionGimble_PrepareLiftSend(float  LiftSet);          //gimble中发送

#define STATE_TIME     20



typedef enum {	 
	VISION_RESET,
	VISION_NOMORL,
	VISION_50,
	VISION_TOP,	
	VISION_PREPARE,
	VISION_DOWN,
} VISION_ENUM;

extern VISION_ENUM VisionState;


#endif
