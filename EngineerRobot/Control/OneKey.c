#include "OneKey.h"

extern float YawSet;
extern float PitchSet;


extern float LR_MoveSet;

extern float Position_Pich,Deadline_Pitch,Position_BigRoll;

extern int8_t s4,Etemp;

extern float Extend,Deadline_Roll;

extern uint8_t s6;
int8_t s7=0;
void OneKey(uint8_t key)
{
	 
	switch(key)
	{
		case ZKey:
			s7=1;
			s4=2;
			s6=Left;			
			break;
		
		case XKey:
			s7=2;
			break;
		
		case CKey:
			s7=3;
			s4=2;
			s6= Right;

			break;
		
		case  EKey:
			s7=4;
			s4=2;
			s6= Right;
		
			break;

		case XCtrlkey :
			s7=5;
			break;
		
		case QKey:
			s7=6;
			s4=2;			
			s6=Left;	
			break;
		
//		case QCtrlKey:
//			s7=7;
//			break;

//		case ECtrlKey:
//			s7=8;
//			break;		
	}
	
	if(s7==1&&s4==1&&s6!=Left)
	{
		YawSet=0;	
		PitchSet=0;
		Position_BigRoll=148.7;
    Position_Pich=Deadline_Pitch*0.21;	
		s7=0;		
	}
	
	if(s7==2&&s4==1)
	{
		YawSet=-480;	
		PitchSet=0;
    Position_Pich=Deadline_Pitch*0.23;	
		Position_BigRoll=180;
		s7=0;		 
	}
	
	if(s7==3&&s4==1&&s6!=Right)
	{
		YawSet=-610;	
		PitchSet=0;
		    
		Position_Pich=Deadline_Pitch*0.22;	
		Position_BigRoll=160;
		s7=0;		 
	}
	
	if(s7==4&&s4==1&&s6!=Left )
	{
		YawSet=-300;	
		PitchSet= -200;
    Position_Pich=Deadline_Pitch;	
		Position_BigRoll=-Deadline_Roll;
		s7=0;				
	}
	
	if(s7==5)
	{
		YawSet=-320;	
		PitchSet=-130;
    Position_Pich=Deadline_Pitch*0.45f;	
		Position_BigRoll=160;
		s7=0;		
	}	
	
	if(s7==6&&s4==1&&s6!=Right)
	{				
		YawSet=-300;	
		PitchSet= -200;
    Position_Pich=Deadline_Pitch;	
		Position_BigRoll=540;
		s7=0;	
	}

//	if(s7==7)
//	{
//		YawSet=-297.4;	
//    Position_Pich=Deadline_Pitch*0.65f;	
//		s7=0;  		
//	}

//	if(s7==8)
//	{
//		YawSet=-297.4;	
//    Position_Pich=Deadline_Pitch*0.596f;	
//		s7=0;  		
//	}	
}

extern uint8_t Once1;

void Factory_Reset(uint8_t Bkey_state,uint8_t SHIFTKey_state)
{
	
	if(Bkey_state==2&&SHIFTKey_state==2)
	{
		
		s8=0;
		s4=0;
		s5=0;
		
		YawSet=-318;	
		PitchSet=-314;

    Position_Pich=132;
		Position_BigRoll=160;		

		s6=Left;
		Extend=0;
		Etemp=0;
		Once1=1;
		
	}
	
	else if(RC_CtrlData.rc.s1==2)
	{
			
		s8=0;
		s4=0;
		s5=0;
		
		YawSet=-318;	
		PitchSet=-314;

    Position_Pich=132;
		Position_BigRoll=160;		

		s6=Left;
		Extend=0;
		Etemp=0;
		Once1=1;
		Once1=1;
	}
	
	
}

extern MOTOR LR_Move;

int8_t LRtemp=0;

void RE_OnceKey(uint8_t state)
{
		  
	 if((LR_Move.current>3000&&LR_Move.speed<=50))
		 
			LRtemp++;
			 
	 
	 else if((LR_Move.current<-3000&&LR_Move.speed>=-50))
		 
			LRtemp--;
	 
	 else
		 
			LRtemp=0;
		 
	 if(LRtemp>50||(((state&1)||(state>>1&1))&&s6!=Left))	
 		{	 
			s6=RightLimit;
			LRtemp=0;
		}

	 else if(LRtemp<-50||(((state>>2&1)||(state>>3&1))&&s6!=Right))	
		{	 
			s6=LeftLimit;
			LRtemp=0;
		}		
//	 else if(s6!=Right&&s6!=Left)
//		 
//		 s6=Normal;
	 	 
}


void CAN2_MotorAttentin(void)
{
	
	uint8_t data=0;
	if((EndEffectorRight.current>2000||EndEffectorRight.current<-2000)&&(EndEffectorRight.speed==0))
		data=1;
	else
		data=0;

	if((EndEffectorLeft.current>2000||EndEffectorLeft.current<-2000)&&(EndEffectorLeft.speed==0))
		data|=(1<<1);
	else
		data&=~(1<<1);

	if((LR_Move.current>2000||LR_Move.current<-2000)&&(EndEffectorRight.speed==0))
		data|=(1<<2);
	else
		data&=~(1<<2);

	if((Exten.current>2000||Exten.current<-2000)&&(Exten.speed==0))
		data|=(1<<3);
	else
		data&=~(1<<3);	

//   CAN2_Send(0x06,data,0,0,0);	
	
}







