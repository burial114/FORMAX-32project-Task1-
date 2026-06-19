#ifndef DH110_H
#define DH110_H

#include "main.h"
#include "gpio.h"



#include "OLED.h"
//由于DH110不行，换用i2c通信的温湿度传感器



#define temperature_threshold 30



extern uint16_t humidity_H, humidity_L, temperature_H, temperature_L;
extern uint8_t g_temperature_alarm;

void temerature_AlarmeError(void);

#endif
