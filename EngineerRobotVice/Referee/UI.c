#include "UI.h"

ui UI;
_enemy_hp enemy_hp;
uint8_t state_first_graphic=0;
uint8_t state_second_graphic=0;

int ui_stage = 0;
//************************************绘制象形*******************************/
ext_graphic_two_data_t image_graphic_circle;
ext_graphic_five_data_t SuckerFigure;
ext_graphic_seven_data_t DataFigure;

//ext_charstring_data_t tx_client_char;
void Figure_Graphic(graphic_data_struct_t* graphic,//最终要发出去的数组的数据段内容
									const char* name,
									uint32_t operate_tpye,
									uint32_t graphic_tpye,//绘制什么图像
									uint32_t layer,    
									uint32_t color,     
									uint32_t start_angle,  
									uint32_t end_angle,    
									uint32_t width,       
									uint32_t start_x,     
									uint32_t start_y,     
									int32_t radius,       
									int32_t end_x,          
									int32_t end_y)						
{
	for(char i=0;i<3;i++)
	{
		graphic->graphic_name[i] = name[i];	//字符索引
		graphic->operate_tpye = operate_tpye; //图层操作
		graphic->graphic_tpye = graphic_tpye;         //Char型
		graphic->layer        = layer;//都在第一层
		graphic->color        = color;//变色
		graphic->start_angle  = start_angle;
		graphic->end_angle    = end_angle;	
		graphic->width        = width;
		graphic->start_x      = start_x;
		graphic->start_y      = start_y;	
		graphic->radius = radius;
		graphic->end_x  = end_x;
		graphic->end_y  = end_y;
	}
}
 
ext_int_seven_data_t int_graphic;
ext_int_seven_data_t int_graphhic_seven;
void Int_Graphic(Int_data_struct_t* graphic,//最终要发出去的数组的数据段内容
									const char* name,
									uint32_t operate_tpye,
									uint32_t graphic_tpye,//绘制什么图像
									uint32_t layer,
									uint32_t color,
									uint32_t size,
									uint32_t details_b,
									uint32_t width,
									uint32_t start_x,
									uint32_t start_y,
									int number)							
{
	for(char i=0;i<3;i++)
	{
		graphic->graphic_name[i] = name[i];	//字符索引
		graphic->operate_tpye = operate_tpye; //图层操作
		graphic->graphic_tpye = graphic_tpye;         //Char型
		graphic->layer        = layer;//都在第一层
		graphic->color        = color;//变色
		graphic->size    			= size;
		graphic->details_b    = details_b;		
		graphic->width        = width;
		graphic->start_x      = start_x;
		graphic->start_y      = start_y;	
		graphic->number       = number;
	}
}

ext_charstring_data_t image_char1;
ext_charstring_data_t image_char2;
ext_charstring_data_t image_char3;



char rcmode[30]  	= {" rcmode"};
char keymode[30]        			= {" keymode"};   
char normalmode[30]    = {" normalmode"};

char preparemode[30]={"preparemode"};

char empty_line[30] = {"                              "};


char lowspeed[30]  	= {" lowspeed"};
char highspeed[30]     = {" highspeed"};   


char EndEffector[30]  	= {" EndEffectorAttention"};
char Exten[30]     = {" ExtenAttention"};   
char LR[30]={"LRAttention"};
char Lift[30]={"LiftAttention"};
char TSLift[30]={"TSLiftAttention"};



void Char_Graphic(ext_client_string_t* graphic,//最终要发出去的数组中的数据段内容
									const char* name,
									uint32_t operate_tpye,
									
									uint32_t layer,
									uint32_t color,
									uint32_t size,
									uint32_t length,
									uint32_t width,
									uint32_t start_x,
									uint32_t start_y,
									
									
									const char *character)//外部放入的数组
{
	graphic_data_struct_t *data_struct = &graphic->grapic_data_struct;
	for(char i=0;i<3;i++)
		data_struct->graphic_name[i] = name[i];	//字符索引
	data_struct->operate_tpye = operate_tpye; //图层操作
	data_struct->graphic_tpye = CHAR;         //Char型
	data_struct->layer = layer;//都在第零层
	data_struct->color = color;//都是白色
	data_struct->start_angle = size;
	data_struct->end_angle = length;	
	data_struct->width = width;
	data_struct->start_x = start_x;
	data_struct->start_y = start_y;	
	
	data_struct->radius = 0;
	data_struct->end_x = 0;
	data_struct->end_y = 0;
	memcpy(graphic->data,empty_line,19);
  memcpy(graphic->data,character,length);
}


