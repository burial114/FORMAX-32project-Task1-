#ifndef KEY_H
#define KEY_H

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

#define KEY_NONE    0
#define KEY_1       1
#define KEY_2       2
#define KEY_Task    3

#define KEY_EVENT_NONE      0
#define KEY_EVENT_SHORT     1
#define KEY_EVENT_LONG      2

#define LONG_PRESS_TICKS    (1000 / portTICK_PERIOD_MS)  // 1000ms 换算为 tick

void Key_Init(void);
void Key_Scan(void);        // 每 40ms 调用一次
uint8_t Key_GetEvent(void); // 返回事件 (SHORT/LONG/NONE)
uint8_t Key_Get(void);   // 返回按键号
uint8_t Key_IsPressed(uint8_t key_num);

#endif
