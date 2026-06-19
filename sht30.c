#include "sht30.h"
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "cmsis_os2.h"

uint8_t g_temperature_alarm = 0;
uint8_t SHT3X_Modecommand_Buffer[2] = {0x22, 0x36};
uint8_t SHT3X_Fetchcommand_Bbuffer[2] = {0x2C, 0x06};   // ← 改成单次测量命令
uint8_t SHT3X_Data_Buffer[6];

#define ADC_FILTER_WINDOW 5    // 窗口大小

static uint16_t adc_buf[ADC_FILTER_WINDOW];
static uint8_t  adc_idx = 0;

void SHT30_ReadData(float *Humidity_S1, float *Temperature_S1)
{
    // 1. 发送测量命令
    HAL_I2C_Master_Transmit(&hi2c2, 0x44 << 1, SHT3X_Fetchcommand_Bbuffer, 2, 100);

    // 2. 等待转换完成
    HAL_Delay(20);

    // 3. 读取数据
    HAL_I2C_Master_Receive(&hi2c2, (0x44 << 1) | 0x01, SHT3X_Data_Buffer, 6, 100);

    // 4. 计算温湿度
    uint16_t temp_raw = (SHT3X_Data_Buffer[0] << 8) | SHT3X_Data_Buffer[1];
    uint16_t hum_raw = (SHT3X_Data_Buffer[3] << 8) | SHT3X_Data_Buffer[4];

    *Temperature_S1 = -45.0f + 175.0f * ((float)temp_raw / 65535.0f);
    *Humidity_S1 = 100.0f * ((float)hum_raw / 65535.0f);
}


// 每次采集后调用，返回滤波值
uint16_t ADC_Filter_TrimMean(uint16_t raw)
{
    adc_buf[adc_idx] = raw;
    adc_idx = (adc_idx + 1) % ADC_FILTER_WINDOW;

    // 复制一份用于排序（避免破坏原始顺序）
    uint16_t sort[ADC_FILTER_WINDOW];
    memcpy(sort, adc_buf, sizeof(sort));

    // 冒泡排序（数据量小，开销可接受）
    for (int i = 0; i < ADC_FILTER_WINDOW - 1; i++)
        for (int j = i + 1; j < ADC_FILTER_WINDOW; j++)
            if (sort[i] > sort[j]) {
                uint16_t tmp = sort[i];
                sort[i] = sort[j];
                sort[j] = tmp;
            }

    // 去掉最小和最大，计算剩余的平均值
    uint32_t sum = 0;
    for (int i = 1; i < ADC_FILTER_WINDOW - 1; i++)
        sum += sort[i];
    return (uint16_t)(sum / (ADC_FILTER_WINDOW - 2));
}

