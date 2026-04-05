#ifndef END_EFFECTOR_H
#define END_EFFECTOR_H
#include "stm32f4xx_hal.h  "

#include "PID.h"
#include "BSP_CAN.h"


#define  GravityCompensation   1000

extern uint8_t s5,s8;


void PID_EndEffector(void);
//void NoneOre_DateProcess(int16_t ch0,int16_t ch1,int16_t *RightSent,int16_t *LeftSent,uint8_t state);
//void Ore_DateProcess(int16_t ch0,int16_t ch1,int16_t *RightSent,int16_t *LeftSent,uint8_t state);
void Position_DateProcess(int16_t z,int16_t ch1,int16_t *RightSent,int16_t *LeftSent);
void Set_Deadline(int16_t *RightSent,int16_t *LeftSent);

void BigRoll_DateProcess(int16_t ch0,int16_t *BigRollSent);
void Set_Deadline_Roll(int16_t *RollSent);


#endif


