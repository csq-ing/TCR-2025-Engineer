/*
 * SoftSPI4.h
 *
 *  Created on: Nov 5, 2021
 *      Author: ITry
 */

#ifndef INC_SOFTSPI4_H_
#define INC_SOFTSPI4_H_

#include "stm32f4xx_hal.h"

#define SetSoftSPI4CS() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET)
#define ClrSoftSPI4CS() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET)

uint8_t SPI4_Read_OneByte(void);
void SPI4_Write_OneByte(uint8_t u8_writedata);

#endif /* INC_SOFTSPI4_H_ */
