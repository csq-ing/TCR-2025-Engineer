#ifndef BSP_CAN_H
#define BSP_CAN_H
#include "stm32f4xx_hal.h"
#include "can.h "
#include "stdio.h"
#include "math.h"
//#include "RobotArm.h"
#include "RemoteControl.h"
#include "Control.h"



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
	int16_t circle;
		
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
		uint8_t Exten;
		uint8_t Temperature;
	  float  angle;
	  float  X;
	  float  Y;
}Reminder_data;



extern MOTOR EndEffectorRight;
extern MOTOR EndEffectorLeft;
extern MOTOR BigRoll;

extern MOTOR Exten;
extern MOTOR LR_Move;

extern Motor_t PitchMotor;
extern Motor_t YawMotor;


void reminder(void);
float uint_to_float(int x_int, float x_min, float x_max, int bits);
int float_to_uint(float x, float x_min, float x_max, int bits);


void CAN1_Send(int16_t StdId,int16_t data1,int16_t data2,int16_t data3,int16_t data4);
void CAN2_Send(int StdId,uint16_t data1,uint16_t data2,uint16_t data3,uint16_t data4);


void CAN2_send_DM_Enable_motor(uint16_t ID);
void CAN2_send_DM_Disability_motor(uint16_t ID);
void CAN2_send_DM_zero_motor(uint16_t ID);
void CAN2_send_DM_Clearing_motor(uint16_t ID);
void CAN2_send_DM_motor(uint16_t ID,float _pel,float _vel);
void DM_Enable(void);

void CAN1_INIT(CAN_HandleTypeDef* hcan );
void CAN2_INIT(CAN_HandleTypeDef* hcan );

//void CAN2_xySend(void);		
//void CAN2_sSend(uint8_t temp);	
void DM_Clearing(void);
void DM_Zero(void);
void ctrl_motor(uint16_t ID, float _pos, float _vel,
float _KP, float _KD, float _torq); 
void can_filter_init(void);

 void CAN_SendData(void);
void CAN2_RollSend(void)		;




#endif 


