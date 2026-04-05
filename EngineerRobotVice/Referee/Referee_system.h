#ifndef __REFEREE_SYSTEM_H
#define __REFEREE_SYSTEM_H
#include "stm32f4xx_hal.h"
#include "Referee_TRX.h"
#include "crc.h"
#include <string.h>
//#include "VT13_rc_ctrl.h"



void Referee_system_config(UART_HandleTypeDef *huart);
void IT_config(UART_HandleTypeDef *huart);

_Bool Referee_raed_data(uint8_t *Referee_Data);

void Referee_USART_Process(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_usart_rx);
void IT_Process(UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_usart_rx);
#define Referee_Buffer_Length  					 200
/*   帧头    */
#define Referee_Frame_Header_SOF 				 0XA5


//帧头格式
typedef enum
{
	SOF          = 0,//起始位
	DATA_LENGTH  = 1,//帧内数据长度,根据这个来获取数据长度
	SEQ          = 3,//包序号
	CRC8         = 4 //CRC8	
}	Referee_frame_header;

typedef __packed struct
{
	uint8_t  SOF;
	uint16_t DataLength;
	uint8_t  Seq;
	uint8_t  CRC8;
	
}xFrameHeader;


/*     Cmd_ID     */

//命令码 ID
typedef enum
{
	ID_game_status      = 0x0001,
	ID_game_result      = 0x0002,
	ID_game_robot_HP    = 0x0003,//比赛机器人存活数据
	
	ID_event_data  									= 0x0101,//场地事件数据 
	ID_supply_projectile_action   	= 0x0102,//场地补给站动作标识数据
	ID_referee_warm 								= 0x0104,//裁判系统警告数据
	ID_dart_remaining_time 					= 0x0105,//飞镖发射口倒计时
	
	ID_robot_status    				= 0x0201,//机器人状态数据
	ID_power_heat_data    		= 0x0202,//实时功率热量数据
	ID_robot_pos        			= 0x0203,//机器人位置数据
	ID_buff										= 0x0204,//机器人增益数据
	ID_air_support_data				= 0x0205,//空中机器人能量状态数据
	ID_robot_hurt							= 0x0206,//伤害状态数据
	ID_shoot_data							= 0x0207,//实时射击数据
	ID_bullet_remaining  		  = 0x0208,//剩余发射数和剩余金币
	ID_rfid_status						= 0x0209,//机器人RFID状态，1Hz
	
	ID_dart_client_cmd        = 0x020A,//飞镖机器人客户端指令书, 10Hz
  ID_ground_robot_position	= 0x020B,//场地机器人位置坐标 
	ID_radar_mark_data				= 0x020C,//场地机器人被标记进度
	
	ID_robot_interactive_header_data = 0x0301,//机器人交互数据，——发送方触发——发送 10Hz
	
	ID_controller_interactive_header_data = 0x0302,//自定义控制器交互数据接口，通过——客户端触发——发送 30Hz
	ID_map_interactive_header_data        = 0x0303,//客户端小地图交互数据，——触发发送——
	ID_map_command				                = 0x0304,//键盘、鼠标信息，通过——图传串口——发送
	ID_map_robot_data			                = 0x0305,//选手端小地图接收雷达数据，频率上限为 10Hz
	
	ID_map_data						                = 0x0307,//选手端小地图接收哨兵数据，频率上限为 1Hz
	ID_custom_info      				          = 0x0308 //选手端小地图接收机器人数据，频率上限为 3Hz	
}CmdID;


/* ID: 0x0001  Byte:  11    比赛状态数据 */
typedef __packed struct 
{ 
	uint8_t game_type : 4;      //bit 0-3：比赛类型
	uint8_t game_progress : 4;  //bit 4-7：当前比赛阶段 0：未开始比赛 1：准备阶段 2：十五秒裁判系统自检阶段 3：五秒倒计时 4：比赛中 5：比赛结算中
	uint16_t stage_remain_time; //当前阶段剩余时间
  uint64_t SyncTimeStamp;     //UNIX 时间，当机器人正确连接到裁判系统的 NTP 服务器后生效
} ext_game_staus_t; 
	
/* ID: 0x0002  Byte:  1    比赛结果数据 */
typedef __packed struct 
{ 
	uint8_t winner;  //0：平局  1：红方胜利  2：蓝方胜利
} ext_game_result_t; 

/* ID: 0x0003  Byte:  32    比赛机器人血量数据 */

