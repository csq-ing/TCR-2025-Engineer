#include "Gimble.h"


/*
温馨小提示：
1.3508，6020要写过热保护
2.记得加力矩环
3.我用的方法不能加I
*/

extern MOTOR Gimble_Lifting[2];
//extern MOTOR Gimble_X;
//extern MOTOR Gimble_Y;
//extern RC_Ctl_t  RC_CtrlData;

PidTypeDef GimbleLiftingSpeed_PID[2];
PidTypeDef GimbleLiftingTorque_PID[2];


int16_t GimbleLifting_Transfor[2];

///* 抬升初始角度motor0为3462，motor2为4130 */

///*
//梯形算法：
//梯形算法其实就是高中学过的加速度问题。
//已知位置求加速度，
//因此我们要将位置累加起来，
//顺便将限位写了，
//*/

/*位置累加处理*/
int16_t LiftTemp[2];

int16_t Ltemp[2]={0};

float LiftingLeftPosition,LiftingRightPosition,LiftPosition=0;
static bool s3=1;

void PositionProcess(void)
{
	
	if(s3)
	{
		Gimble_Lifting[0].circle=0;
		Gimble_Lifting[1].circle=0;
		Ltemp[0]=Gimble_Lifting[0].angle;
		Ltemp[1]=Gimble_Lifting[1].angle;
		s3=0;
	}
	
	if((Gimble_Lifting[0].angle-LiftTemp[0]) < -4096)
	  Gimble_Lifting[0].circle--;
	else if((Gimble_Lifting[0].angle-LiftTemp[0]) > 4096)
	  Gimble_Lifting[0].circle++;
	LiftTemp[0]=Gimble_Lifting[0].angle;
	LiftingLeftPosition=(float)(Gimble_Lifting[0].circle*4+(Gimble_Lifting[0].angle-Ltemp[0])/2048);
	
	if((Gimble_Lifting[1].angle-LiftTemp[1]) < -4096)
	  Gimble_Lifting[1].circle--;
	else if((Gimble_Lifting[1].angle-LiftTemp[1]) > 4096)
	  Gimble_Lifting[1].circle++;
	LiftTemp[1]=Gimble_Lifting[1].angle;
	LiftingRightPosition=(float)(Gimble_Lifting[1].circle*4+(Gimble_Lifting[1].angle-Ltemp[1])/2048);
	
	LiftPosition=LiftingRightPosition-LiftingLeftPosition;
	
}

///*梯形算法处理*/

//void TrapezoidProcessLifting(void)
//{
//		float SetPosition;
//		SetPosition=RC_CtrlData.rc.ch1*2;

//}

void PID_GimbleLifting(void)
{

	PID_Init(&GimbleLiftingSpeed_PID[0],PID_POSITION,12,0,0,6000,10000,0);
	PID_Init(&GimbleLiftingSpeed_PID[1],PID_POSITION,12,0,0,6000,10000,0);	
	PID_Init(&GimbleLiftingTorque_PID[0],PID_POSITION,1.2 ,0,0,9000,10000,0);	
	PID_Init(&GimbleLiftingTorque_PID[1],PID_POSITION,1.2,0,0,9000,10000,0);	

}
uint8_t LiftingTemp=0;
float SetPosition;

extern int16_t VisionGimble_Lift; 


RISEUP_ENUM RiseUp=RISEUP_RESET;


