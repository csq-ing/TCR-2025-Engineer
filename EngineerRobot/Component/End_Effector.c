#include "End_Effector.h"

/*
温馨提示：
id相同的can不要分多次发
*/

/*机械末端电机初始化*/

 PidTypeDef EndEffectorRight_PID;
 PidTypeDef EndEffectorLeft_PID;
 PidTypeDef EndEffectorRightOre_PID;
 PidTypeDef EndEffectorLeftOre_PID;
 
 PidTypeDef EndEffectorPichPosition_PID;
 PidTypeDef EndEffectorYawPosition_PID;
 
 PidTypeDef BigRoll_PID;
 PidTypeDef BigRollPosition_PID;

void PID_EndEffector(void)
{
	//4000转

	PID_Init(&EndEffectorRight_PID,PID_DMMODE,8,50,0,8000,1000,0);
	PID_Init(&EndEffectorLeft_PID,PID_DMMODE,7.9,50,0,8000,1000,0);

	PID_Init(&EndEffectorRightOre_PID,PID_DMMODE,12,50,0,13000,3500,0);
	PID_Init(&EndEffectorLeftOre_PID,PID_DMMODE,12,50,0,13000,3500,0);	
	
	PID_Init(&EndEffectorPichPosition_PID,PID_DMMODE,25,0,0,8000,3500,0);
	PID_Init(&EndEffectorYawPosition_PID,PID_DMMODE,25,0,0,8000,3500,0);	
	
	PID_Init(&BigRoll_PID,PID_DMMODE,8,0,0,8000,3500,0);	
	PID_Init(&BigRollPosition_PID,PID_DMMODE,30,10,0,8000,1000,0);	

}

///*电机角度转末端角度*/



int Temp[3]={0};
float Pitch,Yaw,BigRoll_Angle;
uint8_t s3=0;
void Angle_Compose(void)
{
	if(s3==0)
	{
		s3=1;
		Temp[0]=EndEffectorRight.angle;
		Temp[1]=EndEffectorLeft.angle;
		Temp[2]=BigRoll.angle;
	}
	if((EndEffectorRight.angle-Temp[0]) < -4096)
	  EndEffectorRight.circle--;
	else if((EndEffectorRight.angle-Temp[0]) > 4096)
	  EndEffectorRight.circle++;
	Temp[0]=EndEffectorRight.angle;
	
	
	if((EndEffectorLeft.angle-Temp[1]) < -4096)
	  EndEffectorLeft.circle--;
	else if((EndEffectorLeft.angle-Temp[1]) > 4096)
	  EndEffectorLeft.circle++;
	Temp[1]=EndEffectorLeft.angle;

	if((BigRoll.angle-Temp[2]) < -4096)
	  BigRoll.circle--;
	else if((BigRoll.angle-Temp[2]) > 4096)
	  BigRoll.circle++;
	Temp[2]=BigRoll.angle;
	
	Pitch=(float)((EndEffectorRight.circle+EndEffectorRight.angle/8192)
	-(EndEffectorLeft.circle+EndEffectorLeft.angle/8192))*10;
	Yaw=(float)((EndEffectorRight.circle+EndEffectorRight.angle/8192)
	+(EndEffectorLeft.circle+EndEffectorLeft.angle/8192))*10;
	
	BigRoll_Angle=(float)(BigRoll.circle+BigRoll.angle/8192)*20;	
}



int16_t RightSet=0;
int16_t LeftSet=0;

//int8_t s1=0;
//int8_t s2=0;

float Deadline_Pitch=0;

uint8_t s5=0,s8=0;

