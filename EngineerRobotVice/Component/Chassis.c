#include "Chassis.h"

extern MOTOR ChassisMotor[4];

int16_t  Motor_Transfor[4];
TrapezoidalMotion Chassis_Trapezoidal;


/*底盘电机pid初始化*/
PidTypeDef surgewheel_pid[4];
void PID_EndEffector(void)
{
	PID_Init(&surgewheel_pid[0],PID_POSITION,5,0,0,8000,1000,0);
	PID_Init(&surgewheel_pid[1],PID_POSITION,5,0,0,8000,1000,0);	
	PID_Init(&surgewheel_pid[2],PID_POSITION,5,0,0,8000,1000,0);	
	PID_Init(&surgewheel_pid[3],PID_POSITION,5,0,0,8000,1000,0);	
	
	trapezoidal_init(&Chassis_Trapezoidal,1,-1);

}

	int16_t wheel_rpm[4];
float wheeltemp=0;

void MotorDataProcess(int8_t set_down,int16_t x,int16_t y1,int16_t w,int16_t y2,int8_t Multiple)
{	
	/*麦轮解算*/
	if(y2==0)
	{
		
//		if(Multiple==10)
//		{
//			if(y1>100&&y1<2500)
//				{
//					wheeltemp++;
//					if(wheeltemp>700)
//						wheeltemp=700;
//					
//					wheel_rpm[0] =(x+y1+w)*Multiple+wheeltemp;   
//					wheel_rpm[1] =(x-y1+w)*Multiple;
//					wheel_rpm[2] =(-x-y1+w)*Multiple;
//					wheel_rpm[3] =(-x+y1+w)*Multiple+wheeltemp+500;
//				}

//			else
//				{
//					if(wheeltemp>0)
//						wheeltemp=wheeltemp-0.5f;
//					wheel_rpm[0] =(x+y1+w)*Multiple+wheeltemp;   
//					wheel_rpm[1] =(x-y1+w)*Multiple;
//					wheel_rpm[2] =(-x-y1+w)*Multiple;
//					wheel_rpm[3] =(-x+y1+w)*Multiple+wheeltemp;								
//				}
//		}
//		else
//			{
//				wheel_rpm[0] =(x+y1+w)*Multiple;   
//				wheel_rpm[1] =(x-y1+w)*Multiple;
//				wheel_rpm[2] =(-x-y1+w)*Multiple;
//				wheel_rpm[3] =(-x+y1+w)*Multiple;								
//			}		
//	}		
//	else
//	{
//		wheel_rpm[0] =(x+y2+w)*Multiple;   
//		wheel_rpm[1] =(x-y2+w)*Multiple;
//		wheel_rpm[2] =(-x-y2+w)*Multiple;
//		wheel_rpm[3] =(-x+y2+w)*Multiple;
//	}		


				wheel_rpm[0] =(x-y1+w)*Multiple;//+wheeltemp;   
				wheel_rpm[1] =(-x-y1+w)*Multiple;
				wheel_rpm[2] =(-x+y1+w)*Multiple;
				wheel_rpm[3] =(x+y1+w)*Multiple;//+wheeltemp;								

	}		
	else
	{
			wheel_rpm[0] =(x-y2+w)*Multiple;//+wheeltemp;   
			wheel_rpm[1] =(-x-y2+w)*Multiple;
			wheel_rpm[2] =(-x+y2+w)*Multiple;
			wheel_rpm[3] =(x+y2+w)*Multiple;//+wheeltemp;						
		
//		wheel_rpm[0] =(x+y2+w)*Multiple;   
//		wheel_rpm[1] =(x-y2+w)*Multiple;
//		wheel_rpm[2] =(-x-y2+w)*Multiple;
//		wheel_rpm[3] =(-x+y2+w)*Multiple;
	}		
	
	/*遥控器断电处理*/

		if (set_down!=0&&ChassisMotor[0].temperature<60&&ChassisMotor[1].temperature<60
			&&ChassisMotor[2].temperature<60&&ChassisMotor[3].temperature<60)
		{
		//底盘数据处理
			Motor_Transfor[0]= PID_Calc(&surgewheel_pid[0],ChassisMotor[0].speed ,wheel_rpm[0]);
			Motor_Transfor[1]= PID_Calc(&surgewheel_pid[1],ChassisMotor[1].speed ,wheel_rpm[1]);
			Motor_Transfor[2]= PID_Calc(&surgewheel_pid[2],ChassisMotor[2].speed ,wheel_rpm[2]);
			Motor_Transfor[3]= PID_Calc(&surgewheel_pid[3],ChassisMotor[3].speed ,wheel_rpm[3]);
		}		
//		else{
//		Motor_Transfor[0]= PID_Calc(&surgewheel_pid[0],ChassisMotor[0].speed ,0);
//		Motor_Transfor[1]= PID_Calc(&surgewheel_pid[1],ChassisMotor[1].speed ,0);
//		Motor_Transfor[2]= PID_Calc(&surgewheel_pid[2],ChassisMotor[2].speed ,0);
//		Motor_Transfor[3]= PID_Calc(&surgewheel_pid[3],ChassisMotor[3].speed ,0);
//		}
		else
		{	
			Motor_Transfor[0]=0;
			Motor_Transfor[1]=0;
			Motor_Transfor[2]=0;
			Motor_Transfor[3]=0;			
 		}
		
		CAN1_Send(0x200,Motor_Transfor[0],Motor_Transfor[1],Motor_Transfor[2],Motor_Transfor[3]);		

}

//void MotorDataProcess(int8_t set_down)
//{	
//	/*麦轮解算*/
//	int16_t wheel_rpm[4];
//	wheel_rpm[0] =(-RC_CtrlData.rc.ch2+RC_CtrlData.rc.ch3)*10;   
//	wheel_rpm[1] =(-RC_CtrlData.rc.ch2-RC_CtrlData.rc.ch3)*10;
//	wheel_rpm[2] =(RC_CtrlData.rc.ch2-RC_CtrlData.rc.ch3)*10;
//	wheel_rpm[3] =(RC_CtrlData.rc.ch2+RC_CtrlData.rc.ch3)*10;		
//	/*遥控器断电处理*/
//  	if(set_down==0)
//		{	
//		Motor_Transfor[0]=0;
//		Motor_Transfor[1]=0;
//		Motor_Transfor[2]=0;
//		Motor_Transfor[3]=0;			
// 		}
//		if (set_down==1)
//		{
//		//底盘数据处理
//  	Motor_Transfor[0]= PID_Calc(&surgewheel_pid[0],ChassisMotor[0].speed ,wheel_rpm[0]);
//		Motor_Transfor[1]= PID_Calc(&surgewheel_pid[1],ChassisMotor[1].speed ,wheel_rpm[1]);
//		Motor_Transfor[2]= PID_Calc(&surgewheel_pid[2],ChassisMotor[2].speed ,wheel_rpm[2]);
//		Motor_Transfor[3]= PID_Calc(&surgewheel_pid[3],ChassisMotor[3].speed ,wheel_rpm[3]);
//		}			
//}
