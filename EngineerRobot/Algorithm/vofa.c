 #include "vofa.h"



//extern PidTypeDef EndEffectorRight_PID;
//extern PidTypeDef EndEffectorLeft_PID;

//extern PidTypeDef EndEffectorRightOre_PID;
//extern PidTypeDef EndEffectorLeftOre_PID;



//extern PidTypeDef YawSpeed_PID;
//extern PidTypeDef RollSpeed_PID;
//extern PidTypeDef YawPosition_PID;
//extern PidTypeDef RollPosition_PID;
 
//extern MOTOR EndEffectorRight;
//extern MOTOR EndEffectorLeft;


//extern PidTypeDef TLRMove_PID;
//extern PidTypeDef LRMove_PID;

//extern float ExtendSet;
//extern float LR_MoveSet;

//extern PidTypeDef Extend_PID;
//extern PidTypeDef ExtendPosition_PID;

//extern MOTOR Exten;

extern RC_Ctl_t  RC_CtrlData; 

//extern MOTOR LR_Move;

//extern  PidTypeDef LRMove_PID;



uint8_t tempData[20];
//float b[4];
vofa_f a1,a2,a3,a4;
void sum_arr(uint8_t a[],uint8_t b[],uint8_t c[],uint8_t d[])
{
	for(int i=0;i<16;i++)
	{
		if(i<4)
		{
			tempData[i] = a[i];
		}
		else if(i<8 && i>=4)
		{
			tempData[i] = b[i-4];
		}
		else if(i<12 && i>=8)
		{
			tempData[i] = c[i-8];
		}
		else if(i<16 && i>=12)
		{
			tempData[i] = d[i-12];
		}
	}

}

void SendWave(void)
{
	a1.f=RC_CtrlData.mouse.x;
	a2.f=RC_CtrlData.mouse.y;
	a3.f=RC_CtrlData.mouse.z;
	a4.f=0;
	
	sum_arr(a1.arr,a2.arr,a3.arr,a4.arr);
	
	tempData[16] = 0x00;
	tempData[17] = 0x00;
	tempData[18] = 0x80;
	tempData[19] = 0x7f;

 	HAL_UART_Transmit(&huart3,tempData,20,HAL_MAX_DELAY);
	
	
}
