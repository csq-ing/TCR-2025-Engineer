#include "BSP_GPIO.h"

extern RC_Ctl_t  RC_CtrlData;
uint8_t MicroSwitchTemp[4]={0};

void MicroSwitch(void)
{
	
	if(MicroSwitch1==0)
	{
		 MicroSwitchTemp[0]++;
		if( MicroSwitchTemp[0]>=30)
		{
			RC_CtrlData.rc.ps|=1;
			MicroSwitchTemp[0]=30;
		}
	}
	
	else
	{
		 MicroSwitchTemp[0]=0;
		 RC_CtrlData.rc.ps&=~1;
	}	
		
	
	if(MicroSwitch2==0)
	{
		 MicroSwitchTemp[1]++;
		if( MicroSwitchTemp[1]>=30)
		{
			RC_CtrlData.rc.ps|=(1<<1);
			MicroSwitchTemp[1]=30;
		}
	}
		
	else
	{
		MicroSwitchTemp[1]=0;
		RC_CtrlData.rc.ps&=~(1<<1);
	}			
			
	
//	if(MicroSwitch3==0)
//	{
//		 MicroSwitchTemp[2]++;
//		if( MicroSwitchTemp[2]>=30)
//		{
//			RC_CtrlData.rc.ps|=(1<<2);
//			MicroSwitchTemp[2]=30;
//		}
//	}
//				
//	else
//	{
//		MicroSwitchTemp[2]=0;
//		RC_CtrlData.rc.ps&=~(1<<2);
//	}																							  
//	
	
//	if(MicroSwitch4==0)
//	{
//		 MicroSwitchTemp[3]++;
//		if( MicroSwitchTemp[3]>=30)
//		{
//			RC_CtrlData.rc.ps|=(1<<3);
//			MicroSwitchTemp[3]=30;
//		}
//	}	
//	
//	else
//	{
//		MicroSwitchTemp[3]=0;
//		RC_CtrlData.rc.ps&=~(1<<3);
//	}			
//			
}	

void SuckerControl(void)
{
	
	if(RC_CtrlData.rc.P>50)
	{
		Sucker1Up;
		Sucker2Up;
		Sucker3Up;
	}
	
	if(RC_CtrlData.rc.P<-50)
	{
		Sucker1Dowm;
		Sucker2Dowm;
		Sucker3Dowm;
	}
			
}






