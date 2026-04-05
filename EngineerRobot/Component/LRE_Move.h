#ifndef LRE_MOVE_H
#define LRE_MOVE_H
#include "stm32f4xx_hal.h  "

#include "BSP_CAN.h"
#include "PID.h"

void PID_LRE(void);
void L_LimitSwitch(int16_t ch1,int16_t *ExtendSent);
void RE_LimitSwitch(int16_t LR_MoveSet,int16_t *LR_MoveSent);
void L_LimitSwitchPosition(float ExtendSet,int16_t *ExtendSent);


typedef enum {
	Right,
	Left,
	RightLimit,
	LeftLimit,
	Normal	
}LROnce;

#endif


