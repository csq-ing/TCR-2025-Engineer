#ifndef CONTROL_H
#define CONTROL_H

#include "stm32f4xx_hal.h"

#include "Keymouse.h"
#include "RemoteControl.h"

#include "BSP_UART.h"

void Total_Control(void);
void VisionGimble_Send(void);
void timer_set(void);
void Chassis_Total_Send(void);


typedef enum{
	
	RmoteControl ,
	KeyMouse,
	Prepare
  
}ControlMenu;

extern uint8_t ControlMode;


//#define CustomizeController  1
//#define RemoteControl        1

#endif