//typedef __packed struct 
//{ 
//	uint16_t red_1_robot_HP;   
//	uint16_t red_2_robot_HP;  
//	uint16_t red_3_robot_HP;  
//	uint16_t red_4_robot_HP;  
//	uint16_t red_5_robot_HP;  
//	uint16_t red_7_robot_HP;  
//	uint16_t red_outpost_HP; 
//  uint16_t red_base_HP; 
//	
//	uint16_t blue_1_robot_HP;   
//	uint16_t blue_2_robot_HP;   
//	uint16_t blue_3_robot_HP;   
//	uint16_t blue_4_robot_HP;   
//	uint16_t blue_5_robot_HP;    
//	uint16_t blue_7_robot_HP; 
//	uint16_t blue_outpost_HP; 
//  uint16_t blue_base_HP;   
//}  ext_game_robot_HP_t; 

typedef __packed struct 
{ 
 uint16_t red_1_robot_HP; //英雄机器人血量
 uint16_t red_2_robot_HP; //工程机器人血量
 uint16_t red_3_robot_HP; //步兵机器人血量
 uint16_t red_4_robot_HP; //步兵机器人血量
 uint16_t reserved_one; 
 uint16_t red_7_robot_HP; //哨兵机器人血量
 uint16_t red_outpost_HP; //前哨站血量
 uint16_t red_base_HP;    //基地血量
 uint16_t blue_1_robot_HP; 
 uint16_t blue_2_robot_HP; 
 uint16_t blue_3_robot_HP; 
 uint16_t blue_4_robot_HP; 
 uint16_t reserved_two; 
 uint16_t blue_7_robot_HP; 
 uint16_t blue_outpost_HP; 
 uint16_t blue_base_HP; 
}ext_game_robot_HP_t;


/* ID: 0x0101  Byte:  4    场地事件数据 */
typedef __packed struct 
{ 
	uint32_t event_type;
} ext_event_data_t; 

		//0：未占领/未激活
		//1：已占领/已激活

		//bit 0-2：
		//bit 0：己方与兑换区不重叠的补给区占领状态，1 为已占领
		//bit 1：己方与兑换区重叠的补给区占领状态，1 为已占领
		//bit 2：己方补给区的占领状态，1 为已占领（仅 RMUL 适用）

		//bit 3-5：己方能量机关状态
		//bit 3：己方小能量机关的激活状态，1 为已激活
		//bit 4：己方大能量机关的激活状态，1 为已激活

		//bit 5-6：己方中央高地的占领状态，1 为被己方占领，2 为被对方占领
		//bit 7-8：己方梯形高地的占领状态，1 为已占领
		//bit 9-17：对方飞镖最后一次击中己方前哨站或基地的时间（0-420，开局默认为 0）
		//bit 18-20：对方飞镖最后一次击中己方前哨站或基地的具体目标，开局默认为 0，1 为击中前哨站，2 为击中基地固定目标，3 为击中基地随机固定目标，4 为击中基地随机移动目标
		//bit 21-22：中心增益点的占领状态，0 为未被占领，1 为被己方占领，2为被对方占领，3 为被双方占领。（仅 RMUL 适用）
		//bit 23-31：保留位


///* ID: 0x0102  Byte:  4    场地补给站动作标识数据 */
//typedef __packed struct 
//{ 
//	uint8_t supply_projectile_id;
//	uint8_t supply_robot_id;
//	uint8_t supply_projectile_step;
//  uint8_t supply_projectile_num;
//}ext_supply_projectile_action_t; 

/* ID: 0x0104  Byte: 2   裁判系统警告信息 */
typedef __packed struct 
{ 
  uint8_t level;        //己方最后一次受到判罚的等级： 1：双方黄牌 2：黄牌 3：红牌 4：判负
	uint8_t foul_robot_id;//己方最后一次受到判罚的违规机器人 ID。（如红 1 机器人 ID 为 1，蓝1 机器人 ID 为 101） 判负和双方黄牌时，该值为 0
	uint8_t count; 				//己方最后一次受到判罚的违规机器人对应判罚等级的违规次数。（开局默认为 0。）
}ext_referee_warm_t;  

/* ID: 0x0105  Byte:1  飞镖发射口倒计时 */
typedef __packed struct 
{ 
	uint8_t dart_remaining_time;
	uint16_t dart_info;
}  ext_dart_remaining_time_t; 

