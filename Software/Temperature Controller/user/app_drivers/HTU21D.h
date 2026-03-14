#ifndef _HTU21D_H_
#define _HTU21D_H_

#include "main.h"
#include <stdio.h>
#include "i2c.h"

//传感器I2C地址
#define HTU21DF_I2CADDR (0x80)

//读取温度寄存器
#define HTU21DF_READTEMP (0xE3)
//#define HTU21DF_READTEMP (0xf3)

//读取湿度寄存器
#define HTU21DF_READHUM (0xE5)
//#define HTU21DF_READHUM (0xf5)

//写入寄存器
#define HTU21DF_WRITEREG (0xE6)

//读取寄存器
#define HTU21DF_READREG (0xE7)

//复位指令
#define HTU21DF_RESET (0xFE)

//温湿度全局变量
int HTU21DF_Init(void);

//读取温度值
float HTU21DF_ReadTemperature(void);

//读取湿度值
float HTU21DF_ReadHumidity(void);

//传感器复位
void HTU21DF_Reset(void);

typedef struct
{
  int16_t   temperature;
  int16_t   humidity;
}sensor_tempnhumi_t;


void HTU21D_Get_TemperatureAndHumidity(sensor_tempnhumi_t* tempnhumi_sensor);

#endif
