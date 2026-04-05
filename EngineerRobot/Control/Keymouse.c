 #include "Keymouse.h"
 
 int8_t i=1,n=1;
 int8_t key_up[2]={1,1}; 
 
union {
uint16_t key_code;
struct
{
	uint16_t W : 1;
	uint16_t S : 1;
	uint16_t A : 1;
	uint16_t D : 1;
	uint16_t SHIFT : 1;
	uint16_t CTRL : 1;
	uint16_t Q : 1;
	uint16_t E : 1;
	uint16_t R : 1;
	uint16_t F : 1;
	uint16_t G : 1;
	uint16_t Z : 1;
	uint16_t X : 1;
	uint16_t C : 1;

	uint16_t V : 1;
	uint16_t B : 1;
} bit;
} kb; 
	

/*键鼠防抖动处理*/
 bool Debounce_Key(KeyData *key,uint8_t now_state)
 {	
	switch (key->state) 
	 {
		case KEY_STATE_IDLE:
			if(now_state==1)
				key->state=KEY_STATE_DEBOUNCE;
		break;
		case KEY_STATE_DEBOUNCE:
			if(now_state!=1)
				key->state=KEY_STATE_IDLE;
			else
			key->timestamp=key->timestamp+1;
			if(key->timestamp>Time)
				key->state=KEY_STATE_CONFIRM;
		break;
		case KEY_STATE_CONFIRM:
			if(key->Long==KEY_SHORT)
			{
				key->state=KEY_STATE_IDLE;
				key->timestamp=0;
				return true;
			}
			else  if(key->Long==KEY_LONG)
			{
				if(now_state==1)
					return true;
				else
				{
					key->state=KEY_STATE_IDLE;
					key->timestamp=0;
					break;					
				}
			}
		
	  }

    return false;  // 按键状态未变化
}

KeyData  Ekey={KEY_LONG,KEY_STATE_IDLE,0},Qkey={KEY_LONG,KEY_STATE_IDLE,0},SHIFTkey={KEY_LONG,KEY_STATE_IDLE,0};
KeyData  Bkey={KEY_LONG,KEY_STATE_IDLE,0},Lmouse={KEY_LONG,KEY_STATE_IDLE,0},Rmouse={KEY_LONG,KEY_STATE_IDLE,0};
KeyData  Gkey={KEY_LONG,KEY_STATE_IDLE,0},Vkey={KEY_LONG,KEY_STATE_IDLE,0},Zkey={KEY_LONG,KEY_STATE_IDLE,0},Xkey={KEY_LONG,KEY_STATE_IDLE,0};
KeyData  Ckey={KEY_LONG,KEY_STATE_IDLE,0},Ctrlkey={KEY_LONG,KEY_STATE_IDLE,0};


uint8_t Keymouse(void)
{

	kb.key_code=RC_CtrlData.key.v;
	
	Debounce_Key(&Ekey,kb.bit.E);
	Debounce_Key(&Qkey,kb.bit.Q);
	
	Debounce_Key(&SHIFTkey,kb.bit.SHIFT);
	Debounce_Key(&Bkey,kb.bit.B);
	
	Debounce_Key(&Lmouse,RC_CtrlData.mouse.press_l); 
	Debounce_Key(&Rmouse,RC_CtrlData.mouse.press_r);
	
	Debounce_Key(&Gkey,kb.bit.G);
	Debounce_Key(&Vkey,kb.bit.V);
	
	Debounce_Key(&Zkey,kb.bit.Z);
	Debounce_Key(&Xkey,kb.bit.X);
	Debounce_Key(&Ckey,kb.bit.C);

	Debounce_Key(&Ctrlkey,kb.bit.CTRL);


	if(Ekey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM&&Ctrlkey.state!=KEY_STATE_CONFIRM)
		return 4;
		
	else if(Qkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM&&Ctrlkey.state!=KEY_STATE_CONFIRM)
		return 6;
	
	else if(Zkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM&&Ctrlkey.state!=KEY_STATE_CONFIRM)
		return 1;
	
	else if(Xkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM&&Ctrlkey.state!=KEY_STATE_CONFIRM)
		return 2;
	
	else if(Ckey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM&&Ctrlkey.state!=KEY_STATE_CONFIRM)
		return 3;

	else if(Xkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM&&Ctrlkey.state==KEY_STATE_CONFIRM)
		return 5;	
	
	else if(Qkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM&&Ctrlkey.state==KEY_STATE_CONFIRM)
		return 7;	
	
	else if(Ekey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM&&Ctrlkey.state==KEY_STATE_CONFIRM)
		return 8;	
		
	else 
		return 0;
	

}


void KEY_EndEffector_Send(int16_t *RightSent,int16_t *LeftSent,int16_t *RollSent)
{ 
	
	if(s5!=3||s8!=3)
	{	
		Set_Deadline(RightSent,LeftSent);	
		Set_Deadline_Roll(RollSent);
	}		
	
	else  if(Lmouse.state==KEY_STATE_CONFIRM)		
	{		
		Position_DateProcess(0 ,RC_CtrlData.mouse.y*2,RightSent,LeftSent);	 
		BigRoll_DateProcess(-RC_CtrlData.mouse.x*2,RollSent);
	}
	
	else  if(Rmouse.state==KEY_STATE_CONFIRM)		
	{		
		Position_DateProcess(RC_CtrlData.mouse.z ,0,RightSent,LeftSent);	 
		BigRoll_DateProcess(0,RollSent);
	}	
	
	else 
	{	
		Position_DateProcess(0,0,RightSent,LeftSent);	
		BigRoll_DateProcess(0,RollSent);
	}
	
}	

 void KEY_LRE_Send(int16_t *ExtendSent,int16_t *LR_MoveSent)
{ 
	
	if(Gkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM)
	
		L_LimitSwitchPosition(1,ExtendSent);
	
	else if(Vkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM)
																																										
		L_LimitSwitchPosition(-1,ExtendSent);
	
	else
		
		L_LimitSwitchPosition(0,ExtendSent);
	
		
	if(Zkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM&&Ctrlkey.state==KEY_STATE_CONFIRM)

		RE_LimitSwitch(-5500,LR_MoveSent);

	else if(Ckey.state==KEY_STATE_CONFIRM&&SHIFTkey.state!=KEY_STATE_CONFIRM&&Ctrlkey.state==KEY_STATE_CONFIRM)

		RE_LimitSwitch(5500,LR_MoveSent);
	
	else
	
		RE_LimitSwitch(0,LR_MoveSent);
			
}	


void KEY_RobotArm_Send(uint8_t state,float *PitchSet,float *YawSet)
{
	
	if(Rmouse.state==KEY_STATE_CONFIRM)
	{
		*PitchSet-=(float)RC_CtrlData.mouse.y/1000;
		*YawSet-=(float)RC_CtrlData.mouse.x/1000;	
			
		if(*YawSet>0)
			*YawSet=0;
		else if (*YawSet<-620)   //
			*YawSet=-620;
 
		
		if(*PitchSet<-314)        //
			*PitchSet=-314;
		else if (*PitchSet>0)      //0                                 
			*PitchSet=0;
	}
				
	RobotArm_Send(state,*YawSet,*PitchSet);
		
}