/* ID: 0X0201  Byte: 27    机器人状态数据 */
typedef __packed struct
{ 
	uint8_t robot_id;     //机器人ID，可用来校验发送
	uint8_t robot_level;  //1一级，2二级，3三级
	uint16_t current_HP;  //机器人剩余血量
	uint16_t maximum_HP;  //机器人满血量
	
  uint16_t shooter_barrel_cooling_value;//机器人射击热量每秒冷却值
	uint16_t shooter_barrel_heat_limit;   //机器人射击热量上限
	uint16_t chassis_power_limit;         //机器人底盘功率上限
	
	uint8_t mains_power_gimbal_output  : 1;  
	uint8_t mains_power_chassis_output : 1;
	uint8_t mains_power_shooter_output : 1; 
//	电源管理模块的输出情况：
// bit 0：gimbal  口输出，0 为无输出，1 为 24V 输出
// bit 1：chassis 口输出，0 为无输出，1 为 24V 输出
// bit 2：shooter 口输出，0 为无输出，1 为 24V 输出
} ext_robot_status_t;


/* ID: 0X0202  Byte: 16    实时功率热量数据 */

//typedef __packed struct 
//{ 
//	uint16_t chassis_volt;    //电管电压
//	uint16_t chassis_current;	//电管电流
//	float		 chassis_power;   //瞬时功率 
//	uint16_t chassis_power_buffer;//60焦耳缓冲能量
//	uint16_t shooter_heat0;//17mm
//	uint16_t shooter_heat1;  
//	uint16_t mobile_shooter_heat2; 
//} ext_power_heat_data_t; 

typedef __packed struct 
{ 
 uint16_t reserved_one;
 uint16_t reserved_two; 
 float    reserved_three; 
 uint16_t buffer_energy; //缓冲能量（单位：J）
 uint16_t shooter_17mm_1_barrel_heat; //第 1 个 17mm 发射机构的射击热量
 uint16_t shooter_17mm_2_barrel_heat; //第 2 个 17mm 发射机构的射击热量
 uint16_t shooter_42mm_barrel_heat;   //42mm 发射机构的射击热量
}ext_power_heat_data_t;

/* ID: 0x0203  Byte: 16    机器人位置数据 */

//typedef __packed struct 
//{   
//	float x;
//	float y;
//	float z;
//	float yaw;
//} ext_robot_pos_t;

typedef __packed struct 
{
 float x; 
 float y; 
 float angle; 
}ext_robot_pos_t;

/* ID: 0x0204  Byte:  1    机器人增益数据 */

//typedef __packed struct 
//{ 
//	uint8_t recovery_buff;
//	uint8_t cooling_buff;
//	uint8_t defence_buff;
//	uint8_t vulnerability_buff;
//	uint16_t attack_buff; 
//} ext_buff_t; 

typedef __packed struct 
{ 
 uint8_t recovery_buff; 
 uint8_t cooling_buff; 
 uint8_t defence_buff; 
 uint8_t vulnerability_buff; 
 uint16_t attack_buff; 
 uint8_t remaining_energy; //机器人剩余能量值反馈
}ext_buff_t;

///* ID: 0x0205  Byte:  1    空中机器人能量状态数据 */
//typedef __packed struct 
//{ 
//  uint8_t airforce_status;
//	uint8_t time_remain;
//} ext_air_support_data_t; 

/* ID: 0x0206  Byte:  1    伤害状态数据 */
typedef __packed struct 
{ 
	uint8_t armor_id  : 4; 
	uint8_t hurt_type : 4; 
} ext_robot_hurt_t; 

/* ID: 0x0207  Byte:  7    实时射击数据 */
typedef __packed struct 
{ 
	uint8_t bullet_type; 
  uint8_t shooter_id;  //发射机构是17还是42
	uint8_t bullet_freq;   
	float bullet_speed;  
} ext_shoot_data_t; 


/* ID: 0x0208  Byte:  6    剩余发射数和剩余金币数 */
typedef __packed struct 
{ 
  uint16_t bullet_remaining_num_17mm;
  uint16_t bullet_remaining_num_42mm;
  uint16_t coin_remaining_num;//金币剩余
}  ext_bullet_remaining_t; 

/* ID: 0x0209  Byte:  4 	机器人RFID状态 */
typedef __packed struct
{
	uint32_t rfid_status;
} rfid_status_t;

/* ID: 0x020A  Byte:  6 	飞镖机器人状态 */
typedef __packed struct
{
 uint8_t dart_launch_opening_status;
 uint8_t reserved;
 uint16_t target_change_time;
 uint16_t latest_launch_cmd_time;
}dart_client_cmd_t;

/* ID: 0x020B  Byte:  40 	场地机器人位置坐标 */
typedef __packed struct
{
 float hero_x;
 float hero_y;
 float engineer_x;
 float engineer_y;
 float standard_3_x;
 float standard_3_y;
 float standard_4_x;
 float standard_4_y;
 float reserved_one;
 float reserved_two;
}ext_ground_robot_position_t;

/* ID: 0x020C  Byte:  6 	场地机器人被标记进度 */

