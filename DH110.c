#include "DH110.h"
#include "gpio.h"
#include "RGB.h"
// 全局变量
uint8_t g_temperature_alarm = 0;
unsigned int rec_data[4];
uint16_t humidity_H, humidity_L, temperature_H, temperature_L;




