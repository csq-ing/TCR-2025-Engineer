#ifndef GIMBLE_H
#define GIMBLE_H

#include "stm32f4xx_hal.h"
#include "PID.h"
#include "BSP_CAN.h"
#include "VisionGimble.h"
#include <string.h>


typedef enum {	 
	RISEUP_RESET,
	RISEUP_NOMORL,
	RISEUP_80,
	RISEUP_120,
	RISEUP_TOP,	
	RISEUP_DOWM,
} RISEUP_ENUM;


extern RISEUP_ENUM RiseUp;

#define GravityCompensation   2000

void  DataProcess_GimbleLifting(int16_t ch1,int8_t s2,int16_t time_state);

void PID_GimbleLifting(void);

void DataProcess_GimbleLifting_Prepare(int16_t ch1,int8_t s2,int16_t time_state);


#endif