extern uint8_t Ztemp,Xtemp,Ctemp;


void UI_Sucker_Update(void)
{
	
	if(mydata.pressure<-15)
		Figure_Graphic(&SuckerFigure.clientData[0],"S1",ui_stage,CIRCLE,0,YELLOW,0,0,20,40,820,12,0,0);	
	else if(Ztemp)	
		Figure_Graphic(&SuckerFigure.clientData[0],"S1",ui_stage,CIRCLE,0,GREEN,0,0,20,40,820,12,0,0);		
	else
		Figure_Graphic(&SuckerFigure.clientData[0],"S1",ui_stage,CIRCLE,0,ORANGE,0,0,20,40,820,12,0,0);

//	if(mydata.pressure>15)
//		Figure_Graphic(&SuckerFigure.clientData[1],"S2",ui_stage,CIRCLE,0,YELLOW,0,0,20,40,820,12,0,0);		
//	else 
		if(Xtemp)
		Figure_Graphic(&SuckerFigure.clientData[1],"S2",ui_stage,CIRCLE,0,GREEN,0,0,20,87,820,12,0,0);
	else
		Figure_Graphic(&SuckerFigure.clientData[1],"S2",ui_stage,CIRCLE,0,ORANGE,0,0,20,87,820,12,0,0);

//	if(mydata.pressure>15)
//		Figure_Graphic(&SuckerFigure.clientData[2],"S3",ui_stage,CIRCLE,0,YELLOW,0,0,20,135,820,12,0,0);
//	else 
		if(Ctemp)
		Figure_Graphic(&SuckerFigure.clientData[2],"S3",ui_stage,CIRCLE,0,GREEN,0,0,20,135,820,12,0,0);
	else
		Figure_Graphic(&SuckerFigure.clientData[2],"S3",ui_stage,CIRCLE,0,ORANGE,0,0,20,135,820,12,0,0);

}

void UI_Sucker_Data_Update(void)
{
	//帧头
	SuckerFigure.txFrameHeader.SOF = Referee_Frame_Header_SOF;
	SuckerFigure.txFrameHeader.DataLength = sizeof(ext_student_interactive_header_data_t) + sizeof(graphic_data_struct_t)*5;
	SuckerFigure.txFrameHeader.Seq = 0;//包序号
	memcpy(UI.CliendTxBuffer,&SuckerFigure.txFrameHeader,sizeof(xFrameHeader));
	Append_CRC8_Check_Sum(UI.CliendTxBuffer, sizeof(xFrameHeader));//头校验

	//命令码
	UI_Sucker_Update();
	SuckerFigure.CmdID = ID_robot_interactive_header_data;

	//数据段头结构
	SuckerFigure.dataFrameHeader.data_cmd_id = INTERACT_ID_draw_five_graphic;
	SuckerFigure.dataFrameHeader.send_ID     = REF.GameRobotStaus.robot_id;
	SuckerFigure.dataFrameHeader.receiver_ID = REF.self_client;

	//数据段
	memcpy(UI.CliendTxBuffer+LEN_Heder, (uint8_t*)&SuckerFigure.CmdID, LEN_Cmd_ID+SuckerFigure.txFrameHeader.DataLength);//加上命令码长度2

	//帧尾
	Append_CRC16_Check_Sum(UI.CliendTxBuffer,sizeof(SuckerFigure));

	if(HAL_UART_GetState(&huart1) != HAL_UART_STATE_BUSY_TX )

		HAL_UART_Transmit(&huart1,UI.CliendTxBuffer,sizeof(SuckerFigure),HAL_MAX_DELAY);
		
}

extern Motor_t RollMotor;

extern float LiftingLeftPosition;