//typedef __packed struct
//{
// uint8_t mark_hero_progress;
// uint8_t mark_engineer_progress;
// uint8_t mark_standard_3_progress;
// uint8_t mark_standard_4_progress;
// uint8_t mark_standard_5_progress;
// uint8_t mark_sentry_progress;
//}ext_radar_mark_data_t;

typedef __packed struct
{
 uint8_t mark_progress;
}ext_radar_mark_data_t;

/* ID: 0x020D  Byte:  4 	哨兵兑换的发弹量，兑换发弹量的次数，兑换血量的次数 */
typedef __packed struct
{
 uint32_t sentry_info; 
 uint16_t sentry_info_2;
}sentry_info_t;

/* ID: 0x020E  Byte:  1 	雷达是否拥有触发双倍易伤的机会 */
typedef __packed struct
{
 uint8_t radar_info;
}radar_info_t;

/* 
	
	 机器人交互数据通过常规链路发送，其数据段包含一个统一的数据段头结构。

   数据段头结构包括内容 ID、发送者和接收者的 ID、内容数据段。

   机器人交互数据包的总长不超过 127 个字节，减去 frame_header、cmd_id 和 frame_tail 的 9 个字节
   以及数据段头结构的 6 个字节，故机器人交互数据的内容数据段最大为 112 个字节。

   每 1000 毫秒，英雄、工程、步兵、空中机器人、飞镖能够接收数据的上限为 3720 字节，雷达和哨兵机器
   人能够接收数据的上限为 5120 字节。

   由于存在多个内容 ID，但整个 cmd_id 上行频率最大为 30Hz，请合理安排带宽。

	机器人 ID：

			红方
	1						英雄
	2						工程
	3、4、5			步兵
	6						空中
	7						哨兵
	8  					飞镖
	9						雷达
	10					前哨站
	11					基地
	
			蓝方
	101							英雄
	102							工程
	103、104、105		步兵
	106							空中
	107							哨兵
	108  						飞镖
	109							雷达
	110							前哨站
	111							基地
	
	
	客户端 ID： 
	0x0101 为英雄操作手客户端( 红) ；
	0x0102 ，工程操作手客户端 ((红 )；
	0x0103/0x0104/0x0105，步兵操作手客户端(红)；
	0x0106，空中操作手客户端((红)； 
	0x0111，英雄操作手客户端(蓝)；
	0x0112，工程操作手客户端(蓝)；
	0x0113/0x0114/0x0115，操作手客户端步兵(蓝)；
	0x0116，空中操作手客户端(蓝)。 
*/

enum judge_robot_ID{
	hero_red       = 1,
	engineer_red   = 2,
	infantry3_red  = 3,
	infantry4_red  = 4,
	infantry5_red  = 5,
	plane_red      = 6,
	
	
	hero_blue      = 101,
	engineer_blue  = 102,
	infantry3_blue = 103,
	infantry4_blue = 104,
	infantry5_blue = 105,
	plane_blue     = 106,
};

/* 交互数据接收信息：0x0301  */
typedef __packed struct 
{ 
	uint16_t data_cmd_id;    
	uint16_t send_ID;    
	uint16_t receiver_ID; 
} ext_student_interactive_header_data_t; 



typedef struct{
	uint16_t teammate_hero;
	uint16_t teammate_engineer;
	uint16_t teammate_infantry3;
	uint16_t teammate_infantry4;
	uint16_t teammate_infantry5;
	uint16_t teammate_plane;
	uint16_t teammate_sentry;
	
	uint16_t client_hero;
	uint16_t client_engineer;
	uint16_t client_infantry3;
	uint16_t client_infantry4;
	uint16_t client_infantry5;
	uint16_t client_plane;
} ext_interact_id_t;

typedef __packed struct
{
	int16_t mouse_x;
	int16_t mouse_y;
	int16_t mouse_z;
	int8_t left_button_down;
	int8_t right_button_down;
	uint16_t keyboard_value;
	uint16_t reserved;
}ext_remote_control_t;

//通信协议格式
typedef enum  
{
	
	FRAME_HEADER         = 0,
	CMD_ID               = 5,
	DATA                 = 7,
	 
}CommunicationFrameOffset;

