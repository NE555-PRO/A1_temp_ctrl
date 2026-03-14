#include "pwm.h"

TIM_HandleTypeDef    htim1;
static TIM_OC_InitTypeDef   sConfig;

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
GPIO_InitTypeDef   GPIO_InitStruct = {0};

  __HAL_RCC_TIM1_CLK_ENABLE();                              
  __HAL_RCC_GPIOA_CLK_ENABLE();                             
                           
  /* Mode AF-PP */
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;                   
  /* PULLUP */
  GPIO_InitStruct.Pull = GPIO_PULLUP;                       
  /* SPEED HIGH */
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  
  /* GPIO PA0 Initialize*/
  GPIO_InitStruct.Pin = PWM_GPIO_PIN;
  GPIO_InitStruct.Alternate = GPIO_AF2_TIM1;
  HAL_GPIO_Init(PWM_GPIO_PORT, &GPIO_InitStruct);
  
}

static void pwm_time_init(void)
{
/* TIM1 */
  htim1.Instance = TIM1;                                                  
  
  /* Period = 2000 - 1  */
  htim1.Init.Period            = 400-1;                                     

  /* Prescaler = 1200 - 1 */
  htim1.Init.Prescaler         = 2400 - 1;                                 

  /* ClockDivision = 0  */
  htim1.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;                  

  /* Counter direction = Up */
  htim1.Init.CounterMode       = TIM_COUNTERMODE_UP;                      

  /* Repetition = 0 */
  htim1.Init.RepetitionCounter = 1 - 1;                                   

  /* Auto-reload register not buffered  */
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;          

  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)                                
  {
    APP_ErrorHandler();
  }
}

void user_pwm_init(void)
{
	pwm_time_init();
	
	/* Set output compare mode: PWM1 */
  sConfig.OCMode       = TIM_OCMODE_PWM1;                                     

  /* OC channel output high level effective */
  sConfig.OCPolarity   = TIM_OCPOLARITY_HIGH;                                 

  /* Disable OC FastMode */
  sConfig.OCFastMode   = TIM_OCFAST_DISABLE;                                  

  /* OCN channel output high level effective */
  sConfig.OCNPolarity  = TIM_OCNPOLARITY_HIGH;                                

  /* Idle state OC1N output low level */
  sConfig.OCNIdleState = TIM_OCNIDLESTATE_RESET;                              

  /* Idle state OC1 output low level*/
  sConfig.OCIdleState  = TIM_OCIDLESTATE_RESET;                               

  sConfig.Pulse = 0;                                              

  /* Channel 1 configuration */
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfig, TIM_CHANNEL_1) != HAL_OK)
  {
    APP_ErrorHandler();
  }
}

void user_set_duty(uint16_t duty)
{
	htim1.Instance->CCR1 = duty;
}

