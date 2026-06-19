#include "main.h"
#include "RGB.h"

#include "cmsis_os2.h" 
#include "tim.h"

void RGB_Init(void)
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    R_Set_PWM(0);
    G_Set_PWM(0);
    B_Set_PWM(0);


}

void RGB_State_transition(void)
{
    //绿灯常亮
    G_Set_PWM(100);
    osDelay(500);
    //绿灯熄灭，红灯常亮
    G_Set_PWM(0);
    R_Set_PWM(100);
    osDelay(500);
    //红灯熄灭，蓝灯呼吸灯
    R_Set_PWM(0);
    for(int i = 0; i < 100; i++)
    {
        B_Set_PWM(i);
        osDelay(10);
    }
    for(int i = 100; i > 0; i--)
    {
        B_Set_PWM(i);
        osDelay(10);
    }
}

