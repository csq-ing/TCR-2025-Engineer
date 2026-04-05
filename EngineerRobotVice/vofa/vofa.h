#ifndef VOFA_H
#define VOFA_H

#include "stm32f4xx_hal.h"
#include "BSP_CAN.h"

typedef union 
{
	float f;
	uint8_t arr[4];
}vofa_f;

void SendWave(void);

#endif

