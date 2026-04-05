#ifndef _CUSTOMIZECONTROLLER_H
#define _CUSTOMIZECONTROLLER_H

#include "stm32f4xx_hal.h"
#include "crc8_crc16.h"


void CC_EndEffector_Send(void);
void CC_LRE_Send(void);
void CC_RobotArm_Send(uint8_t state);
void Data_Receive(uint8_t *Data);
 
 

#endif

