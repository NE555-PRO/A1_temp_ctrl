#ifndef _PID_H_
#define _PID_H_

#include "main.h"

typedef struct {
	signed int Set;				//设定值
	signed int Actual;			//实际值
	signed int err;				//当前误差
	signed int err_last;		//上一次误差
	
	signed int Kp,Ki,Kd,Kout;
	int voltage;			//计算值
	signed int integral;		//误差积分值
}TypeDef;

void PID_Init(void)	;
int PID_realize(uint16_t set_temp,uint16_t temp);

extern TypeDef pid_data;

#endif