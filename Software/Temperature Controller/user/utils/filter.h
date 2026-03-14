/*
 * @Description: 
 * @Author: xiaenming
 * @Date: 2025-12-23 18:05:34
 * @LastEditTime: 2025-12-23 18:23:08
 * @LastEditors: xiaenming
 */
#ifndef _FILTER_H_
#define _FILTER_H_


#include "main.h"

#define FILTER_LEN 10

typedef struct {
    uint16_t *buffer;      // 动态分配的缓冲区
    uint8_t size;         // 窗口大小
    uint8_t index;        // 当前索引
    uint8_t is_full;      // 缓冲区是否已满
    int32_t sum;          // 当前和
} MovingAverageOpt;

void filter_opt_init(MovingAverageOpt *opt, uint16_t *buff, uint16_t size);
int16_t filter_opt_update(MovingAverageOpt *filter, int16_t input);
#endif


