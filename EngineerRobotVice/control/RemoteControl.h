#ifndef REMOTECONTROL_H
#define REMOTECONTROL_H
#include "stm32f4xx_hal.h"
#include "Chassis.h"
//#include "BSP_UART.h"
#include "BSP_CAN.h"
#include "Gimble.h"
#include "VisionGimble.h"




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
	 int16_t P;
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

	
	typedef struct
{
	int16_t rc;
	int16_t tr;
	uint8_t state;
	
	uint8_t rc_state;
	uint8_t tr_state;


} TIME;



extern RC_Ctl_t  RC_CtrlData;
extern RC_Ctl_t  Key_CtrlData;
extern TIME time;

	
extern	float VisionYaw,VisionPitch,VisionLift;



//void gyroscope_USART_Init(void);
//void UART5_IRQHandler(void);
//void remote_contra(uint8_t mode);
//void gyroscope_init(void);
//void get_total_angle(void);
//void RemoteDataProcess(uint8_t *pData);
void RemoteDataProcess(uint8_t *pData);
//void CAN_RemoteControlSend(void);
void CAN_ChassisSend(void);
void CAN_GimbleSend(void);

void Timer_Proceice(uint8_t state);

void CAN_VisionGimble(void);
	
void CAN_PrepareGimbleSend(void);

void CAN_PrepareVisionGimble(void);

#endif

