#include "control.h"

extern TIME time;


uint8_t ControlMode=RmoteControl;


void Total_Control(void)  //
{

	if(time.rc_state==0&&time.tr_state==1)
	{
		
		Keymouse_Transmission();

		ControlMode=KeyMouse;
						
//		KeyMouse_ChassisSend();
		
//		Chassis_Make(0);
		
		Key_GimbleSend();	

	}
	
	else
	{
		
			Keymouse_RC();			
	
			switch(ControlMode)
			{

				case KeyMouse:
//					Key_ChassisSend();
					Key_GimbleSend();	
//					Chassis_Make(2);

				break;
				
				case RmoteControl:
//					CAN_ChassisSend();
					CAN_GimbleSend();			
					SuckerControl();

				break;
				
				
				case Prepare:
//					CAN_ChassisSend();
					SuckerControl();
					CAN_PrepareGimbleSend();
				break;
					
					
				
			}
			
			
	}
	

		Keymouse();
	
	 MicroSwitch();

}


void Chassis_Total_Send(void)
{		
	
	if(time.rc_state==0&&time.tr_state==1)
	{
						
		KeyMouse_ChassisSend();
		
		Chassis_Make(0);
		
	}
		switch(ControlMode)
		{

			case KeyMouse:
				Key_ChassisSend();
				Chassis_Make(2);

			break;
			
			case RmoteControl:
				CAN_ChassisSend();

			break;
			
			case Prepare:
				CAN_ChassisSend();

			break;
								
		}
			
}


void timer_set(void)
{
	Timer_Proceice(ControlMode);
	
}


void VisionGimble_Send(void)
{
	
	switch(ControlMode)
	{
		
		case KeyMouse:
				Key_VisionGimbleSend();
		break;
		
		case RmoteControl:
				CAN_VisionGimble();	
		break;
		
		case Prepare:
							
			VisionState=VISION_PREPARE;

			CAN_PrepareVisionGimble();
		break;
			
		
	}


}	