void UI_Update(void)
{
	
//		Figure_Graphic(&DataFigure.clientData[0],"L1",ui_stage,LINE,0,GREEN,0,0, 15, 1675 ,630,0, 1675,730);      //   Roll 左

//		Figure_Graphic(&DataFigure.clientData[1],"L2",ui_stage,LINE,0,GREEN,0,0, 15, 1815 ,630 ,0, 1815,730);      //   Roll右

		Figure_Graphic(&DataFigure.clientData[2],"L3",ui_stage,LINE,0,GREEN,0,0, 15, 1745 ,350 ,0, 1745,650);      //竖   350
//																																																								
//	if(RollMotor.position>0)
//		Figure_Graphic(&DataFigure.clientData[3],"L4",ui_stage,LINE,0,PINK,0,0, 15, 1675 ,630+RollMotor.position*30 ,0, 1675,640+RollMotor.position*30);     //点
//	
//	else
//		Figure_Graphic(&DataFigure.clientData[3],"L4",ui_stage,LINE,0,PINK,0,0, 15, 1815 ,630-RollMotor.position*30 ,0, 1815,640-RollMotor.position*30);     //点
	
		Figure_Graphic(&DataFigure.clientData[4],"L5",ui_stage,LINE,0,PINK,0,0, 15, 1745 ,350-LiftingLeftPosition*2,0, 1745,360-LiftingLeftPosition*2);      //竖点
	
}

void UI_Data_Update(void)
{
	//帧头
	DataFigure.txFrameHeader.SOF = Referee_Frame_Header_SOF;
	DataFigure.txFrameHeader.DataLength = sizeof(ext_student_interactive_header_data_t) + sizeof(graphic_data_struct_t)*7;
	DataFigure.txFrameHeader.Seq = 0;//包序号
	memcpy(UI.CliendTxBuffer,&DataFigure.txFrameHeader,sizeof(xFrameHeader));
	Append_CRC8_Check_Sum(UI.CliendTxBuffer, sizeof(xFrameHeader));//头校验

	//命令码
	UI_Update();
	DataFigure.CmdID = ID_robot_interactive_header_data;

	//数据段头结构
	DataFigure.dataFrameHeader.data_cmd_id = INTERACT_ID_draw_five_graphic;
	DataFigure.dataFrameHeader.send_ID     = REF.GameRobotStaus.robot_id;
	DataFigure.dataFrameHeader.receiver_ID = REF.self_client;

	//数据段
	memcpy(UI.CliendTxBuffer+LEN_Heder, (uint8_t*)&DataFigure.CmdID, LEN_Cmd_ID+DataFigure.txFrameHeader.DataLength);//加上命令码长度2

	//帧尾
	Append_CRC16_Check_Sum(UI.CliendTxBuffer,sizeof(DataFigure));
		
	if(HAL_UART_GetState(&huart1) != HAL_UART_STATE_BUSY_TX )
	
		HAL_UART_Transmit(&huart1,UI.CliendTxBuffer,sizeof(DataFigure),HAL_MAX_DELAY);
	
}





void Line_Two(void)
{
	Figure_Graphic(&image_graphic_circle.clientData[0],"M0",ui_stage,LINE,0,YELLOW,0,0,2,1530,95,0,1200,550);
	Figure_Graphic(&image_graphic_circle.clientData[1],"M1",ui_stage,LINE,0,YELLOW,0,0,2,400,95,0,730,535);
		
}
void Updata_Image_Line_Two_Together(void)
{
		//帧头
		image_graphic_circle.txFrameHeader.SOF = Referee_Frame_Header_SOF;
		image_graphic_circle.txFrameHeader.DataLength = sizeof(ext_student_interactive_header_data_t) + sizeof(graphic_data_struct_t) * 2;
		image_graphic_circle.txFrameHeader.Seq = 0;//包序号
		memcpy(UI.CliendTxBuffer,&image_graphic_circle.txFrameHeader,sizeof(xFrameHeader));
		Append_CRC8_Check_Sum(UI.CliendTxBuffer, sizeof(xFrameHeader));//头校验

		//命令码
		image_graphic_circle.CmdID = ID_robot_interactive_header_data;

		//数据段头结构
		image_graphic_circle.dataFrameHeader.data_cmd_id = INTERACT_ID_draw_two_graphic;
		image_graphic_circle.dataFrameHeader.send_ID     = REF.GameRobotStaus.robot_id;
		image_graphic_circle.dataFrameHeader.receiver_ID =  REF.self_client;
	
		//数据段
		Line_Two();
		memcpy(UI.CliendTxBuffer+LEN_Heder, (uint8_t*)&image_graphic_circle.CmdID, LEN_Cmd_ID+image_graphic_circle.txFrameHeader.DataLength);//加上命令码长度2

		//帧尾
		Append_CRC16_Check_Sum(UI.CliendTxBuffer,sizeof(image_graphic_circle));
		
		if(HAL_UART_GetState(&huart1) != HAL_UART_STATE_BUSY_TX )
		
			HAL_UART_Transmit(&huart1,UI.CliendTxBuffer,sizeof(image_graphic_circle),HAL_MAX_DELAY);
}


