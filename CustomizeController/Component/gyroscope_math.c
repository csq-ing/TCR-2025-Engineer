#include "gyroscope_math.h"

static void crc16_update(uint16_t*currectCrc,const
uint8_t*src,uint32_t lengthInBytes)
{
uint32_t crc=*currectCrc;
uint32_t j;
for(j=0;j<lengthInBytes;++j)
{
	uint32_t i;
	uint32_t byte=src[j];
	crc^=byte<<8;
	for(i=0;i<8;++i)
	{
	uint32_t temp=crc<<1;
		if(crc&0x8000)
		{
		temp^=0x1021;
		}
	crc=temp;
	}
}
*currectCrc=crc;
}
uint8_t ID;
int16_t Acc[3]; //加速度
int16_t Gyo[3]; //角速度
int16_t Mag[3]; //磁场
float Eular[3]; //欧拉角 pitch，roll，yaw
float Quat[4];  //气压
int32_t Pressure;
void gyroscope_math(uint8_t ch[41])	
{
	if (ch[0]==0x5A&&ch[1]==0xA5)
	{
		 if((ch[3]<<8|ch[2])==35)
		 {
			uint16_t payload_len;
			uint16_t crc;
			crc=0;
			payload_len=ch[2]+(ch[3]<<8);
			/*calulate5AA5andLENfiledcrc*/
			crc16_update(&crc,ch,4);
			/*calulatepayloadcrc*/
			crc16_update(&crc,ch+6,payload_len);
			 if((ch[5]<<8|ch[4])==crc) 
			 {
//				 if((ch[7]<<8)+ch[6]==0x90)
//				 {
//					 if(ch[8]==10)
//					 {
						Acc[0]=(ch[10]<<8)+ch[9];  //x轴加速度
				 		Acc[1]=(ch[12]<<8)+ch[11];  //y轴加速度
						Acc[2]=(ch[14]<<8)+ch[13];  //z轴加速度
//					 }
//					 if(ch[15]==11)
//					 {
						Gyo[0]=(ch[17]<<8|ch[16]); 
						Gyo[1]=(ch[19]<<8|ch[18]); 
						Gyo[2]=(ch[21]<<8|ch[20]); 
//					 }
//					 if(ch[22]==12)
//					 {
						Mag[0]=(ch[24]<<8)+ch[23]; 
						Mag[1]=(ch[26]<<8)+ch[25]; 
						Mag[2]=(ch[28]<<8)+ch[27]; 
//					 }	
//					 if(ch[29]==13)
//					 {
						Eular[0]=(float)(int16_t)((ch[31]<<8)+ch[30])/100; 
						Eular[1]=(float)(int16_t)((ch[33]<<8)+ch[32])/100; 
						Eular[2]=(float)(int16_t)((ch[35]<<8)+ch[34])/10; 
//					 }
//					 if(ch[36]==15)
//					 {
						Quat[0]=ch[37]; 
						Quat[1]=ch[38]; 
						Quat[2]=ch[39]; 
						Quat[3]=ch[40];
//				   }						 
//			   }
		   }
	   }	
   }
 }



