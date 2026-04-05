#ifndef BSP_CAN_H
#define BSP_CAN_H
#include "stm32f4xx_hal.h"
#include "can.h "
#include "stdio.h"
#include "math.h"
#include <string.h> 
#include "usart.h"

//#include "RobotArm.h"
void OverZero360(int *temp ,int8_t *Temp ,int  *cur,float *Angle);
union{
	
  int32_t Ang;	
	uint8_t ang[4];

}shift;

struct Angle{
	int temp;
	int8_t Temp;
  float Init;
  int AngleCrrent;
  float AngleSet;	
};



#endif 


