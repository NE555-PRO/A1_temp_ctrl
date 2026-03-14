/*
 * @Description: 
 * @Author: xiaenming
 * @Date: 2024-09-26 11:28:00
 * @LastEditTime: 2026-03-06 17:15:13
 * @LastEditors: xiaenming
 */
/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2024-01-29 15:48:43
 * @LastEditTime: 2025-08-26 09:56:26
 * @LastEditors: xiaenming
 */
#include "drv_data.h"

#include "drv_flash_py32_f0.h"

drv_param_t drv_param = {0};
drv_data_t drv_data = {.dev_start = 1};

void user_param_init(void)
{
    drv_param.ver = PARAM_VER;
    drv_param.temp_set = 550;
}

void user_read_flash_param(void)
{
    py32_flash_read(USER_PARAM_ADDR, (uint8_t *)&drv_param, sizeof(drv_param));

    if (drv_param.ver != PARAM_VER)
    {
        user_param_init();
        py32_flash_erase(USER_PARAM_ADDR, sizeof(drv_param));
        py32_flash_write(USER_PARAM_ADDR, (uint8_t *)&drv_param, sizeof(drv_param));
    }
}

void user_write_flash_param(void)
{
    py32_flash_erase(USER_PARAM_ADDR, sizeof(drv_param));
    py32_flash_write(USER_PARAM_ADDR, (uint8_t *)&drv_param, sizeof(drv_param));
}
