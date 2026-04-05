#include "BSP_CAN.h"

CAN_TxHeaderTypeDef can_tx;
CAN_TxHeaderTypeDef can2_tx;

MOTOR ChassisMotor[4];
MOTOR Gimble_Lifting[2];
MOTOR Vision_Lifting;


//int8_t RC_CtrlData.rc.s1=0;
//int8_t RC_CtrlData.rc.s2=0;
//int16_t rc_vw,RC_CtrlData.rc.ch0,RC_CtrlData.rc.ch1,RC_CtrlData.rc.ch2,RC_CtrlData.rc.ch3,RC_CtrlData.rc.P=0;
//int16_t key,mouse_vy,mouse_vw;
//uint8_t time.state;

CAN_RxHeaderTypeDef can1_rx_mes;
CAN_RxHeaderTypeDef rx2_mes;


//void CAN1_INIT(CAN_HandleTypeDef* hcan )
//{
//  CAN_FilterTypeDef  can_filter;

//  can_filter.FilterBank = 0;                       // filter 0
//  can_filter.FilterMode =  CAN_FILTERMODE_IDMASK;  // mask mode
//  can_filter.FilterScale = CAN_FILTERSCALE_32BIT;
//  can_filter.FilterIdHigh = 0;
//  can_filter.FilterIdLow  = 0;
//  can_filter.FilterMaskIdHigh = 0;
//  can_filter.FilterMaskIdLow  = 0;                // set mask 0 to receive all can id
//  can_filter.FilterFIFOAssignment = CAN_RX_FIFO0; // assign to fifo0
//  can_filter.FilterActivation = ENABLE;           // enable can filter
//  can_filter.SlaveStartFilterBank  = 14;          // only meaningful in dual can mode
//   
//  HAL_CAN_ConfigFilter(hcan, &can_filter);        // init can filter
//  HAL_CAN_Start(hcan);                          // start can1
//  HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING); // enable can1 rx interrupt
//}
//void CAN2_INIT(CAN_HandleTypeDef* hcan )
//{
//  CAN_FilterTypeDef  can2_filter;

//  can2_filter.FilterBank = 15;                       // filter 0
//  can2_filter.FilterMode =  CAN_FILTERMODE_IDMASK;  // mask mode
//  can2_filter.FilterScale = CAN_FILTERSCALE_32BIT;
//  can2_filter.FilterIdHigh = 0;
//  can2_filter.FilterIdLow  = 0;
//  can2_filter.FilterMaskIdHigh = 0;
//  can2_filter.FilterMaskIdLow  = 0;                // set mask 0 to receive all can id
//  can2_filter.FilterFIFOAssignment = CAN_RX_FIFO0; // assign to fifo0
//  can2_filter.FilterActivation = ENABLE;           // enable can filter
//  can2_filter.SlaveStartFilterBank  = 14;          // only meaningful in dual can mode
//   
//  HAL_CAN_ConfigFilter(hcan, &can2_filter);        // init can filter
//  HAL_CAN_Start(hcan);                          // start can1
//  HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING); // enable can1 rx interrupt
//}


float uint_to_float(int x_int, float x_min, float x_max, int bits)
{
    /// converts unsigned int to float, given range and number of bits ///
    float span = x_max - x_min;
    float offset = x_min;
    return ((float)x_int)*span/((float)((1<<bits)-1)) + offset;
}
 int float_to_uint(float x, float x_min, float x_max, int bits)
{
	 /// Converts a float to an unsigned int, given range and number of bits
	 float span = x_max - x_min;
	 float offset = x_min;
	 return (int) ((x-offset)*((float)((1<<bits)-1))/span);
}
Motor_t RollMotor;
Motor_t YawMotor;

