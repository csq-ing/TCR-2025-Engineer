#ifndef TRANSMISSION_H

#define TRANSMISSION_H

#include "stm32f4xx_hal.h"

//#include "crc.h"
#include <string.h>


#define Transmission_Frame_Header1				 0XA9
#define Transmission_Frame_Header2				 0X53

typedef struct Transmission_info_t {
	
struct
{	
	uint8_t 										FrameHeader1;
	uint8_t 										FrameHeader2;
}FrameHeader;

//struct
// {
//	int16_t                    Channel0;
//	int16_t                    Channel1;
//	int16_t                    Channel2;
//	int16_t                    Channel3;
// }Channel;

//struct
//{	
//	uint8_t                     Switch;
//	uint8_t                     Stop;
//	uint8_t                     LeftKey;
//	uint8_t                     RightKey;
//	int16_t                    ThumbWheel;
//	uint8_t                     Trigger;
//}button;
//	

 __packed struct
	{
					int16_t ch[4];
					uint8_t mode_sw;
					uint8_t stop;
					uint8_t left_button;//fn;
					uint8_t	right_button;
					int16_t wheel;
					uint8_t shutter;
	} rc;
 struct
 {
	 int16_t                    x;
	 int16_t                    y;
	 int16_t                    z;
	 uint8_t                    press_l;   
	 uint8_t                    press_m;   	 
	 uint8_t                    press_r;
 }mouse;
 
struct
{
	uint16_t                  v;
}key;
	uint16_t                    CRC16;
 
}Transmission_info;

typedef enum  
{
	FRAME_HEADER1         = 0,
	FRAME_HEADER2         = 8,	
}TransmissionCommunicationFrameOffset;

typedef enum
{
	CHANNEL             =11,
	SWITCH              =2,
	BUTTON              =1,
	THUMBWHEEL          =11,
	MOUSE               =16,
	MOUSEKEY            =2,
	KEY                 =16,
	CRC16               =16 
	
}DataLength;

extern Transmission_info Transmission;

void transmission(uint8_t *Referee_Data);

#endif


