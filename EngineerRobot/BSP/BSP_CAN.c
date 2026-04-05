#include "BSP_CAN.h"

CAN_TxHeaderTypeDef can_tx;
CAN_TxHeaderTypeDef can2_tx;

MOTOR EndEffectorRight;
MOTOR EndEffectorLeft;
MOTOR BigRoll;
MOTOR Exten;
MOTOR LR_Move;

CAN_RxHeaderTypeDef rx_mes;

CAN_RxHeaderTypeDef rx2_mes;


Motor_t PitchMotor;
Motor_t YawMotor;
Reminder_data remind;

void CAN1_INIT(CAN_HandleTypeDef* hcan )
{
  CAN_FilterTypeDef  can_filter;

  can_filter.FilterBank = 0;                       // filter 0
  can_filter.FilterMode =  CAN_FILTERMODE_IDMASK;  // mask mode
  can_filter.FilterScale = CAN_FILTERSCALE_32BIT;
  can_filter.FilterIdHigh = 0x0000;
  can_filter.FilterIdLow  = 0x0000;
  can_filter.FilterMaskIdHigh = 0x0000;
  can_filter.FilterMaskIdLow  = 0x0000;                // set mask 0 to receive all can id
  can_filter.FilterFIFOAssignment = CAN_RX_FIFO0; // assign to fifo0
  can_filter.FilterActivation = ENABLE;           // enable can filter
   
  HAL_CAN_ConfigFilter(hcan, &can_filter);        // init can filter
  HAL_CAN_Start(hcan);                          // start can1
  HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING); // enable can1 rx interrupt
}
void CAN2_INIT(CAN_HandleTypeDef* hcan )
{
  CAN_FilterTypeDef  can2_filter;

  can2_filter.FilterBank = 14;                       // filter 0
  can2_filter.FilterMode =  CAN_FILTERMODE_IDMASK;  // mask mode
  can2_filter.FilterScale = CAN_FILTERSCALE_32BIT;
  can2_filter.FilterIdHigh = 0x0000;
  can2_filter.FilterIdLow  = 0x0000;
  can2_filter.FilterMaskIdHigh = 0x0000;
  can2_filter.FilterMaskIdLow  = 0x0000;                // set mask 0 to receive all can id
  can2_filter.FilterFIFOAssignment = CAN_RX_FIFO0; // assign to fifo0
  can2_filter.FilterActivation = ENABLE;           // enable can filter
  can2_filter.SlaveStartFilterBank  = 14;          // only meaningful in dual can mode
   
  HAL_CAN_ConfigFilter(hcan, &can2_filter);        // init can filter
  HAL_CAN_Start(hcan);                          // start can1
  HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING); // enable can1 rx interrupt
}

//void can_filter_init(void)
//{
//	CAN_FilterTypeDef can_filter_st;
//	can_filter_st.FilterActivation = ENABLE;
//	can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;
//	can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;
//	can_filter_st.FilterIdHigh = 0x0000;
//	can_filter_st.FilterIdLow = 0x0000;
//	can_filter_st.FilterMaskIdHigh = 0x0000;
//	can_filter_st.FilterMaskIdLow = 0x0000;
//	can_filter_st.FilterBank = 0;
//	can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
//	HAL_CAN_ConfigFilter(&hcan1, &can_filter_st);
//	HAL_CAN_Start(&hcan1);
//	HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);


//	can_filter_st.SlaveStartFilterBank = 14;
//	can_filter_st.FilterBank = 14;
//	HAL_CAN_ConfigFilter(&hcan2, &can_filter_st);
//	HAL_CAN_Start(&hcan2);
//	HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING);
//}

/**
  * @brief  can rx callback, get motor feedback info
  * @param  hcan pointer to a CAN_HandleTypeDef structure that contains
  *         the configuration information for the specified CAN.
  * @retval None
  */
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

/*上述代码都是达妙的数据处理*/

extern RC_Ctl_t  RC_CtrlData;
uint8_t Data[8];

extern TIME time;
extern uint8_t	 ControlMode;


