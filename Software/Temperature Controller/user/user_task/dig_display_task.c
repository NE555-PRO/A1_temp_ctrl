/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2026-03-06 09:45:49
 * @LastEditTime: 2026-03-10 14:38:36
 * @LastEditors: xiaenming
 */
#include "dig_display_task.h"

#include "module.h"
#include "drv_data.h"
#include "soft_timer.h"
#include "param_save_task.h"

module_init("dig_gpio_init", dig_gpio_init);
task_register("dig_display", dig_display, 1);

static void display_timer_callback(void)
{
    drv_data.display_mode = 1;
    tiger_dev_param_save();
}

/* 定时恢复温度显示 */
void time_rest_temp_display(void)
{
    SoftTimer_CreateTimer(ONCE, 3000, display_timer_callback);
}

static void display_task(void)
{
    if (drv_data.dev_start == 0)
    {
        dig_display_str_off();
        dig_set_post(0);
        return;
    }

    if (drv_data.display_mode == 1)
    {
        dig_set_num(drv_data.temperature);
        dig_set_post(0x02);
    }
    else if (drv_data.display_mode == 2)
    {
        dig_display_set_temp(drv_param.temp_set / 10);
        dig_set_post(0);
    }
}
task_register("display_task", display_task, 106);