void Set_Deadline(int16_t *RightSent,int16_t *LeftSent)
{
	
	Angle_Compose();
	
	switch(s5)
	{
		case 0:
			RightSet+=1;//(ch0+ch1)*4;
			LeftSet-=1;//(ch0-ch1)*4;	
			if(RightSet>2000)
				RightSet=2000;
			if(LeftSet<-2000)
				LeftSet=-2000;

			
			if(EndEffectorRight.current>3800&&EndEffectorLeft.current<-3600) /*测值*/
			{  
				RightSet=0;
				LeftSet=0;
				s5=1;
				EndEffectorLeft.circle=0;
				EndEffectorRight.circle=0;
				Pitch=0;	
			}
			
			*RightSent=(int16_t)PID_Calc(&EndEffectorRight_PID,EndEffectorRight.speed,RightSet); 
			*LeftSent=(int16_t)PID_Calc(&EndEffectorLeft_PID,EndEffectorLeft.speed,LeftSet); 	

			break;	
			
		case 1:
			RightSet-=1;//(ch0+ch1)*4;
			LeftSet+=1;//(ch0-ch1)*4;	
			if(RightSet<-2000)
				RightSet=-2000;
			if(LeftSet>2000)
				LeftSet=2000;
			if(EndEffectorRight.current<-3900&&EndEffectorLeft.current>3600) /*测值*/
				s5=2;
			
	    *RightSent=(int16_t)PID_Calc(&EndEffectorRight_PID,EndEffectorRight.speed,RightSet); 
	    *LeftSent=(int16_t)PID_Calc(&EndEffectorLeft_PID,EndEffectorLeft.speed,LeftSet); 
			
			break;	

		case 2:
		Deadline_Pitch=Pitch;
		*RightSent=0;
		*LeftSent=0;
		EndEffectorLeft.circle=0;
		EndEffectorRight.circle=0;
		Pitch=0;	
		s5=3;
		
		break;	
			
	}
		
}

int16_t RollSet=0;


float Deadline_Roll=0;

void Set_Deadline_Roll(int16_t *RollSent)
{
	switch(s8)
	{
		case 0:
			RollSet-=1;

			if(RollSet<-2000)
				RollSet=-2000;
			
			if(BigRoll.current<-3500&&BigRoll.speed>-20)
			{  
				RollSet=0;
				s8=1;
				BigRoll.circle=0;
				BigRoll_Angle=0;	
			}


			
			*RollSent=(int16_t)PID_Calc(&BigRoll_PID,BigRoll.speed,RollSet); 

			break;	
			
		case 1:
			
			RollSet+=1;

			if(RollSet>2000)
				RollSet=2000;
			
			if(BigRoll.current>3500&&BigRoll.speed<20)
			{  
				RollSet=0;
				s8=2;
				BigRoll_Angle=0;	
			}
			
			*RollSent=(int16_t)PID_Calc(&BigRoll_PID,BigRoll.speed,RollSet); 
			
			break;	

		case 2:
			Deadline_Roll=BigRoll_Angle;
			*RollSent=0;
			BigRoll.circle=0;
			BigRoll_Angle=0;	
			s8=3;
			
		break;	
	}		
	
}

//void NoneOre_DateProcess(int16_t ch0,int16_t ch1,int16_t *RightSent,int16_t *LeftSent,uint8_t state)    //历史废物
//{
//	Angle_Compose();
//	if(state==1)
//	{
//		RightSet=(ch0+ch1)*4;
//		LeftSet=(ch0-ch1)*4;	
//	
//	} 
//	else
//	{
//		RightSet=0;
//		LeftSet=0;	
//	}

//	
////	if(EndEffectorRight.current>5000||EndEffectorLeft.current<-5000)
////		s1=1;
////	if(s1==1&&(RightSet<-500||LeftSet>500))
////		s1=2;
////	if(EndEffectorRight.current<-5000||EndEffectorLeft.current>5000)
////		s1=3;
////	if(s1==3&&(RightSet>500||LeftSet<-500))
////		s1=4;
////	
//	if(s1!=1&&s1!=3)
//	{
//		s1=0;	
//	  *RightSent=(int16_t)PID_Calc(&EndEffectorRight_PID,EndEffectorRight.speed,RightSet); 
//		*LeftSent=(int16_t)PID_Calc(&EndEffectorLeft_PID,EndEffectorLeft.speed,LeftSet); 	
//	}
//	else
//	{
//		*RightSent=0;
//		*LeftSent=0;
//	}
//	
//}  

