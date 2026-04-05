#include "RobotArm.h"

/*

4310使用小技巧：

1.有奇奇怪怪的问题先升级固件库	
https://gitee.com/kit-miao/damiao-dynamic
从这里下载
以3开头的

2.优化等级不能选0
具体为啥还不知，等后人解决

3.不能一边给电机发值一边启动电机，
所以在第一个电机启动的delay时不能给第二个电机发值

4.MIT模式：帧 ID 就为设定的 CAN ID 值
位置速度模式：帧 ID 为设定的 CAN ID 值加上 0x100 的偏移
速度模式：帧 ID 为设定的 CAN ID 值加上 0x200 的偏移

5.mit模式没有i，所以位置环不准，所以要自写pid

6.4310配置采样点2，15，5，1

7.4310单独一路，不要跟其他东西放一起

*/

/*  

从4310一系列问题中学到的小知识：

1.can一边断了寄存器会显示有接收，但是fifo没值

2.ESR是can的错误寄存器，LEC记录最近一次错误的类型

3.TDL0R与TDL0H是发送高低位寄存器，
CAN_RDLxR和 CAN_RDHxR是接收高低位寄存器

4.debug时可以看打数据断点，观察数据是否被串改

*/



 PidTypeDef YawSpeed_PID;
 PidTypeDef PitchSpeed_PID;
 PidTypeDef YawPosition_PID;
 PidTypeDef PitchPosition_PID;
 
 TrapezoidalMotion Yaw_Trapezoidal;
 TrapezoidalMotion Pitch_Trapezoidal;

 
 
// Trapezoidal_TypeDef PitchArm;
// Trapezoidal_TypeDef YawArm;


void PID_DM(void)
{
	
	PID_Init(&YawSpeed_PID,PID_DMMODE,0.35,0.018,0,9,2,0);
	PID_Init(&PitchSpeed_PID,PID_DMMODE,0.35,0.020,0,9,2,0);	
	
	PID_Init(&YawPosition_PID,PID_DMMODE,1,0,0,70,0,0);
	PID_Init(&PitchPosition_PID,PID_DMMODE,1,0,0,70,0,0);	
	
	trapezoidal_init(&Yaw_Trapezoidal,0.5,-0.5);
	trapezoidal_init(&Pitch_Trapezoidal,0.5,-0.5);

}



/*机械臂pitch，yaw由两个4310控制*/
/*电机启动*/

uint8_t SetZero[2];

float PitchSent=0;
float YawSent=0;

float RowSentPosition=0;
float YawSentPosition=0;

float PitchTrapezoidal=0;
float YawTrapezoidal=0;

float YSet=0,RSet=0;
void DMMotor_DateProcess(float YawSet,float PitchSet)
{	

//	if ((int16_t)YawSet>(int16_t)YSet)
//		YSet+=0.5f;		
//	else if ((int16_t)YawSet<(int16_t)YSet)
//		YSet-=0.5f;	
//	else
//		YawSet=YSet;

//	if ((int16_t)PitchSet>(int16_t)RSet)
//		RSet+=0.5f;		
//	else if ((int16_t)PitchSet<(int16_t)RSet)
//		RSet-=0.5f;
//   else 
//		 PitchSet=RSet;	
	
	
	
//	if((YawSet/200.00f-YawMotor.position)>=0.20f)
//	{
//		YawSet=200.0f*(0.1f+YawMotor.position);
//		SetZero[0]=1;                                                            
//	}
//							                 
//	else if((YawSet/200.00f-YawMotor.position)<=-0.20f)                                  
//	{
//		YawSet=200.0f*(-0.1f+YawMotor.position);
//		SetZero[0]=1;
//	}
//	
//	else if(SetZero[0]==1)
//	{
//		YawSet=0;
//		SetZero[0]=0;
//	}
//							               
//	if((PitchMotor.position-PitchSet/200.00f)>=0.20f)
//	{
//		PitchSet=200.0f*(-0.1f+PitchMotor.position);
//		SetZero[1]=1;
//	}                                   
//	else	if((PitchMotor.position-PitchSet/200.00f)<=-0.20f)
//	{
//		PitchSet=200.0f*(PitchMotor.position+0.1f);
//		SetZero[1]=1;
//	}
//	else if(SetZero[1]==1)
//	{
//		PitchSet=0;
//		SetZero[1]=0;
//	}
	
	YSet=trapezoidal_interrupt(&Yaw_Trapezoidal,YSet,YawSet);      
	RSet=trapezoidal_interrupt(&Pitch_Trapezoidal,RSet,PitchSet);

	
	YawSentPosition=PID_Calc(&YawPosition_PID,YawMotor.position,YSet/200);
//	Trapezoidal_Update(&YawArm,YawSentPosition,YawMotor.position,YawMotor.velocity);
	YawSent=PID_Calc(&YawSpeed_PID,YawMotor.velocity,YawSentPosition);
	
	RowSentPosition=PID_Calc(&PitchPosition_PID,PitchMotor.position,RSet/200);
//	Trapezoidal_Update(&PitchArm,RowSentPosition,PitchMotor.position,PitchMotor.velocity);
	PitchSent=PID_Calc(&PitchSpeed_PID,PitchMotor.velocity,RowSentPosition);

}

uint8_t Once1=1;
uint8_t Once2=1;


void RobotArm_Send(uint8_t state,float YawSet,float PitchSet)
{ 
		
	
	switch (state)
	{
		
		case 1:
		{
			
			switch (Once1)
			{	
				
				case 1:
					
					CAN2_send_DM_Clearing_motor(0x01);				
					Once1=2;
				
				break;
				
				case 2:
					
					CAN2_send_DM_Clearing_motor(0x02);
					Once1=3;
				
				break;

				case 3:
					
					CAN2_send_DM_Enable_motor(0x01);
				
					Once1=4;
				
				break;

				case 4:
					
					CAN2_send_DM_Enable_motor(0x02);
					Once1=5;
				
				break;	
				
				case 5:
					
					if(YawSet-(YawMotor.position*200)<-50||YawSet-(YawMotor.position*200)>50)

						PID_Init(&YawPosition_PID,PID_DMMODE,15,0,0,70,0,0);

					else

						PID_Init(&YawPosition_PID,PID_DMMODE,56,0,0,70,0,0);	
					
					ctrl_motor(0x02,0,0,0,0,YawSent);
					Once1=6;

				break;
				
				case 6:
					
				if(PitchSet-(PitchMotor.position*200)<-80||PitchSet-(PitchMotor.position*200)>80)

					PID_Init(&PitchPosition_PID,PID_DMMODE,15,0,0,70,0,0);

				else

					PID_Init(&PitchPosition_PID,PID_DMMODE,80,0,0,100,0,0);

					ctrl_motor(0x01,0,0,0,0,PitchSent);	
					Once1=5;

				break;

				
			}
			
		  break;
		
		 }
		
		case 0:
		{	
			
			switch (Once2)
			{	

				case 1:
				CAN2_send_DM_Disability_motor(0x01);	
				Once2=2;
				Once1=1;
				break;

				case 2:
				CAN2_send_DM_Disability_motor(0x02);
				Once2=1;
				Once1=1;
				break;

//				case 3:


//				break;

//				case 4:
//				CAN2_send_DM_Disability_motor(0x02);
//				Once2=1;
//				Once1=1;

//				break;
				
			}	
		
      break;	
		
    }
	}

	DMMotor_DateProcess(YawSet,PitchSet);	

}	





