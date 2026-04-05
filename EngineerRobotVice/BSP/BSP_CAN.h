#ifndef BSP_CAN_H
#define BSP_CAN_H
#include "stm32f4xx_hal.h"
#include "can.h "
#include "stdio.h"
#include "math.h"
#include "RemoteControl.h"
#include "control.h"
#include "transmission.h"



#define MOTOR_MAX_NUM         7
#define P_MIN -12.5f
#define P_MAX 12.5f
#define V_MIN -30.0f
#define V_MAX 30.0f
#define KP_MIN 0.0f
#define KP_MAX 500.0f
#define KD_MIN 0.0f
#define KD_MAX 5.0f
#define T_MIN -10.0f
#define T_MAX 10.0f
typedef  struct {
	int16_t angle;
	int16_t speed;
	int16_t current;
	int16_t temperature;
	int16_t circle;//圈数
		
} MOTOR;

typedef struct
{
	int id;
  int p_int;
  int v_int;
  int t_int;
  float position;  //位置
  float velocity;  //速度
  float torque;    //力矩
	float Tmos;      //mos平均温度
	float Tcoil;     //线圈温度     
	float pos;       //位置
	float vel;       //速度
}Motor_t;
typedef struct
{
		uint8_t RISE;
		uint8_t EXTEND;
		uint8_t Temperature;
	  float  angle;
	  float  X;
	  float  Y;
}Reminder_data;

void reminder(void);
float uint_to_float(int x_int, float x_min, float x_max, int bits);
int float_to_uint(float x, float x_min, float x_max, int bits);

void CAN1_Send(int16_t StdId,int16_t data1,int16_t data2,int16_t data3,int16_t data4);
void CAN2_Send(int16_t StdId,uint8_t data1,uint8_t data2,uint8_t data3,uint8_t data4,uint8_t data5,uint8_t data6,uint8_t data7, uint8_t data8);


void CAN1_INIT(CAN_HandleTypeDef* hcan );
void CAN2_INIT(CAN_HandleTypeDef* hcan );

void DM_START(void);
void CAN2_sSend(uint8_t temp);	
void CAN2_MSend(void);

void CAN2_xySend(void);

void CAN2_TsSend(uint8_t temp);
void CAN2_TMSend(void);

#endif 


