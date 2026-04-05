#include "VisionGimble.h"

PidTypeDef VisionGimble_PID;
PidTypeDef VisionPosition_PID;
TrapezoidalMotion VisionGimble_Trapezoidal;

extern MOTOR Vision_Lifting;

void PID_TrapezoidalInit_VisionGimbl(void)
{
	
	PID_Init(&VisionGimble_PID,PID_DMMODE,6,20,0,8000,0,0);
	PID_Init(&VisionPosition_PID,PID_DMMODE,12,0,0,8000,0,0);
	
	trapezoidal_init(&VisionGimble_Trapezoidal,50,-50);

}


void Servo_PitchYaw(uint16_t PitchSet,uint16_t YawSet)
{
	
	__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1, PitchSet);    //5到25    //1900到1500
	
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, YawSet);
	
}




int16_t VisionGimble_Lift=0; 


VISION_ENUM VisionState=VISION_RESET;


void VisionGimble_LiftSend(float  LiftSet)          //gimble中发送
{
	static bool data_clear=0,reset_once=0;
	static int8_t data_time=0;	
	static int16_t temp[2]={0};	
	static float Vision=0;
	static float VSet=0,Vs=0;
	static float num=0;

	
	if((Vision_Lifting.angle-temp[1]) < -4096)
		Vision_Lifting.circle--;
	else if((Vision_Lifting.angle-temp[1]) > 4096)
		Vision_Lifting.circle++;
	temp[1]=Vision_Lifting.angle;
	
float	Vision_Angle=(float)((float)Vision_Lifting.circle+(float)(Vision_Lifting.angle-temp[0])/8191.f)*30.f;

	
	switch(VisionState)
	{
		
		case VISION_RESET:
			
		if(!reset_once)
		{
			num=0;
			Vision=0;
			data_time=0;			
			data_clear=0;
			reset_once=1;
		}
			num+=0.2f;
		if(num>800)
			num=800;
		VisionGimble_Lift=PID_Calc(&VisionPosition_PID,Vision_Lifting.speed,num);
			
		if(Vision_Lifting.current>3800&&Vision_Lifting.speed<50)
			data_time++;
		
		if(data_time>STATE_TIME)
			VisionState=VISION_NOMORL;
		
					
		break;		
	
		case VISION_NOMORL:
			
			reset_once=0;
			if(data_clear==0)
			{
				data_clear=1;
				temp[1]=Vision_Lifting.angle;
				Vision_Lifting.circle=0;
				temp[0]=Vision_Lifting.angle;
			}			
			if(Vision_Lifting.temperature<50)
			{				

				Vision+=LiftSet;
					
				if(Vision<0)
					Vision=0;
				if(Vision>1400)
					Vision=1400;

				Vs=trapezoidal_interrupt(&VisionGimble_Trapezoidal,Vs,Vision);
						
//				if(Vision-Vision_Angle>-30&&Vision-Vision_Angle<30)
//					VisionGimble_Lift=0;
				
//				else
//					{
						VSet=PID_Calc(&VisionPosition_PID,Vision_Angle,Vs);			
						VisionGimble_Lift=PID_Calc(&VisionGimble_PID,Vision_Lifting.speed,-VSet); 
//					}
				
//					VisionGimble_Lift=0;	
								
			}
			else

				VisionGimble_Lift=0; 
			
		break;
			
		case  VISION_TOP:

			reset_once=0;
		
		if(Vision<=1000)
			Vision=Vision+1;
		else
			Vision=Vision-1;
			
				
			if(Vision<0)
				Vision=0;
			if(Vision>1000)
				Vision=1000;
	
			VSet=PID_Calc(&VisionPosition_PID,Vision_Angle,Vision);			
			VisionGimble_Lift=PID_Calc(&VisionGimble_PID,Vision_Lifting.speed,-VSet); 
			
			if(Vision-1000<10&&Vision-1000>-10)
				VisionState=VISION_NOMORL;
			
		break;
			
		case VISION_50:
			
			reset_once=0;
		
			Vision=500;
	
			VSet=PID_Calc(&VisionPosition_PID,Vision_Angle,Vision);			
			VisionGimble_Lift=PID_Calc(&VisionGimble_PID,Vision_Lifting.speed,-VSet); 
			
			if(Vision-500<10&&Vision-500>-10)
				VisionState=VISION_NOMORL;
			
		break;


		case VISION_DOWN:
			
			reset_once=0;
		
			Vision=0;
	
			VSet=PID_Calc(&VisionPosition_PID,Vision_Angle,Vision);			
			VisionGimble_Lift=PID_Calc(&VisionGimble_PID,Vision_Lifting.speed,-VSet); 
			
			if(Vision<10)
				VisionState=VISION_NOMORL;
			
		break;
			
		case  VISION_PREPARE:
			
			reset_once=0;
		
			data_clear=0;
								
			VisionGimble_Lift=PID_Calc(&VisionPosition_PID,Vision_Lifting.speed,LiftSet);		
		
		break;
	}	

}	


