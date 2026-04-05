#ifndef REMOTECONTROL_H
#define REMOTECONTROL_H
#include "stm32f4xx_hal.h"
#include "BSP_CAN.h"
#include "BSP_UART.h"

#include "End_Effector.h"
#include "RobotArm.h"
#include "LRE_Move.h"




//#include "imu_data_decode.h"

typedef struct
{
 struct
 {
	 int16_t ch0;
	 int16_t ch1;
	 int16_t ch2;
	 int16_t ch3;
	 int8_t s1;
	 int8_t s2;
	 int8_t ps;
 }rc;
 struct
 {
 int16_t x;
 int16_t y;
 int16_t z;
 uint8_t press_l;
 uint8_t press_r;
 }mouse;
 struct
 {
 uint16_t v;
  }key;
  }RC_Ctl_t;

	
 extern RC_Ctl_t  RC_CtrlData;

//void gyroscope_USART_Init(void);
//void RemoteDataProcess(uint8_t *pData);
void RemoteDataProcess(uint8_t *pData);
void RC_LRE_Send(int16_t *ExtendSent,int16_t *LR_MoveSent);
void RC_EndEffector_Send(int16_t *RightSent,int16_t *LeftSent,int16_t *RollSent);
void RC_RobotArm_Send(uint8_t state,float *PitchSet,float *YawSet);
void RC_LRE_SendPrepare(int16_t *ExtendSent,int16_t *LR_MoveSent);
	


#endif
	