void  DataProcess_GimbleLifting(int16_t ch1,int8_t s2,int16_t time_state)
{
static	uint8_t times=0;

//	int error=Gimble_Lifting[0].speed+668-Gimble_Lifting[1].speed;
//	
//	float PositionError= PID_Calc(&GimbleLiftingPosiion_PID,error,0);
	  
	  float Torque[2];
//	  float TorqueAllocate[2];
    /*重力补偿*/
	 	if(s2==3)
		{
			
			switch(RiseUp)
			{
				case RISEUP_RESET:

					SetPosition=-800;

					Gimble_Lifting[0].circle=0;
					Gimble_Lifting[1].circle=0;
					s3=1;

				if((Gimble_Lifting[0].current<-1500&&Gimble_Lifting[0].speed==0)||(Gimble_Lifting[1].current>1500&&Gimble_Lifting[1].speed==0))
					times++;

//				if((Gimble_Lifting[0].current<-1000)||(Gimble_Lifting[1].current>1000))

				
				if(times>10)
				{
					RiseUp=RISEUP_NOMORL;
					times=0;
				}
										
				break;
				
				case RISEUP_NOMORL:
					
					 SetPosition=ch1*3;
						
					 PositionProcess();
				
						
					 if(LiftPosition<=-10&&SetPosition<0)
						 SetPosition=0;
					 
					 else if(LiftPosition>=310&&SetPosition>0)
						 SetPosition=0;
					 
					 break;
					 
				case RISEUP_80:
						PositionProcess();
				
						if(LiftPosition>80&&LiftPosition<90)
						{
							RiseUp=RISEUP_NOMORL;
							SetPosition=ch1*2.5;						
						}
						
						else	if(LiftPosition>=90)						
							SetPosition=-1000;
						else  if(LiftPosition<=80)						
							SetPosition=1000;
											
				break;

				case RISEUP_TOP:
						PositionProcess();
				
						if(LiftPosition>260&&LiftPosition<=270)
						{
							RiseUp=RISEUP_NOMORL;
							SetPosition=ch1*2.5;						
						}
						
						else	if(LiftPosition>=270)						
							SetPosition=-1000;
						else	if(LiftPosition<=260)						
							SetPosition=1000;						

						break;
						
				case RISEUP_120:
					
						PositionProcess();
				
						if(LiftPosition>120&&LiftPosition<=130)
						{
							RiseUp=RISEUP_NOMORL;
							SetPosition=ch1*2.5;						
						}
						
						else	if(LiftPosition>=130)						
							SetPosition=-1000;
						else  if(LiftPosition<=120)					
							SetPosition=1000;									
						
						break;
						
										
				case RISEUP_DOWM:
					
						PositionProcess();
				
						if(LiftPosition>0&&LiftPosition<=10)
						{
							RiseUp=RISEUP_NOMORL;
							SetPosition=ch1*2.5;						
						}
						
						else	if(LiftPosition>=130)						
							SetPosition=-1000;
						else  if(LiftPosition<=120)					
							SetPosition=1000;									
						
						break;

			}	
			
					
			 Torque[0]= PID_Calc(&GimbleLiftingSpeed_PID[0],Gimble_Lifting[0].speed,SetPosition);//-PositionError;
			 Torque[1]= PID_Calc(&GimbleLiftingSpeed_PID[1],Gimble_Lifting[1].speed,-SetPosition);// +PositionError;	
								
			 GimbleLifting_Transfor[0]=PID_Calc(&GimbleLiftingTorque_PID[0],Gimble_Lifting[0].current-GravityCompensation,Torque[0])+GravityCompensation;
			 GimbleLifting_Transfor[1]=PID_Calc(&GimbleLiftingTorque_PID[1],Gimble_Lifting[1].current+GravityCompensation,Torque[1])-GravityCompensation;			
		
			}
					
			if(Gimble_Lifting[0].temperature>60||Gimble_Lifting[1].temperature>60||time_state==0)
			{
				GimbleLifting_Transfor[0]=0;
				GimbleLifting_Transfor[1]=0;
								
				VisionGimble_Lift=0;     //图传抬升
			}		
	
	CAN1_Send(0x1FF,GimbleLifting_Transfor[0],GimbleLifting_Transfor[1],VisionGimble_Lift,0);	

}



void DataProcess_GimbleLifting_Prepare(int16_t ch1,int8_t s2,int16_t time_state)
{
	  
	float Torque[2];
	 	if(s2==3)
		{						
			 s3=1;
			
			 SetPosition=ch1*2.5;
							 
			 Torque[0]= PID_Calc(&GimbleLiftingSpeed_PID[0],Gimble_Lifting[0].speed,SetPosition);//-PositionError;
			 Torque[1]= PID_Calc(&GimbleLiftingSpeed_PID[1],Gimble_Lifting[1].speed,-SetPosition);// +PositionError;	
								
			 GimbleLifting_Transfor[0]=PID_Calc(&GimbleLiftingTorque_PID[0],Gimble_Lifting[0].current-GravityCompensation,Torque[0])+GravityCompensation;
			 GimbleLifting_Transfor[1]=PID_Calc(&GimbleLiftingTorque_PID[1],Gimble_Lifting[1].current+GravityCompensation,Torque[1])-GravityCompensation;	
		}
			
		if(Gimble_Lifting[0].temperature>60||Gimble_Lifting[1].temperature>60||time_state==0)
			{
				GimbleLifting_Transfor[0]=0;
				GimbleLifting_Transfor[1]=0;
								
				VisionGimble_Lift=0;     //图传抬升
			}		
	
	CAN1_Send(0x1FF,GimbleLifting_Transfor[0],GimbleLifting_Transfor[1],VisionGimble_Lift,0);		
			
}

