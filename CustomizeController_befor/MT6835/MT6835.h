#ifndef _MT6835_H_
#define _MT6835_H_
#include "stm32f4xx_hal.h"

#include "can.h"
#include "tim.h"
#include "usart.h"
#include <string.h> 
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