extern uint8_t ControlMode;
extern int8_t MultipleTemp;

void Left_Colume1_Init(void)
{

		switch(ControlMode)
		{
			case RmoteControl: 
				
				Char_Graphic(&image_char1.clientData,"C1",ui_stage,0,YELLOW,20,strlen(rcmode),3,10,(1080*7/12),rcmode);
				
			break;
			
			case KeyMouse:
				
				Char_Graphic(&image_char1.clientData,"C1",ui_stage,0,YELLOW,20,strlen(keymode),3,10,(1080*7/12),keymode);
			
			break;
			
			case Prepare:
				
				Char_Graphic(&image_char1.clientData,"C1",ui_stage,0,YELLOW,20,strlen(preparemode),3,10,(1080*7/12),preparemode);
			
			break;
		}
		
}

void Updata_Colume1_Char_Together(void)
{
	
		//帧头
		image_char1.txFrameHeader.SOF = Referee_Frame_Header_SOF;
		image_char1.txFrameHeader.DataLength = sizeof(ext_student_interactive_header_data_t) + sizeof(ext_client_string_t);
		image_char1.txFrameHeader.Seq = 0;//包序号
		memcpy(UI.CliendTxBuffer,&image_char1.txFrameHeader,sizeof(xFrameHeader));
		Append_CRC8_Check_Sum(UI.CliendTxBuffer, sizeof(xFrameHeader));//头校验

		//命令码
		image_char1.CmdID = ID_robot_interactive_header_data;
		
		//数据段头结构
		image_char1.dataFrameHeader.data_cmd_id = INTERACT_ID_draw_char_graphic;
		image_char1.dataFrameHeader.send_ID     = REF.GameRobotStaus.robot_id;
		image_char1.dataFrameHeader.receiver_ID = REF.self_client;
		
		//数据段
		Left_Colume1_Init();
		memcpy(UI.CliendTxBuffer+LEN_Heder, (uint8_t*)&image_char1.CmdID, LEN_Cmd_ID+image_char1.txFrameHeader.DataLength);//加上命令码长度2
		
		//帧尾
		Append_CRC16_Check_Sum(UI.CliendTxBuffer,sizeof(image_char1));

		if(HAL_UART_GetState(&huart1) != HAL_UART_STATE_BUSY_TX )
		
			HAL_UART_Transmit(&huart1,UI.CliendTxBuffer,sizeof(image_char1),HAL_MAX_DELAY);
}


void Left_Colume2_Init(void)
{
		
		if(MultipleTemp==10)
		Char_Graphic(&image_char2.clientData,"C2",ui_stage,0,YELLOW,20,strlen(highspeed),2,10,(1080*8/12),highspeed);
		else if(MultipleTemp==5)
		Char_Graphic(&image_char2.clientData,"C2",ui_stage,0,YELLOW,20,strlen(lowspeed),2,10,(1080*8/12),lowspeed);

}

void Updata_Colume2_Char_Together(void)
{
	
		//帧头
		image_char2.txFrameHeader.SOF = Referee_Frame_Header_SOF;
		image_char2.txFrameHeader.DataLength = sizeof(ext_student_interactive_header_data_t) + sizeof(ext_client_string_t);
		image_char2.txFrameHeader.Seq = 0;//包序号
		memcpy(UI.CliendTxBuffer,&image_char2.txFrameHeader,sizeof(xFrameHeader));
		Append_CRC8_Check_Sum(UI.CliendTxBuffer, sizeof(xFrameHeader));//头校验

		//命令码
		image_char2.CmdID = ID_robot_interactive_header_data;
		
		//数据段头结构
		image_char2.dataFrameHeader.data_cmd_id = INTERACT_ID_draw_char_graphic;
		image_char2.dataFrameHeader.send_ID     = REF.GameRobotStaus.robot_id;
		image_char2.dataFrameHeader.receiver_ID = REF.self_client;
		
		//数据段
		Left_Colume2_Init();
		memcpy(UI.CliendTxBuffer+LEN_Heder, (uint8_t*)&image_char2.CmdID, LEN_Cmd_ID+image_char2.txFrameHeader.DataLength);//加上命令码长度2
		
		//帧尾
		Append_CRC16_Check_Sum(UI.CliendTxBuffer,sizeof(image_char2));
		
		if(HAL_UART_GetState(&huart1) != HAL_UART_STATE_BUSY_TX )
		
			HAL_UART_Transmit(&huart1,UI.CliendTxBuffer,sizeof(image_char2),HAL_MAX_DELAY);
}



