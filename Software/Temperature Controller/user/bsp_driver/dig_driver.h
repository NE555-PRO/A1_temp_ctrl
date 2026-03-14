/*
 * @Description: 
 * @Author: xiaenming
 * @Date: 2026-03-06 09:46:01
 * @LastEditTime: 2026-03-10 14:17:46
 * @LastEditors: xiaenming
 */
#ifndef _DIG_DRIVER_H_
#define _DIG_DRIVER_H_

#include "py32f0xx_hal.h"

void dig_gpio_init(void);
void dig_display(void);
void dig_set_num(uint16_t num);
void dig_display_str_off(void);
void dig_display_set_temp(uint16_t temp);
/*!
 * @brief   设置小数点位置
 * @param   post：bit1-1表示第1位小数点亮，bit2-1表示第2位小数点亮，bit3-1表示第3位小数点亮
 * @return 	NULL
 */
void dig_set_post(uint8_t post);

#endif


