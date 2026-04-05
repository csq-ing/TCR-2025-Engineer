#include "Control.h"

 
int16_t RightSent=0,LeftSent=0,RollSent=0;
int16_t ExtendSent=0,LR_MoveSent=0;

float PitchSet=-314;
float YawSet=-318; 
 
extern TIME time;
extern KeyData  Bkey,SHIFTkey;

uint8_t	 ControlMode;
uint8_t  Controltemp=0;


void EndEffector_Send(void)
{
	
	if(time.state==1)
	{

		if(ControlMode==KeyMouse)
			
			KEY_EndEffector_Send(&RightSent,&LeftSent,&RollSent);
			
		else if(ControlMode==RmoteControl)
		
			RC_EndEffector_Send(&RightSent,&LeftSent,&RollSent);

		else if(ControlMode==Prepare) 
		
			RC_EndEffector_Send(&RightSent,&LeftSent,&RollSent);

//											1					2       
		CAN1_Send(0x200,RightSent,LeftSent,RollSent,0);
		
  }
	else
	
		CAN1_Send(0x200,0,0,0,0);		
			
		
}	


void LRE_Send(void)
{
	if(time.state==1)
	{		

		if(ControlMode==KeyMouse)
			
			KEY_LRE_Send(&ExtendSent,&LR_MoveSent);
			
		else if(ControlMode==RmoteControl)
			
			RC_LRE_Send(&ExtendSent,&LR_MoveSent);
		
		else if(ControlMode==Prepare) 
			
			RC_LRE_SendPrepare(&ExtendSent,&LR_MoveSent);

//						            5           6
		CAN1_Send(0x1ff,LR_MoveSent,ExtendSent,0,0);
		 }
		else
	
			CAN1_Send(0x1ff,0,0,0,0);		

}


void RobotArmSend(void)
{

	if(ControlMode==KeyMouse)
		
		KEY_RobotArm_Send(time.state,&PitchSet,&YawSet);
		
	else if(ControlMode==RmoteControl)
		
		RC_RobotArm_Send(time.state,&PitchSet,&YawSet);
		
	else if(ControlMode==Prepare) 
			
		RC_RobotArm_Send(time.state,&PitchSet,&YawSet);
	
}


void OneKey_Control(void)
{
	
	if(time.state==1)
	{

		if(Keymouse()==1)

			OneKey(ZKey); 

		else if(Keymouse()==2)

			OneKey(XKey);
		
		else if(Keymouse()==3)

			OneKey(CKey);
		
		else if(Keymouse()==4)

			OneKey(EKey); 

		else if(Keymouse()==5)

			OneKey(XCtrlkey);
		
		else if(Keymouse()==6)

			OneKey(QKey);
		
		else if(Keymouse()==7)

			OneKey(QCtrlKey);

		else if(Keymouse()==8)

			OneKey(ECtrlKey);
		
		else
			OneKey(0); 
				
		
	}
	
		RE_OnceKey(RC_CtrlData.rc.ps);	
		Factory_Reset(Bkey.state,SHIFTkey.state);

		CAN2_MotorAttentin();	
}
 