//通信协议中的长度
typedef enum
{
	/* Std */
	LEN_Heder 	                  		= 5,	// 帧头长度
	LEN_Cmd_ID 		                    = 2,	// 命令码长度
	LEN_Tail 	                 			  = 2,	// 帧尾CRC16
	/* Ext */  

	LEN_game_staus       							= 11,	//0x0001
	LEN_game_result       						= 1,	//0x0002
	LEN_game_robot_survivors       		= 32,	//0x0003  比赛机器人血量数据
	
	LEN_event_data  									= 4,	//0x0101  场地事件数据 
//	LEN_supply_projectile_action      = 4,	//0x0102	场地补给站动作标识数据
	LEN_supply_warm        						= 3,  //0x0104	裁判系统警告
	LEN_missile_shoot_time 						= 3,  //0x0105  飞镖发射口倒计时
	
	LEN_robot_staus    								= 13,	//0x0201	机器人状态数据
	LEN_power_heat_data   						= 16,	//0x0202	实时功率热量数据
	LEN_robot_pos        							= 16,	//0x0203	机器人位置数据
	LEN_buff        									=  7,	//0x0204	机器人增益数据
//	LEN_aerial_robot_energy        		=  2,	//0x0205	空中机器人能量状态数据
	LEN_robot_hurt        						=  1,	//0x0206	伤害状态数据
	LEN_shoot_data       							=  7,	//0x0207	实时射击数据
	LEN_bullet_remaining          		=  6, //0x0208	剩余发射数和剩余金币数
  
	LEN_rfid_status					        	= 4,	//0x0209  机器人RFID状态
	LEN_dart_client_directive        	= 6,  //0x020A  飞镖机器人状态
	LEN_ground_robot_position					= 40,	//0x020B	场地机器人位置坐标
	LEN_radar_mark_data								= 1,	//0x020C	场地机器人被标记进度
	
	LEN_remote_control								= 12	//0X304  	图传链路
}RefereeDataLength;

//裁判系统数据信息
typedef struct Referee_info_t {
	
	xFrameHeader 										FrameHeader;
	
	ext_game_staus_t 								GameStaus;				// 0x0001         比赛状态数据
	ext_game_result_t 							GameResult;				// 0x0002         比赛结果数据
	ext_game_robot_HP_t 						GameRobotHP;			// 0x0003         机器人血量数据
	
	ext_event_data_t								EventData;							// 0x0101 	场地事件数据
//	ext_supply_projectile_action_t	SupplyProjectileAction;	// 0x0102 	补给站动作标识
	ext_referee_warm_t							RefereeWarm;						// 0x0104 	裁判警告信息
	ext_dart_remaining_time_t				dart_remaining_time;		// 0x0105 	飞镖发射口倒计时
	
	ext_robot_status_t							GameRobotStaus;			// 0x0201       比赛机器人状态
	ext_power_heat_data_t						PowerHeatData;			// 0x0202       实时功率热量数据
	ext_robot_pos_t									RobotPos;						// 0x0203       机器人位置
	ext_buff_t											Buff;								// 0x0204   		机器人增益
//	ext_air_support_data_t					AerialRobotEnergy;	// 0x0205       空中机器人能量状态
	ext_robot_hurt_t								RobotHurt;					// 0x0206       伤害状态
	ext_shoot_data_t								ShootData;					// 0x0207       实时射击信息(射频  射速  子弹信息)
	ext_bullet_remaining_t					bullet_remaining;		// 0x0208	      子弹剩余发射数和剩余金币
	rfid_status_t										rfid_status;				// 0x0209	      RFID信息
	dart_client_cmd_t           		dart_client;        // 0x020A       飞镖客户端
	ext_ground_robot_position_t			GroundRobotPosition;// 0x020B				场地机器人位置坐标
	ext_radar_mark_data_t						RadarMarkData;			// 0x020C				场地机器人被标记进度
	
	
	ext_remote_control_t						Remote_Control;			// 0x304				图传链路
	ext_interact_id_t								ids;								//与本机交互的机器人id
	uint16_t                        self_client;        //本机客户端
	
}Referee_info;

typedef struct
{
	uint16_t robot1;
	uint16_t robot2;
	uint16_t robot3;
	uint16_t robot4;
	uint16_t robot5;
}_enemy_hp;

uint8_t 	Get_Robot_ID(void);
uint16_t 	Get_Self_Client(void);
float 		Get_Referee_Chassis_Power(void);
float 		Get_Referee_Chassis_Max_Power(void);
uint16_t		Get_Refereet_Shoot_SpeedLimit(void);
uint16_t 	Get_Referee_Shoot_Heat(void);
int		 		Get_Referee_Residue_Shoot_Heat(void);
uint16_t 	Get_Referee_Chassis_Power_Buffer(void);
uint8_t 	Get_my_color(void);
_enemy_hp Get_Enemy_HP(_enemy_hp enemy_hp);
void Updata_RC(void);

extern Referee_info *Referee;
extern Referee_info REF;
extern Referee_info *REF_;
#define TRUE   1
#define FALSE  0
#endif
