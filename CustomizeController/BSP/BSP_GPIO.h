#ifndef BSP_GPIO_H
#define BSP_GPIO_H
#include "stm32f4xx_hal.h"
#include "gpio.h"

//#define Sucker1Up 	HAL_GPIO_WritePin(Sucker1_GPIO_Port, Sucker1_Pin, GPIO_PIN_SET);
//#define Sucker2Up 	HAL_GPIO_WritePin(Sucker2_GPIO_Port, Sucker2_Pin, GPIO_PIN_SET);
//#define Sucker3Up 	HAL_GPIO_WritePin(Sucker3_GPIO_Port, Sucker3_Pin, GPIO_PIN_SET);

//#define Sucker1Dowm 	HAL_GPIO_WritePin(Sucker1_GPIO_Port, Sucker1_Pin, GPIO_PIN_RESET);
//#define Sucker2Dowm 	HAL_GPIO_WritePin(Sucker2_GPIO_Port, Sucker2_Pin, GPIO_PIN_RESET);
//#define Sucker3Dowm 	HAL_GPIO_WritePin(Sucker3_GPIO_Port, Sucker3_Pin, GPIO_PIN_RESET);

//void AirpumpTurn_On(void);//气泵开启
//void AirpumpTurn_Off(void);//气泵关闭

void AirpumpTurn_Update(void);

#endif