void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	MOTOR *str;
	uint8_t data[8];
	 if(hcan->Instance ==CAN1)  
	{
		HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0,&rx_mes,data);
		switch(rx_mes.StdId)
		{
			case 0x201 :
			str = &EndEffectorRight;
			break;
			case 0x202 :
			str = &EndEffectorLeft;
			break;
			case 0x203 :
			str = &BigRoll;
			break;
			case 0x205 :
			str = &LR_Move;
			break; 
			case 0x206:
			str = &Exten;

			
		}

	}	
	 if(hcan->Instance ==CAN2)  
	{
		HAL_CAN_GetRxMessage(&hcan2,CAN_RX_FIFO0,&rx2_mes,data);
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
			PitchMotor.id=(data[0])&0x0F;
			PitchMotor.p_int=(data[1]<<8)|data[2];
		  PitchMotor.v_int=(data[3]<<4)|(data[4]>>4);
			PitchMotor.t_int=((data[4]&0xF)<<8)|data[5];
			PitchMotor.position = uint_to_float(PitchMotor.p_int, P_MIN, P_MAX, 16);
			PitchMotor.velocity = uint_to_float(PitchMotor.v_int, V_MIN, V_MAX, 12);
			PitchMotor.torque = uint_to_float(PitchMotor.t_int, T_MIN, T_MAX, 12);
			PitchMotor.Tmos = (float)(data[6]);
			PitchMotor.Tcoil = (float)(data[7]);			
			break;
			//
			case 0x003:
				
				RC_CtrlData.rc.ch0=((data[0]<<8)|data[1]);
			  RC_CtrlData.rc.ch1=((data[2]<<8)|data[3]);
				RC_CtrlData.rc.ch2=((data[4]<<8)|data[5]);
				RC_CtrlData.rc.ch3=((data[6]<<8)|data[7]);
			
			break;

      case 0x004:		
				
				RC_CtrlData.rc.s1=data[0];				
        RC_CtrlData.rc.s2=data[1];				
				RC_CtrlData.key.v=(data[2]<<8|data[3]);
			  RC_CtrlData.mouse.press_l=data[4];
			  RC_CtrlData.mouse.press_r=data[5];
			  time.state=data[6];
			  RC_CtrlData.rc.ps=data[7];
			
			break;
			
      case 0x005:
				
				RC_CtrlData.mouse.x=((data[0]<<8)|data[1]);
			  RC_CtrlData.mouse.y=((data[2]<<8)|data[3]);
				RC_CtrlData.mouse.z=((data[4]<<8)|data[5]);
				ControlMode= data[6];
			
				if(-50<RC_CtrlData.mouse.x&&50>RC_CtrlData.mouse.x)
					RC_CtrlData.mouse.x=0;
				if(-50<RC_CtrlData.mouse.y&&50>RC_CtrlData.mouse.y)
					RC_CtrlData.mouse.y=0;
				if(-50<RC_CtrlData.mouse.z&&50>RC_CtrlData.mouse.z)
					RC_CtrlData.mouse.z=0;			
			
			break;

//				RC_CtrlData.mouse.press_r=data[7];

			
//			case 0x004:
//				RC_CtrlData.rc.s1=(data[0]);
//				RC_CtrlData.rc.s2=(data[1]);
//				key=((data[4]<<8)|data[5]);
//				mouse_vy=((data[6]<<8)|data[7]);
//			  time.state=data[6];
//			  RC_CtrlData.rc.P=data[7];
//			break;	

//			case 0x01:
//			Data[0]=data[0];
//			Data[1]=data[1];
//			Data[2]=data[2];
//			Data[3]=data[3];
//			Data[4]=data[4];
//			Data[5]=data[5];
//			Data[6]=data[6];
//			Data[7]=data[7];
//			break;
		 }	
		}		
			str->angle=((data[0]<<8)|data[1]);
			str->speed=((data[2]<<8)|data[3]);
			str->current=((data[4]<<8)|data[5]);
			str->temperature=(data[6]);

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

void CAN2_Send(int StdId,uint16_t data1,uint16_t data2,uint16_t data3,uint16_t data4)
{	
	uint8_t data[8];
	uint32_t tx_mail_box=0;
	can2_tx .DLC=8;
	can2_tx.IDE=CAN_ID_STD;
	can2_tx.RTR=CAN_RTR_DATA;
	can2_tx.StdId=StdId;
	data[0]=data1>>8;
	data[1]=data1;
	data[2]=data2>>8;
	data[3]=data2;
	data[4]=data3>>8;
	data[5]=data3;
	data[6]=data4>>8;
	data[7]=data4;	

  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
}


/*遥控器值发送*/

//void CAN2_xySend(void)		
//{	
//	uint8_t data[8];
//	uint32_t tx_mail_box=0;
//	can2_tx .DLC=8;
//	can2_tx.IDE=CAN_ID_STD;
//	can2_tx.RTR=CAN_RTR_DATA;
//	can2_tx.StdId=0x003;
//	data[0]=RC_CtrlData.rc.ch2>>8;
//	data[1]=RC_CtrlData.rc.ch2;
// 	data[2]=RC_CtrlData.rc.ch3>>8;
//	data[3]=RC_CtrlData.rc.ch3;
//	data[4]=RC_CtrlData.mouse.x>>8;
//	data[5]=RC_CtrlData.mouse.x;
//	data[6]=RC_CtrlData.mouse.y>>8;
//	data[7]=RC_CtrlData.mouse.y;