//void Ore_DateProcess(int16_t ch0,int16_t ch1,int16_t *RightSent,int16_t *LeftSent,uint8_t state)      //历史废物number two
//{
//	Angle_Compose();
//	if(state==1)
//	{
//		RightSet=(ch0+ch1)*4;
//		LeftSet=(ch0-ch1)*4;	
//	}
//	else
//	{
//	RightSet=0;
//	LeftSet=0;	
//	}
//	
//	if(EndEffectorRight.current>10000||EndEffectorLeft.current<-10000)
//		s2=1;
//	if(s2==1&&(RightSet<-500||LeftSet>500))
//		s2=2;
//	if(EndEffectorRight.current<-10000||EndEffectorLeft.current>10000)
//		s2=3;
//	if(s2==3&&(RightSet>500||LeftSet<-500))
//		s2=4;
//	
//	if(s2!=1&&s2!=3)
//	{
//		s2=0;	
//		*RightSent=(int16_t)PID_Calc(&EndEffectorRightOre_PID,EndEffectorRight.speed,RightSet); 
//		*LeftSent=(int16_t)PID_Calc(&EndEffectorLeftOre_PID,EndEffectorLeft.speed,LeftSet); 	
//	}
//	else
//	{
//		*RightSent=0;
//		*LeftSent=0;
//	}

//}

float Position_Pich=132,Position_Yaw=0,Position_BigRoll=160;

void Position_DateProcess(int16_t z,int16_t ch1,int16_t *RightSent,int16_t *LeftSent)
{
	
	  Angle_Compose();
		
		Position_Yaw+=(float)z/200.0f;
		Position_Pich+=(float)ch1/660.f;
		
		if(Position_Pich>Deadline_Pitch)
			{
				Position_Pich=Deadline_Pitch;
		  }
		if(Position_Pich<0)
			{
				Position_Pich=0;
			}		

		
		float PitchTemp=PID_Calc(&EndEffectorPichPosition_PID,-Pitch,Position_Pich);     //位置环
		float YawTemp=PID_Calc(&EndEffectorYawPosition_PID,Yaw,Position_Yaw); 
		
		RightSet=(-YawTemp+PitchTemp);
		LeftSet=(-YawTemp-PitchTemp);	
	
	
	  *RightSent=(int16_t)PID_Calc(&EndEffectorRight_PID,EndEffectorRight.speed,RightSet); 
		*LeftSent=(int16_t)PID_Calc(&EndEffectorLeft_PID,EndEffectorLeft.speed,LeftSet); 	
	
}


void BigRoll_DateProcess(int16_t ch0,int16_t *BigRollSent)
{

		/*deadline*/   
	
	Position_BigRoll+=(float)ch0/660.0f;

	if(Position_BigRoll>-Deadline_Roll)
		{
			Position_BigRoll=-Deadline_Roll;
		}
	if(Position_BigRoll<0)
		{
			Position_BigRoll=0;
		}			
	
		
		
			/*过零处理*/
		if(Position_BigRoll-BigRoll_Angle>660)
			BigRoll_Angle=BigRoll_Angle-1320;
		
		if(Position_BigRoll-BigRoll_Angle<-660)
			BigRoll_Angle=BigRoll_Angle+1320;		
     
			/*死区误差*/
		if(Position_BigRoll-BigRoll_Angle<8&&Position_BigRoll-BigRoll_Angle>-8)     //死区误差越大，矿量越大，
																																								//这个值电机微抖，但是机械臂不抖，硬度较高，矿量较小
				*BigRollSent=0;	
		else 	
		{
			float BigRollTemp=PID_Calc(&BigRollPosition_PID,BigRoll_Angle,Position_BigRoll);  
	
			*BigRollSent=(int16_t)PID_Calc(&BigRoll_PID,BigRoll.speed,-BigRollTemp);
		}
			
}
