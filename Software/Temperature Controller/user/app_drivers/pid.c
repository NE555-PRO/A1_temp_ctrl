/*
 * @Description: 
 * @Author: xiaenming
 * @Date: 2026-03-09 14:53:53
 * @LastEditTime: 2026-03-10 15:33:13
 * @LastEditors: xiaenming
 */
#include "pid.h"

TypeDef pid_data;

int PID_realize(uint16_t set_temp, uint16_t temp)
{
	int t;

	pid_data.Set = set_temp;

	pid_data.Actual = temp;						   // 实际值 100-700
	pid_data.err = pid_data.Set - pid_data.Actual; // 之差

	if (pid_data.err > 40) // 误差超过3度  清楚累计误差
		pid_data.integral = 0;

	pid_data.integral = pid_data.integral + pid_data.err;

//	if (((int)pid_data.integral) < 0)
//		pid_data.integral = 0;

	pid_data.voltage = pid_data.Kp * pid_data.err						  // 设定值与实际的偏差
					   + pid_data.Ki * pid_data.integral/10 		  // 历史累计偏差
					   + pid_data.Kd * (pid_data.err - pid_data.err_last); // 本次偏差与上次偏差比较

	pid_data.err_last = pid_data.err;

	t = pid_data.voltage;

	if (t > 250)
		t = 200;
	else if (t < 0)
		t = 0;

	return t;
}

void PID_Init(void)
{
	pid_data.Set = 0;
	pid_data.err = 0;
	pid_data.err_last = 0;

	pid_data.Kp = 1;   // 实际为除1倍 7
	pid_data.Ki = 5;   // 实际为除1倍
	pid_data.Kd = 10;  // 实际为除1倍20
	pid_data.Kout = 0; // 偏移值
	pid_data.voltage = 0;
	pid_data.integral = 0;
}