#include "Sucker.h"
//	
//extern int8_t RC_CtrlData.rc.s1,RC_CtrlData.rc.s2;
//extern int16_t rc_vw,RC_CtrlData.rc.ch0,RC_CtrlData.rc.ch1,RC_CtrlData.rc.ch2,RC_CtrlData.rc.P;
//extern uint8_t time.state;
//extern RC_Ctl_t  RC_CtrlData;


//int8_t S1=0,S2=0,S3=0,S4=0;
//void RCAirpumpTurn_Update(void)
//{

//	if(RC_CtrlData.rc.P&1)
//		Sucker1Up
//	else
//		Sucker1Dowm
//	
//	if(RC_CtrlData.rc.P&1<<1)
//		Sucker2Up
//	else
//		Sucker2Dowm
//	
//	if(RC_CtrlData.rc.P&1<<2)
//		Sucker3Up
//	else
//		Sucker3Dowm
//		
//		
////	if(time.state!=0)
////	{
////		if(RC_CtrlData.rc.s1==3)
////		{
////			S3=0;		
////			S4=0;		
////			if(RC_CtrlData.rc.P==2)
////				S1++;
////			else if(RC_CtrlData.rc.P==1)
////				S1--;
////			else
////				S1=0;
////			
////			if(S1>30)	
////			{	
////				S1=0;			
////				S2++;
////			if(S2>1)
////				S2=1;
////			}
////			if(S1<-30)
////			{
////				S1=0;
////				S2--;
////			if(S2<-1)
////				S2=-1;
////			}
////		switch(S2)
////		{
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
////	//		case 0:
////	//		Sucker1Up
////	//		Sucker2Dowm
////	//		Sucker3Dowm
////	//		break;
////	//		case 1:
////	//		Sucker1Dowm
////	//		Sucker2Up
////	//		Sucker3Dowm
////	//		break;
////	//		case -1:
////	//		Sucker1Dowm
////	//		Sucker2Dowm
////	//		Sucker3Up
////	//		break;		
////		}
////	}
////	else if(RC_CtrlData.rc.s1==2)
////		{
////			S1=0;
////			S2=0;
////			if(RC_CtrlData.rc.P>30)
////				S3++;
////			if(RC_CtrlData.rc.P<-30)
////				S3--;
////			else
////				S1=0;
////			
////			
////			if(S3>50)	
////			{	
////				S3=0;			
////				S4++;
////			if(S4>1)
////				S4=1;
////			}
////			if(S3<-50)
////			{
////				S3=0;
////				S4--;
////			if(S4<-2)
////				S4=-2;
////			}
////		switch(S4)
////		{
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
////	//		case 0:
////	//		Sucker1Up
////	//		Sucker2Up
////	//		Sucker3Up
////			
////	//		case 1:
////	//		Sucker1Up
////	//		Sucker2Up
////	//		Sucker3Dowm
////	//		break;		
////	//		case -1:
////	//		Sucker1Dowm
////	//		Sucker2Up
////	//		Sucker3Up
////	//		break;
////	//		case -2:
////	//		Sucker1Up
////	//		Sucker2Dowm
////	//		Sucker3Up
////	//		break;					
////		}
////		}
////		else
////		{
////			S1=0;
////			S2=0;
////			S3=0;		
////			S4=0;		

////			Sucker1Dowm
////			Sucker2Dowm
////			Sucker3Dowm				
////		}
////	}
////else
////	{ 
////		S1=0;
////    S2=0;
////    S3=0;		
////    S4=0;		

////		Sucker1Dowm
////		Sucker2Dowm
////		Sucker3Dowm				
////	}
////	
//	
//}






