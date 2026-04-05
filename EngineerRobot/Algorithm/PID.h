#ifndef PID_H
#define PID_H
#define FILTER_BUF_LEN		5
#include "stm32f4xx_hal.h  "

enum PID_MODE
{
    PID_DELTA,
	  PID_DMMODE
};

typedef struct
{
    uint8_t mode;
    //PID 三参数
    float Kp;
    float Ki;
    float Kd;

    float max_out;  //最大输出
    float max_iout; //最大积分输出

    float set;
    float fdb;

    float out;
    float Pout;
    float Iout;
    float Dout;
    float Dbuf[3];  //微分项 0最新 1上一次 2上上次
    float error[3]; //误差项 0最新 1上一次 2上上次
	
	  float dead_line;

} PidTypeDef;

typedef struct {
    float acceleration; // 加速度
    float deceleration; // 减速度
    float max_speed;    // 最大速度
    float current_speed;// 当前速度
    float target_speed; // 目标速度
    float position;     // 当前位置
    float target_position; // 目标位置
} Trapezoidal_TypeDef;

float PID_Calc(PidTypeDef *pid, float ref, float set);
void PID_Init(PidTypeDef *pid, uint8_t mode,float Kp,float Ki,float Kd, float max_out, float max_iout, float deadline);
void Handle_Angle8191_PID_Over_Zero(int16_t  *tar, int16_t *cur);
//void Trapezoidal_Init(Trapezoidal_TypeDef *trapezoidal, float acceleration, float deceleration, float max_speed);
//void Trapezoidal_Update(Trapezoidal_TypeDef *trapezoidal, float target_position, float position, float current_speed);

#endif


