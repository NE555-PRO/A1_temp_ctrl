/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2026-03-06 10:17:54
 * @LastEditTime: 2026-03-06 10:31:45
 * @LastEditors: xiaenming
 */
#include "adc.h"

ADC_HandleTypeDef hadc;
static ADC_ChannelConfTypeDef sConfig;

void mx_adc_init(void)
{
    __HAL_RCC_ADC_CLK_ENABLE(); /* Enable ADC clock */

    hadc.Instance = ADC1;

    hadc.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;            /* Set ADC clock*/
    hadc.Init.Resolution = ADC_RESOLUTION_12B;                      /* 12-bit resolution for converted data */
    hadc.Init.DataAlign = ADC_DATAALIGN_RIGHT;                      /* Right-alignment for converted data */
    hadc.Init.ScanConvMode = ADC_SCAN_DIRECTION_FORWARD;            /* Scan sequence direction: forward */
    hadc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;                   /* Single Conversion */
    hadc.Init.LowPowerAutoWait = DISABLE;                           /* Auto-delayed conversion feature disabled */
    hadc.Init.ContinuousConvMode = DISABLE;                         /* Continuous mode disabled to have only 1 conversion at each conversion trig */
    hadc.Init.DiscontinuousConvMode = DISABLE;                      /* Disable discontinuous mode */
    hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START;                /* Software start to trig the 1st conversion manually, without external event */
    hadc.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE; /* Parameter discarded because software trigger chosen */
    hadc.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;                   /* DR register is overwritten with the last conversion result in case of overrun */
    hadc.Init.SamplingTimeCommon = ADC_SAMPLETIME_239CYCLES_5;      /* The channel sampling time is 239.5 ADC clock cycles */
    if (HAL_ADC_Init(&hadc) != HAL_OK)                              /* ADC initialization */
    {
        APP_ErrorHandler();
    }

    sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
    sConfig.Channel = ADC_CHANNEL_0;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK) /* Configure ADC Channel */
    {
        APP_ErrorHandler();
    }

    if (HAL_ADCEx_Calibration_Start(&hadc) != HAL_OK) /* ADC Calibration */
    {
        APP_ErrorHandler();
    }
}

void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
