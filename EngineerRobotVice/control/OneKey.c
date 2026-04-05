#include "OneKey.h"


uint8_t Controltemp=0,modetemp=0;

void OneKey_ModeControl(void)
{
		if(Bkey.OnOff==1&&SHIFTkey.state!=KEY_STATE_CONFIRM&&CTRLkey.state!=KEY_STATE_CONFIRM)
		{
			if(Controltemp==0)
				Controltemp=1;
		}
		
		if(Bkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM&&CTRLkey.state==KEY_STATE_CONFIRM)    //手动复位
		{
			modetemp=1;
		}			
		
		else if(Bkey.state==KEY_STATE_IDLE)
		{
			if(Controltemp==1)
			{
				if(ControlMode==RmoteControl)
					ControlMode=KeyMouse;
				else	
					ControlMode=RmoteControl;
				
				Controltemp=0;
			}
								
			if(modetemp)
			{
				if(ControlMode==Prepare)
					ControlMode=KeyMouse;
				else
					ControlMode=Prepare;	
				
				  modetemp=0;

			}

		}
}

void OneKey_ResetControl(void)
{
		if(Bkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM&&CTRLkey.state!=KEY_STATE_CONFIRM)    //一键复位
		{
			VisionState=VISION_DOWN;
			VisionYaw=1953;
			VisionPitch=1673;
			RiseUp=RISEUP_RESET;
		}
		
	  else if(RC_CtrlData.rc.s1==2)
		{
			VisionState=VISION_DOWN;
			VisionYaw=1953;
			VisionPitch=1673;
			RiseUp=RISEUP_RESET;
		}	
}

void OneKey_PoseControl(void)
{
	
		if( SHIFTkey.state==KEY_STATE_CONFIRM&&CTRLkey.state!=KEY_STATE_CONFIRM)
		{
			if(Zkey.state==KEY_STATE_CONFIRM)  
			{
				VisionState=VISION_DOWN;
				VisionYaw=1953;
				VisionPitch=1550;
				RiseUp=RISEUP_TOP;
			}
			else if(Xkey.state==KEY_STATE_CONFIRM)
			{
				VisionState=VISION_DOWN;
				VisionYaw=1953;
				VisionPitch=1550;
			}
			else if(Ckey.state==KEY_STATE_CONFIRM)
			{
				VisionState=VISION_DOWN;
				VisionYaw=1953;
				VisionPitch=1550;
				RiseUp=RISEUP_TOP;
			}	
		}
		
		else if(SHIFTkey.state!=KEY_STATE_CONFIRM&&ControlMode==KeyMouse&&CTRLkey.state!=KEY_STATE_CONFIRM)
		{
							
			if(Qkey.state==KEY_STATE_CONFIRM)
			{
				VisionState=VISION_DOWN;
				VisionYaw=1953;
				VisionPitch=1850;
				RiseUp=RISEUP_TOP;
			}
			else if(Ekey.state==KEY_STATE_CONFIRM)
			{
				VisionState=VISION_DOWN;
				VisionYaw=1953;
				VisionPitch=1850;
				RiseUp=RISEUP_TOP;
			}
							
		}

		else if(SHIFTkey.state!=KEY_STATE_CONFIRM&&ControlMode==KeyMouse&&CTRLkey.state==KEY_STATE_CONFIRM)
		{
							
//			if(Qkey.state==KEY_STATE_CONFIRM)
//			{				
//				VisionState=VISION_TOP;
//			}

//			if(Ekey.state==KEY_STATE_CONFIRM)
//			{
//				VisionYaw=1953;
//				VisionPitch=1673;
//				RiseUp=RISEUP_80;
//				VisionState=2;
//			}
			
		}		
		else if(SHIFTkey.state!=KEY_STATE_CONFIRM&&CTRLkey.state==KEY_STATE_CONFIRM)
		{
			if(Xkey.state==KEY_STATE_CONFIRM)
				RiseUp=RISEUP_TOP;
		}

}



void OneKey_Control(void)
{
	
	if(time.state==1)
	{
		OneKey_ModeControl();
		OneKey_ResetControl();
		OneKey_PoseControl();	
	}
	
	else
		
		ControlMode=RmoteControl;
}





