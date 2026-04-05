#ifndef BSP_UART_H
#define BSP_UART_H
#include "stm32f4xx_hal.h"
#include "usart.h"
#include "Chassis.h"
#include "RemoteControl.h"
#include <string.h>
#include "Referee_system.h"
//#include "VT13_rc_ctrl.h"
#include "transmission.h"






union Shift{
	
  float Ang[4];
	uint8_t ang[16];

};

void USART2_Init(void);
void IDLE_UART_IRQHandler(UART_HandleTypeDef *huart);
void uart_rx_idle_callback(UART_HandleTypeDef* huart);
void UART1_Init(void);
void UART6_Init(void);

static HAL_StatusTypeDef DMA_Start(DMA_HandleTypeDef *hdma, \
                            uint32_t SrcAddress, \
                            uint32_t DstAddress, \
                            uint32_t DataLength);

 
#endif



