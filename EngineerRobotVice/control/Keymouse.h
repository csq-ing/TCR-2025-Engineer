#ifndef KEYMOUSE_H
#define KEYMOUSE_H
#include "stm32f4xx_hal.h  "
#include "RemoteControl.h"
#include "BSP_GPIO.h" 
#include "Chassis.h"
#include "Gimble.h"
#include "VisionGimble.h"
#include "transmission.h"


#include "stdbool.h"

 
// 防抖动时间
#define Time 20

// 按键状态
// 按键状态
typedef enum {
    KEY_STATE_IDLE,      // 空闲状态
    KEY_STATE_DEBOUNCE,  // 防抖动状态
    KEY_STATE_CONFIRM    // 确认状态
} KeyState;
//typedef enum{
//	KEY_LONG,
//	KEY_SHORT
//}KeyLong;

// 按键数据结构
typedef struct {
//  KeyLong  Long;
	KeyState state;      // 当前状态
  uint32_t timestamp;  // 时间戳
	uint8_t OnOff;        //开关
	int16_t Data;
} KeyData;

void Keymouse(void);
void Key_ChassisSend(void);
void Key_GimbleSend(void);
void Key_VisionGimbleSend(void);
void KeyMouse_ChassisSend(void);
void Keymouse_RC(void);
void Keymouse_Transmission(void);

void Chassis_Make(uint8_t mode);



extern KeyData  SHIFTkey,CTRLkey,Zkey,Xkey,Ckey,Wkey,Akey,Skey,Dkey,Rkey,Fkey,Bkey, Gkey,Vkey,Qkey,Ekey;

typedef enum{
	Chassis,
	Gimble
}DBuff;


#endif