//  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
//}


//void CAN2_sSend(uint8_t temp)		
//{	
//	uint8_t data[8];
//	uint32_t tx_mail_box=0;
//	can2_tx .DLC=8;
//	can2_tx.IDE=CAN_ID_STD;
//	can2_tx.RTR=CAN_RTR_DATA;
//	can2_tx.StdId=0x004;
//	data[0]=RC_CtrlData.rc.s1;
//	data[1]=RC_CtrlData.rc.s2;
//	data[2]=RC_CtrlData.rc.ch0>>8;
//	data[3]=RC_CtrlData.rc.ch0;	
//	data[4]=RC_CtrlData.rc.ch1>>8;
//	data[5]=RC_CtrlData.rc.ch1;
//	data[6]=temp;
//	data[7]=RC_CtrlData.rc.ps;

//  HAL_CAN_AddTxMessage(&hcan2 ,&can2_tx,data,&tx_mail_box);
//}



/*达妙电机启动*/
void CAN2_send_DM_Enable_motor(uint16_t ID)
{
  CAN_TxHeaderTypeDef DM_tx2_header;
  uint8_t             DM_tx2_data[8];
    
  DM_tx2_header.StdId = ID;
  DM_tx2_header.IDE   = CAN_ID_STD;
  DM_tx2_header.RTR   = CAN_RTR_DATA;
  DM_tx2_header.DLC   = 8;

  DM_tx2_data[0] = 0xFF;
  DM_tx2_data[1] = 0xFF;
  DM_tx2_data[2] = 0xFF;
  DM_tx2_data[3] = 0xFF;
  DM_tx2_data[4] = 0xFF;
  DM_tx2_data[5] = 0xFF;
  DM_tx2_data[6] = 0xFF;
  DM_tx2_data[7] = 0xFC;
  HAL_CAN_AddTxMessage(&hcan2, &DM_tx2_header, DM_tx2_data,(uint32_t*)CAN_TX_MAILBOX0); 
}
void CAN2_send_DM_Disability_motor(uint16_t ID)
{
  CAN_TxHeaderTypeDef DM_tx2_header;
  uint8_t             DM_tx2_data[8];
    
  DM_tx2_header.StdId = ID;
  DM_tx2_header.IDE   = CAN_ID_STD;
  DM_tx2_header.RTR   = CAN_RTR_DATA;
  DM_tx2_header.DLC   = 8;

  DM_tx2_data[0] = 0xFF;
  DM_tx2_data[1] = 0xFF;
  DM_tx2_data[2] = 0xFF;
  DM_tx2_data[3] = 0xFF;
  DM_tx2_data[4] = 0xFF;
  DM_tx2_data[5] = 0xFF;
  DM_tx2_data[6] = 0xFF;
  DM_tx2_data[7] = 0xFD;
  HAL_CAN_AddTxMessage(&hcan2, &DM_tx2_header, DM_tx2_data,(uint32_t*)CAN_TX_MAILBOX0); 
}
void CAN2_send_DM_zero_motor(uint16_t ID)
{
  CAN_TxHeaderTypeDef DM_tx2_header;
  uint8_t             DM_tx2_data[8];
    
  DM_tx2_header.StdId = ID;
  DM_tx2_header.IDE   = CAN_ID_STD;
  DM_tx2_header.RTR   = CAN_RTR_DATA;
  DM_tx2_header.DLC   = 8;

  DM_tx2_data[0] = 0xFF;
  DM_tx2_data[1] = 0xFF;
  DM_tx2_data[2] = 0xFF;
  DM_tx2_data[3] = 0xFF;
  DM_tx2_data[4] = 0xFF;
  DM_tx2_data[5] = 0xFF;
  DM_tx2_data[6] = 0xFF;
  DM_tx2_data[7] = 0xFE;
  HAL_CAN_AddTxMessage(&hcan2, &DM_tx2_header, DM_tx2_data,(uint32_t*)CAN_TX_MAILBOX0); 
}

