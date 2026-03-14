/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2026-03-06 14:59:53
 * @LastEditTime: 2026-03-10 11:48:24
 * @LastEditors: xiaenming
 */
#include "pid_task.h"

#include "pwm.h"
#include "module.h"
#include "pid.h"
#include "drv_data.h"

static void pid_init(void)
{
  user_pwm_init();

  if (HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1) != HAL_OK)
  {
    APP_ErrorHandler();
  }
  user_set_duty(0);

  PID_Init();
}

module_init("pwm_init", pid_init);

static uint16_t set_temp = 550;
static uint8_t pid_task_step = 0;
static void pid_task(void)
{
  switch (pid_task_step)
  {
  case 0:
    if (drv_data.dev_start == 1)
    {
      pid_task_step = 1;
    }
    break;

  case 1:
    if (drv_data.dev_start == 0)
    {
      user_set_duty(0);
      PID_Init();
      pid_task_step = 0;
    }
    else
    {
      user_set_duty(PID_realize(drv_param.temp_set, drv_data.temperature));
    }
    break;

  default:
    break;
  }
}
task_register("pid_task", pid_task, 503);
