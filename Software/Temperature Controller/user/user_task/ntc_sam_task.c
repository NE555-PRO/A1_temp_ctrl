/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2026-03-06 10:35:19
 * @LastEditTime: 2026-03-10 11:29:03
 * @LastEditors: xiaenming
 */
#include "ntc_sam_task.h"

#include "module.h"

#include "filter.h"
#include "adc.h"
#include "ntc_thermistor.h"
#include "dig_driver.h"
#include "drv_data.h"

static MovingAverageOpt temp_filter;
static uint16_t filter_buff[FILTER_LEN];

static void ntc_sam_init(void)
{
	mx_adc_init();
	filter_opt_init(&temp_filter,filter_buff,FILTER_LEN);
}

module_init("ntc_sam_init",ntc_sam_init );

static uint32_t ntc_res = 0;
static uint16_t temp = 0;
static void ntc_sam_task(void)
{

    HAL_ADC_Start(&hadc);
    HAL_ADC_PollForConversion(&hadc, 1000000);

    uint32_t adc_volt = 0;
    adc_volt = HAL_ADC_GetValue(&hadc) * 3300 / 4096;
    ntc_res = ntc_CalculateResistance(adc_volt);

		temp = ntc_get_temp_by_resistance(ntc_res / 10) * 10;
	
    drv_data.temperature	= filter_opt_update(&temp_filter,temp);

}
task_register("ntc_sam_task", ntc_sam_task, 100);
