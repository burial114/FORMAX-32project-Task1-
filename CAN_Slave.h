#ifndef CAN_SLAVE_H
#define CAN_SLAVE_H 

#include "main.h"
#include "stm32f1xx_hal.h"
#include "can.h"


#define Master_ID 0x114
#define Slave_ID 0x514
// 命令码定义
#define CMD_CLEAR_ALARM   0x01
#define REPLY_SUCCESS     0x00
#define REPLY_FAIL        0x01

//滤波器编号
#define CAN_FILTER(x) ((x) << 3)

//接收队列FIFO
#define CAN_FIFO_0   (0 << 2)
#define CAN_FIFO_1   (1 << 2)

//标准帧或者扩展帧
#define CAN_STDID    (0 << 1)
#define CAN_EXTID    (1 << 1)

//数据帧或者遥控帧
#define CAN_DATA     (0 << 0)
#define CAN_REMOTE   (1 << 0)




void CAN_Slave_Init(CAN_HandleTypeDef *hcan);
void CAN_Slave_Transmit(void);
void CAN_Slave_Receive(void);
//对于主机ID用0x514，对于从机ID用0x114
void CAN_Filter_Mask_Config(CAN_HandleTypeDef *hcan, 
    uint32_t Object_Pare,uint32_t ID);

HAL_StatusTypeDef CAN_Send(CAN_HandleTypeDef *hcan, uint32_t ID, uint8_t *Data, uint8_t Len);

extern uint8_t CAN_RX_data;
void CAN_ReceiveData(CAN_HandleTypeDef *hcan);


#endif
