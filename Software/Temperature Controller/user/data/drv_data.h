/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2024-01-29 15:48:43
 * @LastEditTime: 2026-03-10 11:34:51
 * @LastEditors: xiaenming
 */
#ifndef _DRV_DATA_H_
#define _DRV_DATA_H_

#include "main.h"

#define USER_PARAM_ADDR 0x8005C00 /* flash 的最后1k空间 */

#define PARAM_VER 2

#pragma pack(1)
typedef struct
{
  uint16_t temp_set; /* 目标温度 0.1度*/

  uint8_t ver;
} drv_param_t;
#pragma pack()

typedef struct
{
  uint16_t temperature;     /* 温度 0.1度 */
  uint8_t dev_start : 1;    /* 设备状态 0-停止 1-运行 */
  uint8_t display_mode : 2; /* 显示模式 1-当前温度显示 2-设置温度 */
} drv_data_t;

extern drv_data_t drv_data;
extern drv_param_t drv_param;

void user_param_init(void);
void user_read_flash_param(void);
void user_write_flash_param(void);
#endif
