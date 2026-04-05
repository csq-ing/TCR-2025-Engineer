#include "Referee_system.h"


_Bool Refree_Flag = 0,Determine=0;
uint8_t Referee_Buffer[Referee_Buffer_Length] = {0};
uint8_t IT_Buffer[Referee_Buffer_Length] = {0};
Referee_info REF;
Referee_info *REF_ = &REF;
void IT_Process(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_usart_rx)
{
	HAL_DMA_Abort(hdma_usart_rx);
	Referee_raed_data(IT_Buffer);
//	if(System_State->Control_State == IT){
//		Updata_RC();
//	}
  HAL_UART_Receive_DMA(huart, IT_Buffer, Referee_Buffer_Length);
}

void Referee_USART_Process(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_usart_rx)
{
	HAL_DMA_Abort(hdma_usart_rx);
	Referee_raed_data(Referee_Buffer);
  HAL_UART_Receive_DMA(huart, Referee_Buffer, Referee_Buffer_Length);
}

void Referee_system_config(UART_HandleTypeDef *huart)
{
	__HAL_UART_ENABLE_IT(huart, UART_IT_IDLE);
	HAL_UART_Receive_DMA(huart, Referee_Buffer, Referee_Buffer_Length);
}

void IT_config(UART_HandleTypeDef *huart)
{
	__HAL_UART_ENABLE_IT(huart, UART_IT_IDLE);
	HAL_UART_Receive_DMA(huart, IT_Buffer, Referee_Buffer_Length);
}

void Determine_ID(void)//判断自己是哪个队伍
{
	if(REF.GameRobotStaus.robot_id < 10)//本机器人的ID，红方
	{ 
		REF.ids.teammate_hero 		 	= 1;
		REF.ids.teammate_engineer   = 2;
		REF.ids.teammate_infantry3  = 3;
		REF.ids.teammate_infantry4  = 4;
		REF.ids.teammate_infantry5  = 5;
		REF.ids.teammate_plane			= 6;
		REF.ids.teammate_sentry		 	= 7;
		
		REF.ids.client_hero 		  = 0x0101;
		REF.ids.client_engineer  	= 0x0102;
		REF.ids.client_infantry3 	= 0x0103;
		REF.ids.client_infantry4 	= 0x0104;
		REF.ids.client_infantry5 	= 0x0105;
		REF.ids.client_plane		  = 0x0106;
		
		if     (REF.GameRobotStaus.robot_id == hero_red)//不断刷新放置在比赛中更改颜色
			REF.self_client = REF.ids.client_hero;
		else if(REF.GameRobotStaus.robot_id == engineer_red)
			REF.self_client = REF.ids.client_engineer;
		else if(REF.GameRobotStaus.robot_id == infantry3_red)
			REF.self_client = REF.ids.client_infantry3;
		else if(REF.GameRobotStaus.robot_id == infantry4_red)
			REF.self_client = REF.ids.client_infantry4;
		else if(REF.GameRobotStaus.robot_id == infantry5_red)
			REF.self_client = REF.ids.client_infantry5;
		else if(REF.GameRobotStaus.robot_id == plane_red)
			REF.self_client = REF.ids.client_plane;
		Determine = 1;
	}
	else //蓝方
	{
		REF.ids.teammate_hero 		 	= 101;
		REF.ids.teammate_engineer   = 102;
		REF.ids.teammate_infantry3  = 103;
		REF.ids.teammate_infantry4  = 104;
		REF.ids.teammate_infantry5  = 105;
		REF.ids.teammate_plane		 	= 106;
		REF.ids.teammate_sentry		 	= 107;
		
		REF.ids.client_hero 		  	= 0x0165;
		REF.ids.client_engineer  		= 0x0166;
		REF.ids.client_infantry3 		= 0x0167;
		REF.ids.client_infantry4 		= 0x0168;
		REF.ids.client_infantry5 		= 0x0169;
		REF.ids.client_plane		  	= 0x016A;
		
		if     (REF.GameRobotStaus.robot_id == hero_blue)
			REF.self_client = REF.ids.client_hero;
		else if(REF.GameRobotStaus.robot_id == engineer_blue)
			REF.self_client = REF.ids.client_engineer;
		else if(REF.GameRobotStaus.robot_id == infantry3_blue)
			REF.self_client = REF.ids.client_infantry3;
		else if(REF.GameRobotStaus.robot_id == infantry4_blue)
			REF.self_client = REF.ids.client_infantry4;
		else if(REF.GameRobotStaus.robot_id == infantry5_blue)
			REF.self_client = REF.ids.client_infantry5;
		else if(REF.GameRobotStaus.robot_id == plane_blue)
			REF.self_client = REF.ids.client_plane;
		
		Determine = 0;
	}
}

