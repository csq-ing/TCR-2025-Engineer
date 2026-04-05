#ifndef BSP_GPIO_H
#define BSP_GPIO_H
#include "stm32f4xx_hal.h"
#include "gpio.h"
//#include "BSP_CAN.h"
#include "RemoteControl.h"


#define Sucker1Up 	HAL_GPIO_WritePin(Sucker1_GPIO_Port, Sucker1_Pin, GPIO_PIN_SET)
#define Sucker2Up 	HAL_GPIO_WritePin(Sucker2_GPIO_Port, Sucker2_Pin, GPIO_PIN_SET)
#define Sucker3Up 	HAL_GPIO_WritePin(Sucker3_GPIO_Port, Sucker3_Pin, GPIO_PIN_SET)

#define Sucker1Dowm 	HAL_GPIO_WritePin(Sucker1_GPIO_Port, Sucker1_Pin, GPIO_PIN_RESET)
#define Sucker2Dowm 	HAL_GPIO_WritePin(Sucker2_GPIO_Port, Sucker2_Pin, GPIO_PIN_RESET)
#define Sucker3Dowm 	HAL_GPIO_WritePin(Sucker3_GPIO_Port, Sucker3_Pin, GPIO_PIN_RESET)

#define MicroSwitch1 	HAL_GPIO_ReadPin(MicroSwitch1_GPIO_Port, MicroSwitch1_Pin)
#define MicroSwitch2 	HAL_GPIO_ReadPin(MicroSwitch2_GPIO_Port, MicroSwitch2_Pin)
//#define MicroSwitch3 	HAL_GPIO_ReadPin(MicroSwitch3_GPIO_Port, MicroSwitch3_Pin)
//#define MicroSwitch4 	HAL_GPIO_ReadPin(MicroSwitch4_GPIO_Port, MicroSwitch4_Pin)
//#define MicroSwitch5 	HAL_GPIO_ReadPin(GPIOC, MicroSwitch5_Pin)
//#define MicroSwitch6 	HAL_GPIO_ReadPin(GPIOB, MicroSwitch6_Pin)



//void AirpumpTurn_On(void);//气泵开启
//void AirpumpTurn_Off(void);//气泵关闭

void MicroSwitch(void);
void SuckerControl(void);


#endif

