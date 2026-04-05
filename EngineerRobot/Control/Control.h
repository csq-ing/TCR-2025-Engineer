#ifndef _CONTROL_H
#define _CONTROL_H
#include "stm32f4xx_hal.h "

#include "Keymouse.h"
#include "RemoteControl.h"
#include "OneKey.h"


//void SimpleRemoteControl(uint8_t temp);

//void OneKey_RemoteControl(uint8_t temp);   //Ò»¼ü¼ÓÒ£¿ØÆ÷

//void Component_Reposition(void);

void EndEffector_Send(void);
void LRE_Send(void);
void RobotArmSend(void);
void OneKey_Control(void);


typedef enum{
	
	RmoteControl ,
	KeyMouse,
	Prepare
  
}ControlMenu;



#endif
