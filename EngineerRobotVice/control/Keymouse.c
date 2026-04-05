 #include "Keymouse.h"
 
 int8_t i=1,n=1;
 int8_t key_up[2]={1,1}; 
 int16_t x=0,y1=0,w=0;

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
 bool debounce_key(KeyData *key,uint8_t now_state)
 {	
	switch (key->state) 
	 {
		case KEY_STATE_IDLE:
			
				key->OnOff=0;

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

				if(key->timestamp>Time)
				 
					key->OnOff=1;
					
				else

					key->OnOff=0;
				
				key->timestamp=0;
				
				if(now_state==1)
					return true;
				else
				
					key->state=KEY_STATE_IDLE;
				
				break;
					
	  }

    return false;  // 按键状态未变化
}


KeyData  SHIFTkey={KEY_STATE_IDLE,0},CTRLkey={KEY_STATE_IDLE,0};
KeyData  Zkey={KEY_STATE_IDLE,0},Xkey={KEY_STATE_IDLE,0},Ckey={KEY_STATE_IDLE,0};
KeyData  Wkey={KEY_STATE_IDLE,0},Akey={KEY_STATE_IDLE,0},Skey={KEY_STATE_IDLE,0},Dkey={KEY_STATE_IDLE,0};
KeyData  Rkey={KEY_STATE_IDLE,0},Fkey={KEY_STATE_IDLE,0};
KeyData  Bkey={KEY_STATE_IDLE,0};
KeyData  Gkey={KEY_STATE_IDLE,0},Vkey={KEY_STATE_IDLE,0},Qkey={KEY_STATE_IDLE,0},Ekey={KEY_STATE_IDLE,0};

uint8_t Ztemp=0,Xtemp=0,Ctemp=0;
void Keymouse_RC(void)
{
	kb.key_code=RC_CtrlData.key.v;	
}

void Keymouse_Transmission(void)
{
	kb.key_code=Transmission.key.v;
}

void Keymouse(void)
{

		debounce_key(&SHIFTkey,kb.bit.SHIFT);
		debounce_key(&CTRLkey,kb.bit.CTRL);

		
		debounce_key(&Zkey,kb.bit.Z);
		debounce_key(&Xkey,kb.bit.X);
		debounce_key(&Ckey,kb.bit.C);
	
		debounce_key(&Wkey,kb.bit.W);
		debounce_key(&Akey,kb.bit.A);
		debounce_key(&Skey,kb.bit.S);
		debounce_key(&Dkey,kb.bit.D);

		debounce_key(&Rkey,kb.bit.R);
		debounce_key(&Fkey,kb.bit.F);
		
		debounce_key(&Bkey,kb.bit.B);
		
		debounce_key(&Gkey,kb.bit.G);
		debounce_key(&Vkey,kb.bit.V);
		
		debounce_key(&Qkey,kb.bit.Q);
		debounce_key(&Ekey,kb.bit.E);

	
		if(Zkey.OnOff==1&&SHIFTkey.state!=KEY_STATE_CONFIRM&&CTRLkey.state!=KEY_STATE_CONFIRM)
		{
			if(Ztemp==0)
			Ztemp=1;
			else
			Ztemp=0;
		}
	
		if(Ztemp==1)
			Sucker1Up;
		else	
			Sucker1Dowm;
		
			
		if(Xkey.OnOff==1&&SHIFTkey.state!=KEY_STATE_CONFIRM&&CTRLkey.state!=KEY_STATE_CONFIRM)
		{
			if(Xtemp==0)
			Xtemp=1;
			else
			Xtemp=0;
		}
		
		if(Xtemp==1)
			Sucker2Up;
		else	
			Sucker2Dowm;
		
		
		if(Ckey.OnOff==1&&SHIFTkey.state!=KEY_STATE_CONFIRM&&CTRLkey.state!=KEY_STATE_CONFIRM)
		{
			if(Ctemp==0)
			Ctemp=1;
			else
			Ctemp=0;
		}
		
		if(Ctemp==1)
			Sucker3Up;
		else	
			Sucker3Dowm;

}


int16_t DataBuff(int16_t * data,int8_t state,uint8_t Mode)
{
	uint8_t i=0;
	switch(Mode)
	{
		
		case Chassis:
				i=1;
			break;
		
		case  Gimble:
				i=2;
			break;
		
		default:
			i=0;
		break;
			
   }
	
	 
	 if(state==2&&SHIFTkey.state!=KEY_STATE_CONFIRM)
	 {
			
			*data=*data+i;
			if(*data>660)
				*data=660;
			
		}
		else
			*data=0;
			
	 return *data;

}


extern TIME time;
int8_t MultipleTemp=10;
uint8_t Mtemp=0;

