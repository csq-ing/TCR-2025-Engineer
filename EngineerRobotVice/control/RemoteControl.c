#include "RemoteControl.h"


RC_Ctl_t  RC_CtrlData;
TIME time;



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
		RC_CtrlData.key.v = ((int16_t)pData[14])| ((int16_t)pData[15] << 8);
		RC_CtrlData.rc.P=(((int16_t)pData[16] | ((int16_t)pData[17] << 8)) & 0x07FF)-1024; 
//    RC_CtrlData.rc.P=((int16_t)pData[16])|((int16_t)pData[17]<< 8)-1024; 
 
 
		if(-50<RC_CtrlData.rc.ch0&&50>RC_CtrlData.rc.ch0)
		RC_CtrlData.rc.ch0=0;
		if(-50<RC_CtrlData.rc.ch1&&50>RC_CtrlData.rc.ch1)
		RC_CtrlData.rc.ch1=0;
		if(-50<RC_CtrlData.rc.ch2&&50>RC_CtrlData.rc.ch2)
		RC_CtrlData.rc.ch2=0;
		if(-50<RC_CtrlData.rc.ch3&&50>RC_CtrlData.rc.ch3)
		RC_CtrlData.rc.ch3=0;	
		
		if(-50<RC_CtrlData.mouse.x&&50>RC_CtrlData.mouse.x)
		RC_CtrlData.mouse.x=0;
		if(-50<RC_CtrlData.mouse.y&&50>RC_CtrlData.mouse.y)
		 RC_CtrlData.mouse.y=0;
		if(-50<RC_CtrlData.mouse.z&&50>RC_CtrlData.mouse.z)
		RC_CtrlData.mouse.z=0;

//		if(-5<RC_CtrlData.mouse.x&&5>RC_CtrlData.mouse.x)
//		RC_CtrlData.mouse.x=0;	
	
//		if(RC_CtrlData.rc.P>-20&&RC_CtrlData.rc.P<20)
//			RC_CtrlData.rc.ps=0;
//		else if(RC_CtrlData.rc.P>1000)
//			RC_CtrlData.rc.ps=1;
//		else if(RC_CtrlData.rc.P<700)
//			RC_CtrlData.rc.ps=2;
}


/*Ò£¿ØÆ÷ÔËËã*/


// union {
//    uint16_t key_code;
//    struct
//    {
//      uint16_t W : 1;
//      uint16_t S : 1;
//      uint16_t A : 1;
//      uint16_t D : 1;
//			uint16_t SHIFT : 1;
//      uint16_t CTRL : 1;
//			uint16_t Q : 1;
//			uint16_t E : 1;
//      uint16_t R : 1;
//      uint16_t F : 1;
//      uint16_t G : 1;
//      uint16_t Z : 1;
//      uint16_t X : 1;
//      uint16_t C : 1;
//      uint16_t V : 1;
//      uint16_t B : 1;
//    } bit;
//  } kb;

// void remote_contra(uint8_t mode)
//{
//  MotorDataProcess(1);
//	if(mode==0)
//	{		
//  switch(RC_CtrlData.rc.s1)
//	{
//		case 1:	
//		break;
//		case 2:	
//		break;
//		case 3:			
//		break;
//		default :
//		break;		
//	}			
// switch(RC_CtrlData.rc.s2)
//	{
//		case 1:	
//		break;
//		case 2:	
//	  MotorDataProcess(0);
//		break;
//		case 3:			
//		break;
//		default :
//		break;		
//   }		
//	}
//  else if(mode==1)
//{
//	kb.key_code=RC_CtrlData.key.v;
//	if(RC_CtrlData.mouse.press_l==1)
//	{
//	
//	}
//		 if(key_up[0]&&kb.bit.SHIFT)
//	 {
//		key_up[0]=0; 
//		i++;
//	 }
//	 if(!kb.bit.SHIFT)
//	 {
//		 key_up[0]=1;
//	 }
//	 	if(key_up[1]&&kb.bit.CTRL)
//	 {
//		key_up[1]=0; 
//		n++;
//	 }
//	 if(!kb.bit.CTRL)
//	 {
//		 key_up[1]=1;
//	 }
//	if(i%2==0)
//	{
//   n=1;		
//	}
//	if(n%2==0)
//	{
//   i=1;		
//	}

