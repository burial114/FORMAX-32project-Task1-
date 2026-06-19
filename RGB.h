#ifndef __RGB_H
#define __RGB_H

#include "main.h"
#include "cmsis_os.h"
#include "cmsis_os2.h" 
#include "tim.h"
#include "FreeRTOS.h"
#include "task.h"



#define R_Set_PWM(x) __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, x);
#define G_Set_PWM(x) __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, x);
#define B_Set_PWM(x) __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, x);

void RGB_Init(void);

void RGB_State_transition(void);

#endif /* __RGB_H */
