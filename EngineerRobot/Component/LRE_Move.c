#include "LRE_Move.h"


/*
温馨提示：
齿轮控制的东西pid要加死区（我的PID_DMMODE模式没有自带死区误差，
所以我直接用if else写了一个，建议自己写在pid函数里，这样比较好看）


*/
 PidTypeDef Extend_PID;
 PidTypeDef ExtendPosition_PID;

 PidTypeDef LRMove_PID;
 PidTypeDef TLRMove_PID;

void PID_LRE(void)
{
	
	PID_Init(&Extend_PID,PID_DMMODE,40,50,0,8000,2000,0);	
	PID_Init(&ExtendPosition_PID,PID_DMMODE,15,0,0,8000,0,0);
	PID_Init(&LRMove_PID,PID_DELTA,10,0,0,10000,0,0);	
  PID_Init(&TLRMove_PID,PID_DELTA,1,0,0,8000,0,0);	

}



uint8_t s[2]={0};

int16_t temp[3]={0};

float Extend=0;

int8_t s4=0,Etemp=0;

float Extend_Angle=0;
float ESet=0;
float num=0;


void L_LimitSwitchPosition(float ExtendSet,int16_t *ExtendSent)
{

	if((Exten.angle-temp[1]) < -4096)
		Exten.circle--;
	else if((Exten.angle-temp[1]) > 4096)
		Exten.circle++;
	temp[1]=Exten.angle;
	
	Extend_Angle=(float)((float)Exten.circle+(float)(Exten.angle-temp[0])/8191.f)*20.f;

	
	switch(s4)
	{
		case 0:
			
			num++;
		if(num>1200)
			num=1200;
			*ExtendSent=PID_Calc(&ExtendPosition_PID,Exten.speed,num);
			s[0]=0;
			
		if(Exten.current>4000&&Exten.speed<20)
			Etemp++;
		
		if(Etemp>15)
			s4=1;
			
		break;		
	
		case 1:
			
			if(s[0]==0)
			{
				s[0]=1;
				temp[1]=Exten.angle;
				Exten.circle=0;
				temp[0]=Exten.angle;
			}			
			if(Exten.temperature<50)
			{				

				Extend+=ExtendSet*0.8f;
					
				if(Extend<0)
					Extend=0;
				if(Extend>1000)
					Extend=1000;
				
        if(Extend_Angle-Extend<20&&Extend_Angle-Extend>-20)  

				*ExtendSent=0;

				else
				{
					ESet=PID_Calc(&ExtendPosition_PID,Extend_Angle,Extend);			
					*ExtendSent=PID_Calc(&Extend_PID,Exten.speed,-ESet); 
				}
//				*ExtendSent=0;	
								
			}
			else

				*ExtendSent=0; 
			
		break;
			
		case 2:    //一键放矿
			
			Extend=Extend+1;
				
			if(Extend<0)
				Extend=0;
			if(Extend>50)
				Extend=50;
	
			ESet=PID_Calc(&ExtendPosition_PID,Extend_Angle,Extend);			
			*ExtendSent=PID_Calc(&Extend_PID,Exten.speed,-ESet); 
			
			if(Extend-50<10&&Extend-50>-10)
				s4=1;
			
		break;
			
		case 3:
			
			Extend=Extend-1;
				
			if(Extend<0)
				Extend=0;
			if(Extend>1000)
				Extend=1000;
	
			ESet=PID_Calc(&ExtendPosition_PID,Extend_Angle,Extend);			
			*ExtendSent=PID_Calc(&Extend_PID,Exten.speed,-ESet); 
			
			if(Extend<10)
				s4=1;
			
		break;
	}	

}


void L_LimitSwitch(int16_t ExtendSet,int16_t *ExtendSent)
{
				
	s[0]=0;

	if(Exten.temperature<50&&Exten.current<3000)
	{
		*ExtendSent=PID_Calc(&ExtendPosition_PID,Exten.speed,ExtendSet); 	
		if(*ExtendSent>50&&*ExtendSent<-50)
			
	  *ExtendSent=0; 	
		
  }
	else
	
	  *ExtendSent=0; 	
	

}

int16_t set;
uint8_t s6=Normal;

void RE_LimitSwitch(int16_t LR_MoveSet,int16_t *LR_MoveSent)
{

		switch (s6)
	{
		
		case Right:
			
			set=PID_Calc(&LRMove_PID,LR_Move.speed,4000); 
		
		break;	
		
		case Left:
			
			set=PID_Calc(&LRMove_PID,LR_Move.speed,-4000); 
		
		break;

		case RightLimit:
			
			if(LR_MoveSet>=0)
				
				LR_MoveSet=0;
			
			else 
				
				s6=Normal;
									
			set=PID_Calc(&LRMove_PID,LR_Move.speed,LR_MoveSet);
			
		break;
			
		case LeftLimit:
			
			if(LR_MoveSet<=0)
				
				LR_MoveSet=0;		
			
			else 
				
				s6=Normal;			
			
			set=PID_Calc(&LRMove_PID,LR_Move.speed,LR_MoveSet);
			
		break;
		
		case Normal:
			
			set=PID_Calc(&LRMove_PID,LR_Move.speed,LR_MoveSet); 
			
		break;
			
		}
	
//	if(s[1]==0)
//	{
//		s[1]=1;
//		temp[0]=LR_Move.angle;
//	}

//	if((LR_Move.angle-temp[0]) < -4096)
//	  LR_Move.circle--;
//	else if((LR_Move.angle-temp[0]) > 4096)
//	  LR_Move.circle++;	
//	temp[0]=LR_Move.angle;
	
	*LR_MoveSent = PID_Calc(&TLRMove_PID,LR_Move.current,set); 
	
}


