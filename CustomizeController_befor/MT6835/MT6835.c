#include "MT6835.h"
#include <math.h>


//MT6850的范围是0到2的21次方，即2097152

struct Angle  Angle[4]={{0,0,2875,0,0},{0,0,192,0,0},{0,0,3421,0,0},{0,0,47,0,0}};

CAN_RxHeaderTypeDef rx_mes;

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	uint8_t data[8];
	 if(hcan->Instance ==CAN1)  
	{
		HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&rx_mes,data);
		switch(rx_mes.StdId)
		{
			case 0x11: 
			Angle[0].AngleCrrent=(data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];
			break;
			case 0x12: 
			Angle[1].AngleCrrent=(data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];
			break;
			case 0x13: 
			Angle[2].AngleCrrent=(data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];
			break;
			case 0x14: 
			Angle[3].AngleCrrent=(data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];
			break;		
		}

	}	

}

CAN_TxHeaderTypeDef can_tx;
int32_t MT6835_Angle=100;


void CAN1_Send(void)
{
	uint8_t data[8];
	uint32_t tx_mail_box=0;                     
	can_tx .DLC=8;
	can_tx.IDE=CAN_ID_STD;
	can_tx.RTR=CAN_RTR_DATA;
	can_tx.StdId=0x11;   
	
	data[0]=MT6835_Angle>>24;
 	data[1]=MT6835_Angle>>16;
	data[2]=MT6835_Angle>>8;
	data[3]=MT6835_Angle;
	data[4]=0;
	data[5]=0;
	data[6]=0;
	data[7]=0;	
	
	HAL_CAN_AddTxMessage(&hcan1 ,&can_tx,data,&tx_mail_box);
}
																													   
void DataProcess(struct Angle *Angle)
{

	if(Angle->temp - Angle->AngleCrrent >1048576)   
		Angle->Temp=Angle->Temp+1;
	else if(Angle->temp -Angle->AngleCrrent < -1048576)
		Angle->Temp=Angle->Temp-1;

	Angle->temp= Angle->AngleCrrent;
	Angle->AngleSet=Angle->AngleCrrent/256+Angle->Temp*8192-Angle->Init;
	
	uint8_t size=sizeof(Angle->AngleSet);	
	memcpy(&shift.Ang,&(Angle->AngleSet),size);
 	HAL_UART_Transmit(&huart1,shift.ang,size,HAL_MAX_DELAY);
	
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) 
{
	if(htim->Instance ==TIM7)
	{
		CAN1_Send();
		DataProcess(&Angle[0]);
		DataProcess(&Angle[1]);
		DataProcess(&Angle[2]);
		DataProcess(&Angle[3]);

	}			
}
