#ifndef _NTC_THERMISTOR_H_
#define _NTC_THERMISTOR_H_

#include "main.h"

/*!
 * @brief   计算ntc电阻值
 * @param   volt:电压值 单位：mV
 * @return 	电阻值 单位：0.1欧
 */
uint32_t ntc_CalculateResistance(float volt);

float ntc_get_temp(const float Rntc);
float ntc_get_temp_by_resistance(uint16_t resistance);


#endif
