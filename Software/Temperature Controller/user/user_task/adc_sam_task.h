#ifndef _ADC_SAM_TASK_H_
#define _ADC_SAM_TASK_H_

#include "ADC_driver.h"

typedef struct
{
    float adc1;
    float adc2;
    float adc2_filter;
    float adc3;
    float adc4;

    float lin_res;
    float leak;
} adc_volt_t;

extern adc_volt_t adc_volt;

 void adc_sam_task(void);
#endif


