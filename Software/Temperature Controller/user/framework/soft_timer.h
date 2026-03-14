/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2025-01-13 16:38:17
 * @LastEditTime: 2025-01-13 16:58:20
 * @LastEditors: xiaenming
 */
#ifndef _SOFT_TIMER_H_
#define _SOFT_TIMER_H_

#include "main.h"

#define SOFT_TIMER_MAX 3 // 定时器最大数量
/*******************************************************************************
数据类型定义
*******************************************************************************/
typedef enum
{
    ONCE,      // 单次执行
    CONTINUOUS // 连续执行
} SoftTimer_Mode_TypeDef;


typedef struct
{
    FunctionalState State;       // 定时器状态
    uint8_t Pend : 1;            // 定时器挂起标志
    SoftTimer_Mode_TypeDef Mode; // 执行模式
    uint32_t Duration;           // 定时时长
    void (*Callback)(void);      // 回调函数
    uint32_t Counter;            // 计数器
} SoftTimer_TypeDef;



void SoftTimer_Process(void);
void SoftTimer_SysTickHandler(void);
ErrorStatus SoftTimer_CreateTimer(SoftTimer_Mode_TypeDef mode, uint32_t duration, void (*Callback)(void));
ErrorStatus SoftTimer_DeleteTimer(void (*Callback)(void));
uint32_t SoftTimer_GetCounter(void (*Callback)(void));
int SoftTimer_isCreate(void (*Callback)(void));

#endif
