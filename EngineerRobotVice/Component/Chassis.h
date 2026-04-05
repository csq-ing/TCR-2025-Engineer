#ifndef CHASSIS_H
#define CHASSIS_H
#include "stm32f4xx_hal.h"

#include "can.h "
#include "PID.h"
#include "BSP_CAN.h"
#include "Trapezoidal_AD.h"



void MotorDataProcess(int8_t set_down,int16_t x,int16_t y1,int16_t w,int16_t y2,int8_t Multiple);
void PID_EndEffector(void);


#endif 

