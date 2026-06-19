#ifndef SHT30_H
#define SHT30_H

#include "main.h"
#include "gpio.h"
#include "i2c.h"
#include <stdio.h>

extern uint8_t SHT3X_Modecommand_Buffer[2];
extern uint8_t SHT3X_Fetchcommand_Bbuffer[2];
extern uint8_t SHT3X_Data_Buffer[6];
extern uint8_t g_temperature_alarm;

#define temperature_threshold 30

void SHT30_ReadData(float *Humidity_S1, float *Temperature_S1);

uint16_t ADC_Filter_TrimMean(uint16_t raw);

#endif
