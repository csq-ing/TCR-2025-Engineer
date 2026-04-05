#ifndef ROBOTARM_H
#define ROBOTARM_H
#include "stm32f4xx_hal.h  "

#include "BSP_CAN.h"
#include "PID.h"
#include "Trapezoidal_AD.h"


void RobotArm_Send(uint8_t state,float YawSet,float RollSet);
void DMMotor_DateProcess(float YawSet,float RollSet);
void PID_DM(void);


#endif


