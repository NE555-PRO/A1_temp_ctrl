/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2025-12-23 18:05:34
 * @LastEditTime: 2025-12-23 18:31:03
 * @LastEditors: xiaenming
 */
#include "filter.h"
#include <string.h>

/* 初始化 */
void filter_opt_init(MovingAverageOpt *opt, uint16_t *buff, uint16_t size)
{
    opt->buffer = buff;
    opt->size = size;
    opt->index = 0;
    opt->is_full = 0;
    opt->sum = 0;

    memset(opt->buffer, 0, size);
}

/**
 * @brief 优化的滑动平均滤波
 * @return 滤波结果（整数）
 */
int16_t filter_opt_update(MovingAverageOpt *filter, int16_t input)
{
    // 如果缓冲区已满，减去最旧数据
    if (filter->is_full)
    {
        filter->sum -= filter->buffer[filter->index];
    }

    // 存储新数据
    filter->buffer[filter->index] = input;
    filter->sum += input;

    // 更新索引
    filter->index++;
    if (filter->index >= filter->size)
    {
        filter->index = 0;
        filter->is_full = 1;
    }

    // 计算平均值
    uint8_t valid_count = filter->is_full ? filter->size : filter->index;
    if (valid_count == 0)
        return 0;

    return (int16_t)(filter->sum / valid_count);
}
