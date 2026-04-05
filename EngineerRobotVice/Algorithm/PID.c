#include "PID.h"


#define LimitMax(input, max)   \
    {                          \
        if (input > max)       \
        {                      \
            input = max;       \
        }                      \
        else if (input < -max) \
        {                      \
            input = -max;      \
        }                      \
    }

void PID_Init(PidTypeDef *pid, uint8_t mode,float Kp,float Ki,float Kd, float max_out, float max_iout, float deadline)
{
    if (pid == NULL )
    {
        return;
    }
    pid->mode = mode;
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;
		pid->dead_line=deadline;
    pid->max_out = max_out;
    pid->max_iout = max_iout;
    pid->Dbuf[0] = pid->Dbuf[1] = pid->Dbuf[2] = 0.0f;
    pid->error[0] = pid->error[1] = pid->error[2] = pid->Pout = pid->Iout = pid->Dout = pid->out = 0.0f;
}

float PID_Calc(PidTypeDef *pid, float ref, float set)
{
    if (pid == NULL)
    {
        return 0.0f;
    }

    pid->error[2] = pid->error[1];
    pid->error[1] = pid->error[0];
    pid->set = set;
    pid->fdb = ref;
    pid->error[0] = set - ref;
					
    if (pid->mode == PID_POSITION)
    {
			pid->Pout = pid->Kp * pid->error[0];
			pid->Iout += pid->Ki * pid->error[0];
			pid->Dbuf[2] = pid->Dbuf[1];
			pid->Dbuf[1] = pid->Dbuf[0];
			pid->Dbuf[0] = (pid->error[0] - pid->error[1]);
			pid->Dout = pid->Kd * pid->Dbuf[0];
			LimitMax(pid->Iout, pid->max_iout);
			pid->out = pid->Pout + pid->Iout + pid->Dout;
			LimitMax(pid->out, pid->max_out);
    }
    else if (pid->mode == PID_DELTA)
    {
			pid->Pout = pid->Kp * (pid->error[0] - pid->error[1]);
			pid->Iout = pid->Ki * pid->error[0];
			pid->Dbuf[2] = pid->Dbuf[1];
			pid->Dbuf[1] = pid->Dbuf[0];
			pid->Dbuf[0] = (pid->error[0] - 2.0f * pid->error[1] + pid->error[2]);
			pid->Dout = pid->Kd * pid->Dbuf[0];
			pid->out =ref + pid->Pout + pid->Iout + pid->Dout;
			LimitMax(pid->out, pid->max_out);
    }
		else if (pid->mode == PID_DMMODE)
    {
			pid->Pout = pid->Kp * pid->error[0];
			pid->Iout += pid->Ki * (pid->error[0]-pid->error[1]);
			pid->Dbuf[2] = pid->Dbuf[1];     
			pid->Dbuf[1] = pid->Dbuf[0];
			pid->Dbuf[0] = (pid->error[0] - pid->error[1]);
			pid->Dout = pid->Kd * pid->Dbuf[0];
			LimitMax(pid->Iout, pid->max_iout);
			pid->out = pid->Pout + pid->Iout + pid->Dout;
			LimitMax(pid->out, pid->max_out);
    }
    return pid->out;
}

void PID_clear(PidTypeDef *pid)
{
    if (pid == NULL)
    {
        return;
    }

    pid->error[0] = pid->error[1] = pid->error[2] = 0.0f;
    pid->Dbuf[0] = pid->Dbuf[1] = pid->Dbuf[2] = 0.0f;
    pid->out = pid->Pout = pid->Iout = pid->Dout = 0.0f;
    pid->fdb = pid->set = 0.0f;
}

/* 角度Pid时，在更新tar和cur之后紧接着调用, 处理完再进行PID计算*/
void Handle_Angle8191_PID_Over_Zero(int16_t  *tar, int16_t  *cur)
{
	if(*tar - *cur > 4096)    //4096 ：半圈机械角度
	{
		*cur += 8192;        //8191,8192无所谓了，四舍五入
	}
	else if(*tar - *cur < -4096)
	{
		*cur = *cur - 8192;
	}
	else
	{
		//*cur = *cur;
		// do nothing
	}

}

