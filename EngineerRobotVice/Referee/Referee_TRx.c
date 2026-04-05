#include "Referee_TRX.h"

uint8_t Rx[8];
uint8_t Tx[8];

DUM_t DUM;

void Referee_Update(Data_ID_t ID)//用于判断是否成功接收裁判系统的数据
{
	
  switch(ID)
  {
    case GameRobotStat_ID:
      DUM.TxDataInfo.REF_UD_Flag.GameRobotStat_UD = YES;
      break;
    
    case PowerHeatData_ID:
      DUM.TxDataInfo.REF_UD_Flag.PowerHeatData_UD = YES;
      break;
    
    case ShootSpeed_ID:
      DUM.TxDataInfo.REF_UD_Flag.ShootSpeed_UD = YES;
      break;
    
    case SuperCap_tx_ID:
      DUM.TxDataInfo.REF_UD_Flag.SuperCap_UD = YES;
      break;
    
    case UI_Ctrl_ID:
      DUM.TxDataInfo.REF_UD_Flag.UI_Data_UD = YES;
      break;
		
		default:
			break;
  }

}