void Key_ChassisSend(void)
{
	
	if(SHIFTkey.state==KEY_STATE_IDLE&&Qkey.state==KEY_STATE_IDLE&&MultipleTemp==10)
	{
		if(Mtemp==1)
			MultipleTemp=5;
	}	
	else if(SHIFTkey.state==KEY_STATE_IDLE&&Qkey.state==KEY_STATE_IDLE&&MultipleTemp==5)
	{
		if(Mtemp==2)
			MultipleTemp=10;
	}	
	else if(SHIFTkey.state==KEY_STATE_CONFIRM&&Qkey.state==KEY_STATE_CONFIRM&&MultipleTemp==5)
		Mtemp=2;
	
	else if(SHIFTkey.state==KEY_STATE_CONFIRM&&Qkey.state==KEY_STATE_CONFIRM&&MultipleTemp==10)
		Mtemp=1;
		
	MotorDataProcess(time.state,x,y1,w,0,MultipleTemp);
}

void Chassis_Make(uint8_t mode)
{
	switch(mode)
	{
		case 0:
			
			if(Transmission.mouse.press_l==0&&Transmission.mouse.press_r==0)
			
				w=Transmission.mouse.x;
			
			else

				w=0;
			
				y1=DataBuff(&Wkey.Data,Wkey.state,Chassis)-DataBuff(&Skey.Data,Skey.state,Chassis); 
				x=-DataBuff(&Akey.Data,Akey.state,Chassis)+DataBuff(&Dkey.Data,Dkey.state,Chassis); 			
			
		break;

		case 1:
	
				y1=DataBuff(&Wkey.Data,Wkey.state,Chassis)-DataBuff(&Skey.Data,Skey.state,Chassis); 
				x=-DataBuff(&Akey.Data,Akey.state,Chassis)+DataBuff(&Dkey.Data,Dkey.state,Chassis); 
				w=-DataBuff(&Qkey.Data,Qkey.state,Chassis)+DataBuff(&Ekey.Data,Ekey.state,Chassis);
			
		break;
			
		case 2:
			
			if(RC_CtrlData.mouse.press_l==0&&RC_CtrlData.mouse.press_r==0)
				
				w=RC_CtrlData.mouse.x;
			
			else

				w=0;
			
			  y1=DataBuff(&Wkey.Data,Wkey.state,Chassis)-DataBuff(&Skey.Data,Skey.state,Chassis); 
				x=-DataBuff(&Akey.Data,Akey.state,Chassis)+DataBuff(&Dkey.Data,Dkey.state,Chassis); 
				
			
		break;			

			
	}
}

void KeyMouse_ChassisSend(void)
{

	
	if(SHIFTkey.state==KEY_STATE_IDLE&&Qkey.state==KEY_STATE_IDLE&&MultipleTemp==10)
	{
		if(Mtemp==1)
			MultipleTemp=5;
	}	
	else if(SHIFTkey.state==KEY_STATE_IDLE&&Qkey.state==KEY_STATE_IDLE&&MultipleTemp==5)
	{
		if(Mtemp==2)
			MultipleTemp=10;
	}	
	else if(SHIFTkey.state==KEY_STATE_CONFIRM&&Qkey.state==KEY_STATE_CONFIRM&&MultipleTemp==5)
		Mtemp=2;
	
	else if(SHIFTkey.state==KEY_STATE_CONFIRM&&Qkey.state==KEY_STATE_CONFIRM&&MultipleTemp==10)
		Mtemp=1;
	
	MotorDataProcess(time.state,x,y1,w,0,MultipleTemp);

}


int16_t lift=0;
void Key_GimbleSend(void)
{
//  if(Rkey.state==KEY_STATE_CONFIRM||Fkey.state==KEY_STATE_CONFIRM)	
//	{
		lift=DataBuff(&Rkey.Data,Rkey.state,Gimble)-DataBuff(&Fkey.Data,Fkey.state,Gimble); 	
		DataProcess_GimbleLifting(lift,3,time.state);
//	}
//	else
//		DataProcess_GimbleLifting(0,3,time.state);

}



extern float VisionYaw,VisionPitch,VisionLift;
int16_t  LiftSet=0;
void Key_VisionGimbleSend(void)
{

	if(Wkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM)
		VisionPitch++;
	
	if(Skey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM)
		VisionPitch--;

	if(Akey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM)
		VisionYaw++;
	
	if(Dkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM)
		VisionYaw--;
	
	if(VisionYaw>2500)
		VisionYaw=2500;
	if(VisionYaw<500)
		VisionYaw=500;
	
	if(VisionPitch>1900)
		VisionPitch=1900;
	if(VisionPitch<1500)
		VisionPitch=1500;
	
	if(Bkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM)
	{
		VisionYaw=1068;
		VisionPitch=1673;
		VisionLift=0;
	}
	
	if(Gkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM)
		LiftSet=1;
	
	else if(Vkey.state==KEY_STATE_CONFIRM&&SHIFTkey.state==KEY_STATE_CONFIRM)
		LiftSet=-1;
	
	else
		LiftSet=0;

	
	Servo_PitchYaw((uint16_t)VisionYaw,(uint16_t)VisionPitch);
	
	VisionGimble_LiftSend(LiftSet);
}



