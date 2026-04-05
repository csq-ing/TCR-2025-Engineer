#include "RemoteControl.h"


RC_Ctl_t  RC_CtrlData; 

//Ò£¿ØÆ÷½âÂë
void RemoteDataProcess(uint8_t *pData)
{
 if(pData == NULL)
 {
	return;
 }
		RC_CtrlData.rc.ch0 = (((int16_t)pData[0] | ((int16_t)pData[1] << 8)) & 0x07FF)-1024; 
		RC_CtrlData.rc.ch1 = ((((int16_t)pData[1] >> 3) | ((int16_t)pData[2] << 5)) & 0x07FF)-1024;
		RC_CtrlData.rc.ch2 = ((((int16_t)pData[2] >> 6) | ((int16_t)pData[3] << 2) |((int16_t)pData[4] << 10)) & 0x07FF)-1024;
		RC_CtrlData.rc.ch3 = ((((int16_t)pData[4] >> 1) | ((int16_t)pData[5]<<7)) & 0x07FF)-1024;

		RC_CtrlData.rc.s1 = ((pData[5] >> 4) & 0x000C) >> 2;
		RC_CtrlData.rc.s2 = ((pData[5] >> 4) & 0x0003);
		RC_CtrlData.mouse.x = ((int16_t)pData[6]) | ((int16_t)pData[7] << 8);
		RC_CtrlData.mouse.y = ((int16_t)pData[8]) | ((int16_t)pData[9] << 8);
		RC_CtrlData.mouse.z = ((int16_t)pData[10]) | ((int16_t)pData[11] << 8); 
		RC_CtrlData.mouse.press_l = pData[12];
		RC_CtrlData.mouse.press_r = pData[13];
		RC_CtrlData.key.v = ((int16_t)pData[14])|((int16_t)pData[15] << 8);
//    RC_CtrlData.rc.P=((int16_t)pData[16])|((int16_t)pData[17]<< 8)-1024; 

}

/*Ò£¿ØÆ÷ÔËËã*/




void RC_EndEffector_Send(int16_t *RightSent,int16_t *LeftSent,int16_t *RollSent)
{
	
	if(s5!=3||s8!=3)
	{	
		Set_Deadline(RightSent,LeftSent);	
		Set_Deadline_Roll(RollSent);
	}		
	
	else if((RC_CtrlData.rc.s1==1)&&RC_CtrlData.rc.s2==1)
	{
		Position_DateProcess(0,RC_CtrlData.rc.ch1,RightSent,LeftSent);	 
		BigRoll_DateProcess(RC_CtrlData.rc.ch0,RollSent);
	}		
	else 
	{	
		Position_DateProcess(0,0,RightSent,LeftSent);	 
		BigRoll_DateProcess(0,RollSent);
	}
	
}	

extern int8_t s4;

 void RC_LRE_Send(int16_t *ExtendSent,int16_t *LR_MoveSent)
{
	
		if(RC_CtrlData.rc.s2==3&&RC_CtrlData.rc.s1==1)
		{
			
			L_LimitSwitchPosition(((float)RC_CtrlData.rc.ch3/660.f),ExtendSent);			

//			L_LimitSwitch(-RC_CtrlData.rc.ch3*3,ExtendSent);
	//		L_LimitSwitch(-RC_CtrlData.rc.ch3/660,ExtendSent);
			if(RC_CtrlData.rc.ch2>50||RC_CtrlData.rc.ch2<-50)
				RE_LimitSwitch(RC_CtrlData.rc.ch2*10,LR_MoveSent);
			else
				RE_LimitSwitch(RC_CtrlData.rc.ch0*10,LR_MoveSent);
		}
		
		else
		{
			RE_LimitSwitch(0,LR_MoveSent);
			L_LimitSwitchPosition(0,ExtendSent);
		}
		
	
}	
 


 void RC_LRE_SendPrepare(int16_t *ExtendSent,int16_t *LR_MoveSent)
{
	
		if(RC_CtrlData.rc.s2==3&&RC_CtrlData.rc.s1==1)
		{
			
			L_LimitSwitch(((float)-RC_CtrlData.rc.ch3*3),ExtendSent);			

//			L_LimitSwitch(-RC_CtrlData.rc.ch3*3,ExtendSent);
	//		L_LimitSwitch(-RC_CtrlData.rc.ch3/660,ExtendSent);
			if(RC_CtrlData.rc.ch2>50||RC_CtrlData.rc.ch2<-50)
				RE_LimitSwitch(RC_CtrlData.rc.ch2*10,LR_MoveSent);
			else
				RE_LimitSwitch(RC_CtrlData.rc.ch0*10,LR_MoveSent);
		}
		
		else
		{
			RE_LimitSwitch(0,LR_MoveSent);
			L_LimitSwitch(0,ExtendSent);
		}
		
	
}	


void RC_RobotArm_Send(uint8_t state,float *PitchSet,float *YawSet)
{
	
	if(RC_CtrlData.rc.s2==1&&RC_CtrlData.rc.s1==1)
	{
		
		*PitchSet-=(float)RC_CtrlData.rc.ch3/1200;
		*YawSet-=(float)RC_CtrlData.rc.ch2/1200;	
			
		if(*YawSet>0)
			*YawSet=0;
		else if (*YawSet<-620)   //
			*YawSet=-620;
 
		
		if(*PitchSet<-314)        //
			*PitchSet=-314;
		else if (*PitchSet>0)      //0                                 
			*PitchSet=0;
	}   

	else if(RC_CtrlData.rc.s1==3&&RC_CtrlData.rc.s2==2)

		*PitchSet=0;
	
	else if(RC_CtrlData.rc.s1==3&&RC_CtrlData.rc.s2==3)

		*PitchSet=0;
				
	RobotArm_Send(state,*YawSet,*PitchSet);
		
}



