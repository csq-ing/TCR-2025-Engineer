#ifndef _KEYMOUSE_H
#define _KEYMOUSE_H
#include "stm32f4xx_hal.h"

#include "RemoteControl.h"

#include "stdbool.h"


// 防抖动时间
#define Time 20

// 按键状态
typedef enum {
    KEY_STATE_IDLE,      // 空闲状态
    KEY_STATE_DEBOUNCE,  // 防抖动状态
    KEY_STATE_CONFIRM    // 确认状态
} KeyState;
typedef enum{
	KEY_LONG,
	KEY_SHORT
}KeyLong;

// 按键数据结构
typedef struct {
  KeyLong  Long;
	KeyState state;      // 当前状态
  uint32_t timestamp;  // 时间戳
} KeyData;



uint8_t Keymouse(void);
void KEY_EndEffector_Send(int16_t *RightSent,int16_t *LeftSent,int16_t *RollSent);
void KEY_LRE_Send(int16_t *ExtendSent,int16_t *LR_MoveSent);
void KEY_RobotArm_Send(uint8_t state,float *PitchSet,float *YawSet);
bool Debounce_Key(KeyData *key,uint8_t now_state);

#endif


