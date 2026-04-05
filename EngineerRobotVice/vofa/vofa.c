#include "vofa.h"
#include "usart.h"
#include "stdio.h"
#include "Chassis.h"
#include "Gimble.h"


//extern PidTypeDef surgewheel_pid[4];
extern PidTypeDef GimbleLiftingSpeed_PID[2];
extern MOTOR Vision_Lifting;
extern MOTOR Gimble_Lifting[2];
extern MOTOR ChassisMotor[4];



extern PidTypeDef surgewheel_pid[4];


uint8_t tempData[24];
 vofa_f a1,a2,a3,a4,a5;
void sum_arr(uint8_t a[],uint8_t b[],uint8_t c[],uint8_t d[],uint8_t e[])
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
		else if(i<20 && i>=16)
		{
			tempData[i] = e[i-16];
		}
	}

}

void SendWave(void)
{

	a1.f =ChassisMotor[0].speed;   
	a2.f =-ChassisMotor[1].speed;
	a3.f =-ChassisMotor[2].speed;    
	a4.f =ChassisMotor[3].speed;
	a5.f =4000;


	sum_arr(a1.arr,a2.arr,a3.arr,a4.arr,a5.arr);
	tempData[20] = 0x00;
	tempData[21] = 0x00;
	tempData[22] = 0x80;
	tempData[23] = 0x7f;

 	HAL_UART_Transmit(&huart3,tempData,24,HAL_MAX_DELAY);
	
	
}

