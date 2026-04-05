#ifndef _ONEKEY_H
#define _ONEKEY_H
#include "stm32f4xx_hal.h "

#include "End_Effector.h"
#include "RobotArm.h"
#include "LRE_Move.h"
#include "BSP_CAN.h"



enum  Key{
	ZKey=1,
	XKey,
  CKey,
  QKey,
	XCtrlkey,
  EKey,
	QCtrlKey,
	ECtrlKey
};

void OneKey(uint8_t key);
void Factory_Reset(uint8_t Qkey_state,uint8_t SHIFTKey_state);
void RE_OnceKey(uint8_t state);
void CAN2_MotorAttentin(void);


#endif
