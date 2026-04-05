#ifndef VT13_REMOTE_CONTROL_H
#define VT13_REMOTE_CONTROL_H

#include "stm32f4xx_hal.h"


#define RC_CH_VALUE_OFFSET      ((uint16_t)1024)

typedef __packed struct
{
        __packed struct
        {
                int16_t ch[4];
                uint8_t mode_sw;
								uint8_t stop;
								uint8_t left_button;//fn;
								uint8_t	right_button;
								int16_t wheel;
								uint8_t shutter;
        } rc;
        __packed struct
        {
                int16_t x;
                int16_t y;
                int16_t z;
                uint8_t press_l;
                uint8_t press_r;
								uint8_t middle;
        } mouse;
        __packed struct
        {
                uint16_t v;
        } key;
				uint16_t crc16;

} VT13_RC_ctrl_t;

void VT13_to_rc(volatile const uint8_t *VT13_buf, VT13_RC_ctrl_t *rc_ctrl);

extern VT13_RC_ctrl_t VT13_rc_ctrl;


#endif

