#ifndef __REFEREE_RTX_H
#define __REFEREE_RTX_H
#include "stm32f4xx_hal.h"

typedef __packed struct
{
  uint8_t Robot_ID;   		  //机器人ID
  uint8_t Shoot_SpeedLimit; //射速限制
  uint16_t Cooling_Limit;   //热量上限
//  uint16_t CoolingRate;   //冷却速度
  uint8_t Shooter_Output;   //射击电源口是否断电
  uint16_t MaxPower;			  //最大功率 
  uint8_t EMPTY;
}GameRobotStat_Info_t;

typedef __packed struct
{
  float CHAS_Power; 				//底盘瞬时功率
  uint16_t CHAS_PowerBuffer;//底盘瞬时能量缓冲
  uint16_t Shooter_Heat; 		//实时射击热量
}PowerHeatData_Info_t;

typedef __packed struct
{
  float real_ShootSpeed;	//反馈真实射速
  uint32_t Shoot_CNT;			//反馈打弹数量
}ShootSpeed_Info_t;

typedef __packed struct
{
  uint8_t order;
  uint8_t MaxPower;						//最大功率
  float CHAS_Power; 					//底盘瞬时功率
  uint16_t CHAS_PowerBuffer;	//底盘瞬时能量缓冲
}SuperCap_tx_Info_t;

typedef __packed struct
{
  float  V_CAP;//超电电量
  uint32_t EMPTY;
}SuperCap_rx_Info_t;

typedef __packed struct//存储UI命令信息
{
  uint8_t IF_SPIN;					//是否陀螺
  uint8_t IF_AUTO;					//是否启动自瞄模式
  uint8_t IF_CLIP;					//是否开弹舱
  uint8_t IF_Shootheatlimit;//是否热量限制
  uint8_t IF_Block_Much;		//是否多次卡弹
  uint8_t IF_Bullet_Warning;//是否补弹提醒
  uint8_t EMPTY2;						//
  uint8_t EMPTY3;						//
}UI_User_cmd_t;

typedef enum
{
  NO_DATA					 = 0x000,
  GameRobotStat_ID = 0x100,
  PowerHeatData_ID = 0x101,
  IMU_DATA_ID      = 0X102,
  ShootSpeed_ID 	 = 0x009,
  SuperCap_tx_ID   = 0x501,
  SuperCap_rx_ID	 = 0x502,
  UI_Ctrl_ID			 = 0x601,
}Data_ID_t;

typedef struct
{
  _Bool GameRobotStat_UD;
  _Bool PowerHeatData_UD;
  _Bool ShootSpeed_UD;
  _Bool SuperCap_UD;
  _Bool UI_Data_UD;
}REF_UD_Flag_t;

typedef struct
{
  REF_UD_Flag_t REF_UD_Flag;
  GameRobotStat_Info_t GameRobotStat_Info;
  PowerHeatData_Info_t PowerHeatData_Info;
  ShootSpeed_Info_t   ShootSpeed_Info;
  SuperCap_tx_Info_t  SuperCap_tx_Info;
  SuperCap_rx_Info_t  SuperCap_rx_Info;
  UI_User_cmd_t UI_User_cmd;
}DUM_DataInfo_t;

typedef struct
{
  DUM_DataInfo_t TxDataInfo;
  DUM_DataInfo_t RxDataInfo;
}DUM_t;

void Referee_Update(Data_ID_t ID);
void DUM_Data_Receive(uint8_t *rx,Data_ID_t ID);



uint8_t DUM_Report_Shoot_SpeedLimit(void);
uint16_t DUM_Report_Shoot_Heat(void);
#define YES 1
#define NO  0

#endif