extern uint8_t attention;
extern MOTOR Gimble_Lifting[2];
extern MOTOR Vision_Lifting;

void Left_Colume3_Init(void)
{
		
	 if((attention&1)||(attention>>1&1))
		 
		Char_Graphic(&image_char3.clientData,"C3",ui_stage,0,YELLOW,20,strlen(EndEffector),2,10,(1080*6/12),EndEffector);
	 
		else if(attention>>2&1)
			
		Char_Graphic(&image_char3.clientData,"C3",ui_stage,0,YELLOW,20,strlen(LR),2,10,(1080*6/12),LR);
		
		else if(attention>>3&1)
			
		Char_Graphic(&image_char3.clientData,"C3",ui_stage,0,YELLOW,20,strlen(Exten),2,10,(1080*5/12),Exten);
		
		
		else if((Gimble_Lifting[0].current<0&&Gimble_Lifting[0].speed==0)||(Gimble_Lifting[1].current>0&&Gimble_Lifting[1].speed==0))
			
		Char_Graphic(&image_char3.clientData,"C3",ui_stage,0,YELLOW,20,strlen(Lift),2,10,(1080*5/12),Lift);
		
		else if((Vision_Lifting.current>3800&&Vision_Lifting.speed<50)||(Vision_Lifting.current<-2000&&Vision_Lifting.speed==50))
			
		Char_Graphic(&image_char3.clientData,"C3",ui_stage,0,YELLOW,20,strlen(TSLift),2,10,(1080*5/12),TSLift);
		
		else
			
		Char_Graphic(&image_char3.clientData,"C3",DELETE,0,YELLOW,20,strlen(TSLift),2,10,(1080*5/12),TSLift);

}

void Updata_Colume3_Char_Together(void)
{
	
		//帧头
		image_char3.txFrameHeader.SOF = Referee_Frame_Header_SOF;
		image_char3.txFrameHeader.DataLength = sizeof(ext_student_interactive_header_data_t) + sizeof(ext_client_string_t);
		image_char3.txFrameHeader.Seq = 0;//包序号
		memcpy(UI.CliendTxBuffer,&image_char3.txFrameHeader,sizeof(xFrameHeader));
		Append_CRC8_Check_Sum(UI.CliendTxBuffer, sizeof(xFrameHeader));//头校验

		//命令码
		image_char3.CmdID = ID_robot_interactive_header_data;
		
		//数据段头结构
		image_char3.dataFrameHeader.data_cmd_id = INTERACT_ID_draw_char_graphic;
		image_char3.dataFrameHeader.send_ID     = REF.GameRobotStaus.robot_id;
		image_char3.dataFrameHeader.receiver_ID = REF.self_client;
		
		//数据段
		Left_Colume3_Init();
		memcpy(UI.CliendTxBuffer+LEN_Heder, (uint8_t*)&image_char3.CmdID, LEN_Cmd_ID+image_char3.txFrameHeader.DataLength);//加上命令码长度2
		
		//帧尾
		Append_CRC16_Check_Sum(UI.CliendTxBuffer,sizeof(image_char3));

		if(HAL_UART_GetState(&huart1) != HAL_UART_STATE_BUSY_TX )

			 HAL_UART_Transmit(&huart1,UI.CliendTxBuffer,sizeof(image_char3),HAL_MAX_DELAY);
		
}



void Image_Updata(void)
{
	
	switch(UI.time)
	{
		case 0:
			ui_stage = ADD;
			UI.time=1;
		break;

		case 1:
			UI_Data_Update();	
			UI.time=2;
		break;

		case 2:
			Updata_Colume1_Char_Together();
			Updata_Colume2_Char_Together();
			Updata_Colume3_Char_Together();
			UI.time=3;
		break;

		case 3:
			ui_stage = MODIFY;		 
			UI.time=4;
		break;

		case 4:
			UI_Data_Update();	
			UI.time=5;
		break;

		case 5:
			Updata_Colume1_Char_Together();
			Updata_Colume2_Char_Together();
			Updata_Colume3_Char_Together();
		UI.time=0;
		break;
				
	}
			UI_Sucker_Data_Update();
	
}




