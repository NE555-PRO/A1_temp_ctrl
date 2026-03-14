/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2025-12-12 15:59:20
 * @LastEditTime: 2026-03-10 15:27:36
 * @LastEditTime: 2026-03-10 15:27:36
 * @LastEditors: xiaenming
 */
#include "key_task.h"
#include "main.h"

#include "module.h"
#include "key.h"

#include "drv_data.h"
#include "dig_display_task.h"

static key_t set_key;
static key_t up_key;
static key_t down_key;

static void key_gpio_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /*Configure GPIO pin : PA3 (Set Key) */
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /*Configure GPIO pin : PB0 (Down Key) */
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static int set_key_Level(void)
{
    return (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == RESET) ? 1 : 0;
}

static int up_key_Level(void)
{
    return (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == RESET) ? 1 : 0;
}

static int down_key_Level(void)
{
    return (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == RESET) ? 1 : 0;
}

static void set_key_enevt(int type, unsigned int duration)
{
    if (type == KEY_LONG_DOWN)
    {
        drv_data.dev_start = !drv_data.dev_start;
        if (drv_data.dev_start == 1)
        {
            drv_data.display_mode = 1;
        }
    }
    else if (type == KEY_PRESS)
    {
    }
}
static void up_key_enevt(int type, unsigned int duration)
{
    if (drv_data.dev_start == 0)
        return;

    if (type == KEY_PRESS)
    {
        time_rest_temp_display();
        if (drv_data.display_mode != 2)
        {
            drv_data.display_mode = 2;
            return;
        }

        drv_param.temp_set += 50;

        if (drv_param.temp_set > 950)
            drv_param.temp_set = 950;
    }
}
static void down_key_enevt(int type, unsigned int duration)
{
    if (drv_data.dev_start == 0)
        return;
    if (type == KEY_PRESS)
    {
        time_rest_temp_display();
        if (drv_data.display_mode != 2)
        {
            drv_data.display_mode = 2;
            return;
        }

        if (drv_param.temp_set > 350)
            drv_param.temp_set -= 50;
    }
}

static void key_init(void)
{
    key_gpio_init();
    key_create(&set_key, set_key_Level, set_key_enevt);
    key_create(&up_key, up_key_Level, up_key_enevt);       /*创建上按键*/
    key_create(&down_key, down_key_Level, down_key_enevt); /*创建下按键*/
}
module_init("key_init", key_init);
