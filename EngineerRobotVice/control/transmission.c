#include "transmission.h"

Transmission_info Transmission;


void transmission(uint8_t *Referee_Data)
{	
	
	memcpy(&Transmission.FrameHeader.FrameHeader1,Referee_Data,1);  //储存帧头数据

	memcpy(&Transmission.FrameHeader.FrameHeader2,Referee_Data+1,1);  //储存帧头数据
		
	if(Transmission.FrameHeader.FrameHeader1== 0xa9)				//判断帧头是否为0xa5
	{
		if(Transmission.FrameHeader.FrameHeader2== 0x53)		//帧头CRC校验
		{
			
//			if(Verify_CRC16_Check_Sum(Referee_Data,20) == 1)//帧尾CRC16校验
//			{
				Transmission.rc.ch[0] = ((Referee_Data[2] | (Referee_Data[3] << 8)) & 0x07ff-1024);        //!< Channel 0
				Transmission.rc.ch[1] = (((Referee_Data[3] >> 3) | (Referee_Data[4] << 5)) & 0x07ff-1024); //!< Channel 1
				Transmission.rc.ch[2] = (((Referee_Data[4] >> 6) | (Referee_Data[5] << 2) |          //!< Channel 2
														 (Referee_Data[6] << 10)) & 0x07ff-1024);
				Transmission.rc.ch[3] = (((Referee_Data[6] >> 1) | (Referee_Data[7] << 7)) & 0x07ff-1024); //!< Channel 3
				Transmission.rc.mode_sw = ((Referee_Data[7] >> 4) & 0x0003); 
				Transmission.rc.stop = ((Referee_Data[7] >> 6) & 0x01);
				Transmission.rc.left_button = ((Referee_Data[7] >> 7) & 0x01);//fn
				Transmission.rc.right_button = ((Referee_Data[8] >> 0) & 0x01);
				Transmission.rc.wheel = ((Referee_Data[8] >> 1) | (Referee_Data[9] << 7)) & 0x07FF;
				Transmission.rc.shutter = (Referee_Data[9] >> 4) & 0x01;//扳机
				Transmission.mouse.x=Referee_Data[10]|Referee_Data[11]<<8;
				Transmission.mouse.y=Referee_Data[12]|Referee_Data[13]<<8;
				Transmission.mouse.z=Referee_Data[14]|Referee_Data[15]<<8;
				Transmission.mouse.press_l =(Referee_Data[16] >> 0) & 0x03;
				Transmission.mouse.press_m =(Referee_Data[16] >> 4) & 0x03;
				Transmission.mouse.press_r =(Referee_Data[16] >> 2) & 0x03;								
				Transmission.key.v =Referee_Data[17]|Referee_Data[18]<<8;		
				Transmission.CRC16 =Referee_Data[19]|Referee_Data[20]<<8;
				
				if(-50<Transmission.rc.ch[0]&&50>Transmission.rc.ch[0])
				Transmission.rc.ch[0]=0;
				if(-50<Transmission.rc.ch[1]&&50>Transmission.rc.ch[1])
				Transmission.rc.ch[1]=0;
				if(-50<Transmission.rc.ch[2]&&50>Transmission.rc.ch[2])
				Transmission.rc.ch[2]=0;
				if(-50<Transmission.rc.ch[3]&&50>Transmission.rc.ch[3])
				Transmission.rc.ch[3]=0;	
				
				if(-50<Transmission.mouse.x&&50>Transmission.mouse.x)
				Transmission.mouse.x=0;
				if(-50<Transmission.mouse.y&&50>Transmission.mouse.y)
				 Transmission.mouse.y=0;
				if(-50<Transmission.mouse.z&&50>Transmission.mouse.z)
				Transmission.mouse.z=0;				
//				memcpy(&Transmission.Channel.Channel0,Referee_Data+16,CHANNEL);
//				
//				memcpy(&Transmission.Channel.Channel1,Referee_Data+27,CHANNEL);
//				
//				memcpy(&Transmission.Channel.Channel2,Referee_Data+38,CHANNEL);
//				
//				memcpy(&Transmission.Channel.Channel3,Referee_Data+49,CHANNEL);
//				
//				memcpy(&Transmission.button.Switch,Referee_Data+60,SWITCH);
//				
//				memcpy(&Transmission.button.Stop,Referee_Data+62,BUTTON);
//				
//				memcpy(&Transmission.button.LeftKey,Referee_Data+63,BUTTON);
//				
//				memcpy(&Transmission.button.RightKey,Referee_Data+64,BUTTON);
//				
//				memcpy(&Transmission.button.ThumbWheel,Referee_Data+65,THUMBWHEEL);
//				
//				memcpy(&Transmission.button.Trigger,Referee_Data+76,BUTTON);
//				
//				memcpy(&Transmission.mouse.x,Referee_Data+80,MOUSE);
//				
//				memcpy(&Transmission.mouse.y,Referee_Data+96,MOUSE);
//				
//				memcpy(&Transmission.mouse.z,Referee_Data+112,MOUSE);
//				
//				memcpy(&Transmission.mouse.press_l,Referee_Data+128,MOUSEKEY);
//				
//				memcpy(&Transmission.mouse.press_m,Referee_Data+130,MOUSEKEY);
//				
//				memcpy(&Transmission.mouse.press_r,Referee_Data+132,MOUSEKEY);
//				
//				memcpy(&Transmission.key.v,Referee_Data+136,KEY);
//				
//				memcpy(&Transmission.CRC16,Referee_Data+152,CRC16);
				
//			}
		}

	}
}

