#ifndef BSP_UART_H
#define BSP_UART_H
#include "stm32f4xx_hal.h"
#include "usart.h"
#include "RemoteControl.h"



typedef struct
{
	int16_t rc;
	int16_t gy;
} TIME;

union Shift{
	
  float Ang[4];
	uint8_t ang[16];

};

//void UART5_Init(void);
void USART2_Init(void);
void UART3_Init(void);

void IDLE_UART_IRQHandler(UART_HandleTypeDef *huart);


#endif