void CAN2_send_DM_Clearing_motor(uint16_t ID)
{
  CAN_TxHeaderTypeDef DM_tx2_header;
  uint8_t             DM_tx2_data[8];
    
  DM_tx2_header.StdId = ID;
  DM_tx2_header.IDE   = CAN_ID_STD;
  DM_tx2_header.RTR   = CAN_RTR_DATA;
  DM_tx2_header.DLC   = 8;

  DM_tx2_data[0] = 0xFF;
  DM_tx2_data[1] = 0xFF;
  DM_tx2_data[2] = 0xFF;
  DM_tx2_data[3] = 0xFF;
  DM_tx2_data[4] = 0xFF;
  DM_tx2_data[5] = 0xFF;
  DM_tx2_data[6] = 0xFF;
  DM_tx2_data[7] = 0xFB;
  HAL_CAN_AddTxMessage(&hcan2, &DM_tx2_header, DM_tx2_data,(uint32_t*)CAN_TX_MAILBOX0); 
}

/*速度位置模式*/
void CAN2_send_DM_motor(uint16_t ID,float _pel,float _vel)
{
  CAN_TxHeaderTypeDef DM_tx2_header;
	uint8_t             DM_tx2_data[8];
	
  uint8_t *vbuf,*pbuf;
	
	vbuf=(uint8_t*)&_vel;
	pbuf=(uint8_t*)&_pel;
	
  DM_tx2_header.StdId = ID;
  DM_tx2_header.IDE   = CAN_ID_STD;
  DM_tx2_header.RTR   = CAN_RTR_DATA;
  DM_tx2_header.DLC   = 8;

  DM_tx2_data[0] = *pbuf;
  DM_tx2_data[1] = *(pbuf+1);
  DM_tx2_data[2] = *(pbuf+2);
  DM_tx2_data[3] = *(pbuf+3);
  DM_tx2_data[4] = *vbuf;
  DM_tx2_data[5] = *(vbuf+1);
  DM_tx2_data[6] = *(vbuf+2);
  DM_tx2_data[7] = *(vbuf+3);
  HAL_CAN_AddTxMessage(&hcan2, &DM_tx2_header, DM_tx2_data,(uint32_t*)CAN_TX_MAILBOX0); 
}


/*
MIT模式
p_des 为控制的目标位置，v_des 是用来限定运动过程中的最大绝对速度值,
p_des,v_des,t_ff 的范围可由调试助手进行设定,
Kp 的范围为[0,500]，Kd 的范围为[0,5],
发送控制命令时，一定要与设定值保持一致，
否则会控制命令会发生等比例缩放,

根据 MIT 模式可以衍生出多种控制模式，如 kp=0,kd 不为 0 时，给定 v_des
即可实现匀速转动;kp=0,kd=0，给定 t_ff 即可实现给定扭矩输出。
对位置进行控制时，kd 不能赋 0，否则会造成电机震荡，甚至失控。

P_des：位置给定
V_des：速度给定
Kp：位置比例系数
Kd：位置微分系数
T_ff：转矩给定值
*/
void ctrl_motor(uint16_t ID, float _pos, float _vel,
float _KP, float _KD, float _torq)
 {
		CAN_TxHeaderTypeDef DM_tx2_header;
		uint8_t             DM_tx2_data[8];

		uint16_t pos_tmp,vel_tmp,kp_tmp,kd_tmp,tor_tmp;
		pos_tmp = float_to_uint(_pos, P_MIN, P_MAX, 16);
		vel_tmp = float_to_uint(_vel, V_MIN, V_MAX, 12);
		kp_tmp = float_to_uint(_KP, KP_MIN, KP_MAX, 12);
		kd_tmp = float_to_uint(_KD, KD_MIN, KD_MAX, 12);
		tor_tmp = float_to_uint(_torq, T_MIN, T_MAX, 12);

		DM_tx2_header.StdId = ID;
		DM_tx2_header.IDE   = CAN_ID_STD;
		DM_tx2_header.RTR   = CAN_RTR_DATA;
		DM_tx2_header.DLC   = 8;

		DM_tx2_data[0] = (pos_tmp >> 8);
		DM_tx2_data[1] = pos_tmp;
		DM_tx2_data[2] = (vel_tmp >> 4);
		DM_tx2_data[3] = ((vel_tmp&0xF)<<4)|(kp_tmp>>8);
		DM_tx2_data[4] = kp_tmp;
		DM_tx2_data[5] = (kd_tmp >> 4);
		DM_tx2_data[6] = ((kd_tmp&0xF)<<4)|(tor_tmp>>8);
		DM_tx2_data[7] = tor_tmp;

		HAL_CAN_AddTxMessage(&hcan2, &DM_tx2_header, DM_tx2_data,(uint32_t*)CAN_TX_MAILBOX0); 
 }
 
 
