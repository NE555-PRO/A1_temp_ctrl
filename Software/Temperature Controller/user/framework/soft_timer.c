#include "soft_timer.h"

static SoftTimer_TypeDef SoftTimer[SOFT_TIMER_MAX];

/*******************************************************************************
 Function:      //
 Description:   //软定时器进程
                //查找挂起的定时器，执行回调函数
 Input:         //
 Output:        //
 Return:	//
 Others:        //
*******************************************************************************/
void SoftTimer_Process(void)
{
    unsigned char i = 0;
    for (i = 0; i < SOFT_TIMER_MAX; i++)
    {
        if (SoftTimer[i].Pend != 0)
        {
            SoftTimer[i].Pend = 0;
            SoftTimer[i].Callback();
        }
    }
}
/*******************************************************************************
 Function:      //
 Description:   //滴答中断服务函数
                //判断定时任务时间已到达，则挂起
 Input:         //
 Output:        //
 Return:	//
 Others:        //
*******************************************************************************/
void SoftTimer_SysTickHandler(void)
{
    uint8_t i = 0;
    for (i = 0; i < SOFT_TIMER_MAX; i++)
    {
        if (SoftTimer[i].State != DISABLE) // 判断启动的定时器
        {
            if (SoftTimer[i].Counter >= SoftTimer[i].Duration)
            {
                switch (SoftTimer[i].Mode)
                {
                case ONCE: // 单次执行
                {
                    SoftTimer[i].State = DISABLE; // 定时器关闭
                }
                break;
                case CONTINUOUS: // 连续执行
                {
                    // 一直运行
                }
                break;
                default:
                    break;
                }
                SoftTimer[i].Pend = 1;
                SoftTimer[i].Counter = 0;
            }
            else
            {
                SoftTimer[i].Counter++;
            }
        }
    }
}
/*******************************************************************************
 Function:      //
 Description:   //创建定时任务
 Input:         //
 Output:        //
 Return:	//
 Others:        //
*******************************************************************************/
ErrorStatus SoftTimer_CreateTimer(SoftTimer_Mode_TypeDef mode, uint32_t duration, void (*Callback)(void))
{
    ErrorStatus err = SUCCESS;
    uint8_t i = 0;

    SoftTimer_DeleteTimer(Callback); // 创建之前先删除相同定时任务
    for (i = 0; i < SOFT_TIMER_MAX; i++)
    {
        if ((SoftTimer[i].State == DISABLE) && (SoftTimer[i].Pend == 0)) // 找到一个空闲的定时器
        {
            SoftTimer[i].State = ENABLE;
            SoftTimer[i].Pend = 0;
            SoftTimer[i].Mode = mode;
            SoftTimer[i].Duration = duration;
            SoftTimer[i].Callback = Callback;
            SoftTimer[i].Counter = 0;
            break;
        }
    }
    if (i == SOFT_TIMER_MAX) // 定时器溢出
        err = ERROR;
    return err;
}
/*******************************************************************************
 Function:      //
 Description:   //删除定时任务
 Input:         //
 Output:        //
 Return:	//
 Others:        //
*******************************************************************************/
ErrorStatus SoftTimer_DeleteTimer(void (*Callback)(void))
{
    ErrorStatus err = ERROR;
    uint8_t i = 0;
    for (i = 0; i < SOFT_TIMER_MAX; i++)
    {
        if (SoftTimer[i].Callback == Callback)
        {
            SoftTimer[i].State = DISABLE;
            SoftTimer[i].Pend = 0;
            err = SUCCESS;
            break;
        }
    }
    return err;
}
/*******************************************************************************
 Function:      //
 Description:   //获取定时器计数值
 Input:         //Call_Back:回调函数
 Output:        //
 Return:	//
 Others:        //
*******************************************************************************/
uint32_t SoftTimer_GetCounter(void (*Callback)(void))
{
    uint32_t value = 0;
    uint8_t i = 0;
    for (i = 0; i < SOFT_TIMER_MAX; i++)
    {
        if ((SoftTimer[i].Callback == Callback) && (SoftTimer[i].State != DISABLE))
        {
            value = SoftTimer[i].Counter;
            break;
        }
    }
    return value;
}

/*******************************************************************************
 Function:      //
 Description:   //获取定时器是否创建
 Input:         //Call_Back:回调函数
 Output:        //
 Return:	//
 Others:        //
*******************************************************************************/
int SoftTimer_isCreate(void (*Callback)(void))
{
    uint32_t value = 0;
    uint8_t i = 0;
    for (i = 0; i < SOFT_TIMER_MAX; i++)
    {
        if (SoftTimer[i].Callback == Callback)
        {
            return 1;
        }
    }
    return 0;
}