_Bool Referee_raed_data(uint8_t *Referee_Data)
{
	_Bool referee_data_RF = FALSE;	//数据正确与否标志,每次调用读取裁判系统数据函数都先默认为错误
	
	uint16_t referee_data_lenth;	//统计一帧数据长度 
	
	int CmdID = 0;//数据命令码解析
	
	if(Referee_Data == NULL)
	{
		return -1;
	}
	
	memcpy(&REF.FrameHeader,Referee_Data,LEN_Heder);  //储存帧头数据
	
	if(REF.FrameHeader.SOF == Referee_Frame_Header_SOF)				//判断帧头是否为0xa5
	{
		if(Verify_CRC8_Check_Sum(Referee_Data, LEN_Heder) == TRUE)		//帧头CRC校验
		{
			referee_data_lenth = LEN_Heder + LEN_Cmd_ID + Referee_Data[DATA_LENGTH] + LEN_Tail;	//统计一帧数据长度,用于CR16校验
			
			if(Verify_CRC16_Check_Sum(Referee_Data,referee_data_lenth) == TRUE)//帧尾CRC16校验
			{
				referee_data_RF = TRUE; //数据可用
				
				CmdID = (Referee_Data[6] << 8 | Referee_Data[5]);//解析数据命令码,将数据拷贝到相应结构体中(注意拷贝数据的长度)
				switch(CmdID)
				{
					
					case ID_game_status:   							 //0x0001 	比赛状态数据
							 memcpy(&REF.GameStaus, (Referee_Data + DATA), LEN_game_staus);
							 break;
					
					case ID_game_result:   							 //0x0002		比赛结果数据
							 memcpy(&REF.GameResult, (Referee_Data + DATA), LEN_game_result);
							 break;
					
					case ID_game_robot_HP: 							 //0x0003		机器人血量数据
							 memcpy(&REF.GameRobotHP, (Referee_Data + DATA), LEN_game_robot_survivors);
							 break;
					
	/*1*/		case ID_event_data:    							 //0x0101		场地事件数据
							 memcpy(&REF.EventData, (Referee_Data + DATA), LEN_event_data);
							 break;
					
//					case ID_supply_projectile_action:    //0x0102		补给站动作标识
//							 memcpy(&REF.SupplyProjectileAction, (Referee_Data + DATA), LEN_supply_projectile_action);
//							 break;
					
					case ID_referee_warm:   						 //0x0104		裁判警告信息
							 memcpy(&REF.RefereeWarm, (Referee_Data + DATA), LEN_supply_warm);
							 break;
					
					case ID_dart_remaining_time:   			 //0x0105		飞镖发射口倒计时
							 memcpy(&REF.dart_remaining_time, (Referee_Data + DATA), LEN_missile_shoot_time);
							 break;
					
	/*2*/		case ID_robot_status:   				 		 //0x0201		比赛机器人状态
               Determine_ID();//判断自己是哪个队伍
							 Referee_Update(GameRobotStat_ID); //用于判断是否成功接收裁判系统的数据
							 memcpy(&REF.GameRobotStaus, (Referee_Data + DATA), LEN_robot_staus);
							 break;
				
					case ID_power_heat_data:   					 //0x0202		实时功率热量数据
							 Referee_Update(PowerHeatData_ID); //用于判断是否成功接收裁判系统的数据
							 memcpy(&REF.PowerHeatData, (Referee_Data + DATA), LEN_power_heat_data);
							 break;
					
					case ID_robot_pos:   								 //0x0203		机器人位置
							 memcpy(&REF.RobotPos, (Referee_Data + DATA), LEN_robot_pos);
							 break;
					
					case ID_buff:   										 //0x0204		机器人增益
							 memcpy(&REF.Buff, (Referee_Data + DATA), LEN_buff);
							 break;
					
//					case ID_air_support_data:   				 //0x0205		空中机器人能量状态
//							 memcpy(&REF.AerialRobotEnergy, (Referee_Data + DATA), LEN_aerial_robot_energy);
//							 break;
					
					case ID_robot_hurt:      						 //0x0206		伤害状态
							memcpy(&REF.RobotHurt, (Referee_Data + DATA), LEN_robot_hurt);
					/*写后续功能
							if(REF.RobotHurt.hurt_type == 0)//非装甲板离线造成伤害
							{	
								Hurt_Data_Update = TRUE;
							}//装甲数据每更新一次则判定为受到一次伤害			
					*/
							break;
					case ID_shoot_data:      						 //0x0207		实时射击信息(射频  射速  子弹信息)
							 Referee_Update(ShootSpeed_ID);
							 memcpy(&REF.ShootData, (Referee_Data + DATA), LEN_shoot_data);
					     break;	
					
					case ID_bullet_remaining:   			   //0x0208		子弹剩余发射数和剩余金币
							 memcpy(&REF.bullet_remaining, (Referee_Data + DATA), LEN_bullet_remaining);
							 break;
          
					case ID_rfid_status: 								 //0x0209		RFID信息
               memcpy(&REF.rfid_status, (Referee_Data+DATA), LEN_rfid_status);
               break;
					case ID_ground_robot_position: 			 //0x020B		场地机器人位置坐标
               memcpy(&REF.GroundRobotPosition, (Referee_Data+DATA), LEN_ground_robot_position);
               break;
					case ID_radar_mark_data: 						 //0x020C		场地机器人被标记进度
               memcpy(&REF.RadarMarkData, (Referee_Data+DATA), LEN_radar_mark_data);
               break;
					case ID_map_command:
							 memcpy(&REF.Remote_Control, (Referee_Data+DATA), LEN_remote_control);
               break;
					
				}
				
			}
		}
		//首地址加帧长度,指向CRC16下一字节,用来判断是否为0xA5,用来判断一个数据包是否有多帧数据
		if(*(Referee_Data + sizeof(xFrameHeader) + LEN_Cmd_ID + REF.FrameHeader.DataLength + LEN_Tail) == 0xA5)
		{
			//如果一个数据包出现了多帧数据,则再次读取
			Referee_raed_data(Referee_Data + sizeof(xFrameHeader) + LEN_Cmd_ID + REF.FrameHeader.DataLength + LEN_Tail);
		}
	}
	return referee_data_RF;
}
/*机器人ID*/
uint8_t Get_Robot_ID(void)
{
  return REF.GameRobotStaus.robot_id;
}
/*客户端ID*/
uint16_t Get_Self_Client(void)
{
  return REF.self_client;
}
/*底盘功率*/
//float Get_Referee_Chassis_Power(void)
//{
//  return REF.PowerHeatData.chassis_power;
//}
/*底盘最大功率*/
float Get_Referee_Chassis_Max_Power(void)
{
  return REF.GameRobotStaus.chassis_power_limit;
}
/*底盘能量缓冲*/
//uint16_t Get_Referee_Chassis_Power_Buffer(void)
//{
//  return REF.PowerHeatData.chassis_power_buffer;
//}
/*射击热量上限*/
uint16_t Get_Refereet_Shoot_SpeedLimit(void)
{
  return REF.GameRobotStaus.shooter_barrel_heat_limit;
}
/*机器人射击热量*/
//uint16_t Get_Referee_Shoot_Heat(void)
//{
//  return REF.PowerHeatData.shooter_heat0;
//}
/*剩余热量*/
//int Get_Referee_Residue_Shoot_Heat(void)
//{
//  return (REF.GameRobotStaus.shooter_barrel_heat_limit - REF.PowerHeatData.shooter_heat0);
//}
/*颜色*/
uint8_t Get_my_color(void)
{
	return Determine;
}
/*敌人血量*/
_enemy_hp Get_Enemy_HP(_enemy_hp enemy_hp)
{
	if(!Determine)
	{
		enemy_hp.robot1 = REF.GameRobotHP.red_1_robot_HP;
		enemy_hp.robot2 = REF.GameRobotHP.red_2_robot_HP;
		enemy_hp.robot3 = REF.GameRobotHP.red_3_robot_HP;
		enemy_hp.robot4 = REF.GameRobotHP.red_4_robot_HP;
//		enemy_hp.robot5 = REF.GameRobotHP.red_5_robot_HP;
	}
	else
	{
		enemy_hp.robot1 = REF.GameRobotHP.blue_1_robot_HP;
		enemy_hp.robot2 = REF.GameRobotHP.blue_2_robot_HP;
		enemy_hp.robot3 = REF.GameRobotHP.blue_3_robot_HP;
		enemy_hp.robot4 = REF.GameRobotHP.blue_4_robot_HP;
//		enemy_hp.robot5 = REF.GameRobotHP.blue_5_robot_HP;
	}
	return enemy_hp;
}

/*图传链路*/
void Updata_RC(void)
{
//	RC_CtrlData->mouse.x = 	REF.Remote_Control.mouse_x;
//	RC_CtrlData->mouse.y = -REF.Remote_Control.mouse_y;
//	RC_CtrlData->mouse.z = 	REF.Remote_Control.mouse_z;
//	RC_CtrlData->mouse.press_l = REF.Remote_Control.left_button_down;
//	RC_CtrlData->mouse.press_r = REF.Remote_Control.right_button_down;
//	RC_CtrlData->kb.key_code = REF.Remote_Control.keyboard_value;
}

