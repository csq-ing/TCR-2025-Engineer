/*
 * SoftSPI3.h
 *
 *  Created on: Nov 5, 2021
 *      Author: ITry
 */

#ifndef INC_SOFTSPI3_H_
#define INC_SOFTSPI3_H_

#include "stm32f4xx_hal.h"

#define SetSoftSPI3CS() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET)
#define ClrSoftSPI3CS() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET)

uint8_t SPI3_Read_OneByte(void);
void SPI3_Write_OneByte(uint8_t u8_writedata);

#endif /* INC_SOFTSPI4_H_ */