uint8_t attention;
//fifo0爆满了，不能加其他东西了
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	MOTOR *str;
	uint8_t data[8];
	  if(hcan->Instance ==CAN1)  
	{
		HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0,&can1_rx_mes,data);
		switch(can1_rx_mes.StdId)
		{
			case 0x201 :
				str = &ChassisMotor[0];
			break;
			case 0x202 :
 				str = &ChassisMotor[1];
			break;
			case 0x203 :
				str = &ChassisMotor[2];
			break;
			case 0x204 :
				str = &ChassisMotor[3];
			break;  
			case 0x205 :
				str =&Gimble_Lifting[0];
			break;
			case 0x206 :
				str =&Gimble_Lifting[1];		
			break;
			case 0x207 :
				str =&Vision_Lifting;		
			break;
			
		}
	}	

		str->angle=((data[0]<<8)|data[1]);
		str->speed=((data[2]<<8)|data[3]);
		str->current=((data[4]<<8)|data[5]);
		str->temperature=(data[6]);
	 
}


void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
		uint8_t data[8];

	if(hcan->Instance ==CAN2)  
	{
		HAL_CAN_GetRxMessage(&hcan2,CAN_RX_FIFO1,&rx2_mes,data);
		switch(rx2_mes.StdId)
		{
			case  0x12:
			YawMotor.id=(data[0])&0x0F;
			YawMotor.p_int=(data[1]<<8)|data[2];
			YawMotor.v_int=(data[3]<<4)|(data[4]>>4);
			YawMotor.t_int=((data[4]&0xF)<<8)|data[5];
			YawMotor.position = uint_to_float(YawMotor.p_int, P_MIN, P_MAX, 16);
			YawMotor.velocity = uint_to_float(YawMotor.v_int, V_MIN, V_MAX, 12);
			YawMotor.torque = uint_to_float(YawMotor.t_int, T_MIN, T_MAX, 12);
			YawMotor.Tmos = (float)(data[6]);
			YawMotor.Tcoil = (float)(data[7]);		
			break; 	
			case 0x11:
			RollMotor.id=(data[0])&0x0F;
			RollMotor.p_int=(data[1]<<8)|data[2];
			RollMotor.v_int=(data[3]<<4)|(data[4]>>4);
			RollMotor.t_int=((data[4]&0xF)<<8)|data[5];
			RollMotor.position = uint_to_float(RollMotor.p_int, P_MIN, P_MAX, 16);
			RollMotor.velocity = uint_to_float(RollMotor.v_int, V_MIN, V_MAX, 12);
			RollMotor.torque = uint_to_float(RollMotor.t_int, T_MIN, T_MAX, 12);
			RollMotor.Tmos = (float)(data[6]);
			RollMotor.Tcoil = (float)(data[7]);			
			break;
			
			case 0x06:
				attention=data[0];
		 }			
		}	
}


//CHASSIS

void CAN1_Send(int16_t StdId,int16_t data1,int16_t data2,int16_t data3,int16_t data4)
{
	uint8_t data[8];
	uint32_t tx_mail_box=0;                     
	can_tx .DLC=8;
	can_tx.IDE=CAN_ID_STD;
	can_tx.RTR=CAN_RTR_DATA;
	can_tx.StdId=StdId;   
	
	data[0]=(data1>>8);
	data[1]=(data1);
	data[2]=(data2>>8);
	data[3]=(data2);
	data[4]=(data3>>8);
	data[5]=(data3);
	data[6]=(data4>>8);
	data[7]=(data4);	
	HAL_CAN_AddTxMessage(&hcan1 ,&can_tx,data,&tx_mail_box);
}

void CAN2_Send(int16_t StdId,uint8_t data1,uint8_t data2,uint8_t data3,uint8_t data4,uint8_t data5,uint8_t data6,uint8_t data7, uint8_t data8)
{	
	uint8_t data[8];
	uint32_t tx_mail_box=0;
	can2_tx .DLC=8;
	can2_tx.IDE=CAN_ID_STD;
	can2_tx.RTR=CAN_RTR_DATA;
	can2_tx.StdId=StdId;
	data[0]=data1;
	data[1]=data2;
	data[2]=data3;
	data[3]=data4;
	data[4]=data5;
	data[5]=data6;
	data[6]=data7;
	data[7]=data8;	

  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
}

