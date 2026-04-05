#include "BSP_GPIO.h"
//	
//extern int8_t rc_s1,rc_s2;
//extern int16_t rc_vw,rc_vx,rc_vy,rc_yaw,rc_P;
//extern uint8_t state;

//int8_t S1=0,S2=0,S3=0,S4=0;
//void AirpumpTurn_Update(void)
//{
//	if(state!=0)
//	{
//		if(rc_s1==3)
//		{
//			S3=0;		
//			S4=0;		
//			if(rc_P==2)
//				S1++;
//			else if(rc_P==1)
//				S1--;
//			else
//				S1=0;
//			
//			if(S1>30)	
//			{	
//				S1=0;			
//				S2++;
//			if(S2>1)
//				S2=1;
//			}
//			if(S1<-30)
//			{
//				S1=0;
//				S2--;
//			if(S2<-1)
//				S2=-1;
//			}
//		switch(S2)
//		{
////			case 0:
////			Sucker1Up
////			Sucker2Dowm
////			Sucker3Dowm
////			break;		
////			case 1:
////			Sucker1Dowm
////			Sucker2Dowm
////			Sucker3Up
////			break;
////			case -1:
////			Sucker1Up
////			Sucker2Dowm
////			Sucker3Dowm 
////			break;		
//		}
//	}
//	else if(rc_s1==2)
//		{
//			S1=0;
//			S2=0;
//			if(rc_P>30)
//				S3++;
//			if(rc_P<-30)
//				S3--;
//			else
//				S1=0;
//			
//			
//			if(S3>50)	
//			{	
//				S3=0;			
//				S4++;
//			if(S4>1)
//				S4=1;
//			}
//			if(S3<-50)
//			{
//				S3=0;
//				S4--;
//			if(S4<-2)
//				S4=-2;
//			}
//		switch(S4)
//		{
////			case 0:
////			Sucker1Up
////			Sucker2Dowm
////			Sucker3Up
////			break;	
////			case 1:
////			Sucker1Up
////			Sucker2Dowm
////			Sucker3Up 
////			break;		
////			case -1:
////			Sucker1Up
////			Sucker2Dowm
////			Sucker3Up
////			break;
////			case -2:
////			Sucker1Up
////			Sucker2Dowm
////			Sucker3Up
////			break;	
//		}
//		}
//		else
//		{
//			S1=0;
//			S2=0;
//			S3=0;		
//			S4=0;		

////			Sucker1Dowm
////			Sucker2Dowm
////			Sucker3Dowm				
//		}
//	}
//else
//	{ 
//		S1=0;
//    S2=0;
//    S3=0;		
//    S4=0;		

////		Sucker1Dowm
////		Sucker2Dowm
////		Sucker3Dowm				
//	}
//	
//	
//}






