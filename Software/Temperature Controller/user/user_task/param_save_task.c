/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2025-09-01 15:33:31
 * @LastEditTime: 2026-03-06 17:15:42
 * @LastEditors: xiaenming
 */
#include "param_save_task.h"

#include "module.h"

#include "drv_data.h"


#define DEV_PAR_SAVE_BIT 0x01
static uint8_t flash_write_bit = 0; // 需要写入flash标志

static void param_save_task(void)
{
   if (flash_write_bit & DEV_PAR_SAVE_BIT)
   {
       user_write_flash_param();
       flash_write_bit &= ~DEV_PAR_SAVE_BIT;
   }
}
task_register("param_save_task", param_save_task, 452);

void tiger_dev_param_save(void)
{
   flash_write_bit |= DEV_PAR_SAVE_BIT;
}

driver_init("user_read_flash_param", user_read_flash_param);