extern RC_Ctl_t  RC_CtrlData;

/*遥控器值发送*/
void CAN2_xySend(void)		
{	
	uint8_t data[8];
	uint32_t tx_mail_box=0;
	can2_tx .DLC=8;
	can2_tx.IDE=CAN_ID_STD;
	can2_tx.RTR=CAN_RTR_DATA;
	can2_tx.StdId=0x003;
	data[0]=RC_CtrlData.rc.ch0>>8;
	data[1]=RC_CtrlData.rc.ch0;
 	data[2]=RC_CtrlData.rc.ch1>>8;
	data[3]=RC_CtrlData.rc.ch1;
	data[4]=RC_CtrlData.rc.ch2>>8;
	data[5]=RC_CtrlData.rc.ch2;
	data[6]=RC_CtrlData.rc.ch3>>8;
	data[7]=RC_CtrlData.rc.ch3;

  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
}

void CAN2_sSend(uint8_t temp)		
{	
	uint8_t data[8];
	uint32_t tx_mail_box=0;
	can2_tx .DLC=8;
	can2_tx.IDE=CAN_ID_STD;
	can2_tx.RTR=CAN_RTR_DATA;
	can2_tx.StdId=0x004;
	data[0]=RC_CtrlData.rc.s1;
	data[1]=RC_CtrlData.rc.s2;
	data[2]=RC_CtrlData.key.v>>8;
	data[3]=RC_CtrlData.key.v;	
	data[4]=RC_CtrlData.mouse.press_l;
	data[5]=RC_CtrlData.mouse.press_r;
	data[6]=temp;
	data[7]=RC_CtrlData.rc.ps;

  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
}
extern uint8_t ControlMode;

void CAN2_MSend(void)		
{	
	uint8_t data[8];
	uint32_t tx_mail_box=0;
	can2_tx .DLC=8;
	can2_tx.IDE=CAN_ID_STD;
	can2_tx.RTR=CAN_RTR_DATA;
	can2_tx.StdId=0x005;
	data[0]=RC_CtrlData.mouse.x>>8;
	data[1]=RC_CtrlData.mouse.x;
	data[2]=RC_CtrlData.mouse.y>>8;
	data[3]=RC_CtrlData.mouse.y;	
	data[4]=RC_CtrlData.mouse.z>>8;
	data[5]=RC_CtrlData.mouse.z;
	data[6]=ControlMode;
	data[7]=RC_CtrlData.mouse.press_r;

  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
}

/*图传链路值发送*/

void CAN2_TsSend(uint8_t temp)		
{	
	uint8_t data[8];
	uint32_t tx_mail_box=0;
	can2_tx .DLC=8;
	can2_tx.IDE=CAN_ID_STD;
	can2_tx.RTR=CAN_RTR_DATA;
	can2_tx.StdId=0x004;
	data[0]=RC_CtrlData.rc.s1;
	data[1]=RC_CtrlData.rc.s2;
	data[2]=Transmission.key.v>>8;
	data[3]=Transmission.key.v;	
	data[4]=Transmission.mouse.press_l;
	data[5]=Transmission.mouse.press_r;
	data[6]=temp;
	data[7]=RC_CtrlData.rc.ps;

  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
}

void CAN2_TMSend(void)		
{	
	uint8_t data[8];
	uint32_t tx_mail_box=0;
	can2_tx .DLC=8;
	can2_tx.IDE=CAN_ID_STD;
	can2_tx.RTR=CAN_RTR_DATA;
	can2_tx.StdId=0x005;
	data[0]=Transmission.mouse.x>>8;
	data[1]=Transmission.mouse.x;
	data[2]=Transmission.mouse.y>>8;
	data[3]=Transmission.mouse.y;	
	data[4]=Transmission.mouse.z>>8;
	data[5]=Transmission.mouse.z;
	data[6]=ControlMode;
	data[7]=Transmission.mouse.press_m;

  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
}