//}
//}


void CAN_ChassisSend(void)
{
	if(RC_CtrlData.rc.s1==1&&RC_CtrlData.rc.s2==2)
	MotorDataProcess(time.state,RC_CtrlData.rc.ch2,RC_CtrlData.rc.ch3,RC_CtrlData.rc.ch0,RC_CtrlData.rc.ch1,10);
	
	else if(RC_CtrlData.rc.s1==3&&RC_CtrlData.rc.s2==2)   //µÍËÙ×ÔÐý

	MotorDataProcess(time.state,RC_CtrlData.rc.ch2,RC_CtrlData.rc.ch3,200,RC_CtrlData.rc.ch1,10);
	
	else if(RC_CtrlData.rc.s1==3&&RC_CtrlData.rc.s2==3)  //¸ßËÙ×ÔÐý

	MotorDataProcess(time.state,RC_CtrlData.rc.ch2,RC_CtrlData.rc.ch3,300,RC_CtrlData.rc.ch1,10);

	else
		
	MotorDataProcess(time.state,0,0,0,0,10);
		

}	


void CAN_GimbleSend(void)
{
//	PositionProcess();
	if(RC_CtrlData.rc.s1==1)
	DataProcess_GimbleLifting(RC_CtrlData.rc.ch1,RC_CtrlData.rc.s2,time.state);
	else
	DataProcess_GimbleLifting(0,0,time.state);		

}

void CAN_PrepareGimbleSend(void)
{
//	PositionProcess();
	if(RC_CtrlData.rc.s1==1)
	DataProcess_GimbleLifting_Prepare(RC_CtrlData.rc.ch1,RC_CtrlData.rc.s2,time.state);
	
	else
	DataProcess_GimbleLifting_Prepare(0,0,time.state);	

}

float VisionYaw=1857,VisionPitch=1673,VisionLift=0;

void CAN_VisionGimble(void)
{
	
	if(RC_CtrlData.rc.s1==3&&RC_CtrlData.rc.s2==1)
	{
		VisionYaw-=((float)RC_CtrlData.rc.ch0/330+(float)RC_CtrlData.rc.ch2/330);
		VisionPitch+=(float)RC_CtrlData.rc.ch1/330;
		if(VisionYaw>2500)
			VisionYaw=2500;
		if(VisionYaw<500)
			VisionYaw=500;
		
		if(VisionPitch>1900)
			VisionPitch=1900;
		if(VisionPitch<1500)
			VisionPitch=1500;
		
		VisionLift=RC_CtrlData.rc.ch3/330.f;
	}
	
		VisionGimble_LiftSend(VisionLift);
		Servo_PitchYaw((uint16_t)VisionYaw,(uint16_t)VisionPitch);
		
}

void CAN_PrepareVisionGimble(void)
{
	
	if(RC_CtrlData.rc.s1==3)
	{
		VisionYaw-=(float)RC_CtrlData.rc.ch0/330;
		VisionPitch-=(float)RC_CtrlData.rc.ch1/330;
		if(VisionYaw>2500)
			VisionYaw=2500;
		if(VisionYaw<500)
			VisionYaw=500;
		
		if(VisionPitch>1900)
			VisionPitch=1900;
		if(VisionPitch<1500)
			VisionPitch=1500;
		
		VisionLift=RC_CtrlData.rc.ch3*2;
	}

		VisionGimble_LiftSend(-VisionLift);
	
		Servo_PitchYaw((uint16_t)VisionYaw,(uint16_t)VisionPitch);
		
}


void Timer_Proceice(uint8_t state)
{
	time.rc++;
	time.tr++;
		
	if(time.tr>50)
	{
		time.tr=50;
		time.tr_state=0;
	}
	else
		time.tr_state=1;
	
	if(time.rc>20||RC_CtrlData.rc.s1==2)
	{
				time.rc=20;
				time.rc_state=0;
	}
	else
				time.rc_state=1;

	if(time.tr_state==1||time.rc_state==1)
	
		time.state=1;
	
	else

	  time.state=0;
	
	 if(time.rc_state==0&&time.tr_state==1)
		 {
				CAN2_TsSend(time.state);
				CAN2_TMSend();
		 }
	 else
		{
			CAN2_sSend(time.state);
			CAN2_xySend();
			CAN2_MSend();
		}
}


