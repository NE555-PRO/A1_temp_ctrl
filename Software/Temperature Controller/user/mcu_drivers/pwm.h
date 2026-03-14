#ifndef _PWM_H_
#define _PWM_H_

#include "main.h"

extern TIM_HandleTypeDef    htim1;

#define PWM_GPIO_PORT GPIOA
#define PWM_GPIO_PIN GPIO_PIN_0


void user_pwm_init(void);
void user_set_duty(uint16_t duty);

#endif

