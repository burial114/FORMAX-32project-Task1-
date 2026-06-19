#include "CAN_Slave.h"
#include "main.h"
#include "can.h"
#include "RGB.h"
#include "sht30.h"
#include "OLED.h"

uint8_t CAN_RX_data;
void CAN_Slave_Init(CAN_HandleTypeDef *hcan)
{
    HAL_CAN_Start(hcan);
    __HAL_CAN_ENABLE_IT(hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
    __HAL_CAN_ENABLE_IT(hcan, CAN_IT_RX_FIFO1_MSG_PENDING);
}

/**
 * 配置滤波器
 * hcan CAN句柄
 * Object_Pare 数据帧/远程帧
 * ID ID号
 * Mask_ID 掩码
 * 
 * 
 * 
 */
void CAN_Filter_Mask_Config(CAN_HandleTypeDef *hcan,  uint32_t Object_Pare,uint32_t ID)
{
    CAN_FilterTypeDef sFilterConfig;
    // //不需要遥控帧
    // if(Object_Pare & 0x01)
    // {
    //     return;
    // }
    // //不需要扩展帧
    // if(Object_Pare & 0x02)
    // {
    //     return;
    // }

    sFilterConfig.FilterIdHigh = (ID & 0X7FF) << 5;
    // FilterIdLow[1] = 0 -> 只接收标准帧; FilterIdLow[0] = 0 -> 只接收数据帧
    sFilterConfig.FilterIdLow = 0x0000;

    // 检查位0(RTR)和位1(IDE)
    sFilterConfig.FilterMaskIdHigh =  0x7FF << 5;

    sFilterConfig.FilterMaskIdLow = 0x0003;
    //滤波器配置 bank 0~13
    sFilterConfig.FilterBank = (Object_Pare >>3) & 0x1F;

    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;

    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;

    sFilterConfig.FilterActivation = ENABLE;

    sFilterConfig.SlaveStartFilterBank = 14;
    //绑定FIFO
    sFilterConfig.FilterFIFOAssignment = ((Object_Pare >>2) & 0x01) ? CAN_RX_FIFO1 : CAN_RX_FIFO0;

    

    HAL_CAN_ConfigFilter(hcan, &sFilterConfig);
}  
/**
 * can发送数据
 * hcan : can编号
 * ID : ID号
 * Data : 数据指针
 * Len : 数据长度
 * 
 */
HAL_StatusTypeDef CAN_Send(CAN_HandleTypeDef *hcan, uint32_t ID, uint8_t *Data, uint8_t Len)
{
    if (hcan == NULL || hcan->State != HAL_CAN_STATE_LISTENING || hcan->Instance == NULL) 
    {
        return HAL_ERROR;
    }
    if (Len > 8)
    {
        Len=8;
    }

    CAN_TxHeaderTypeDef TxHeader;
    uint32_t used_mailbow;


    TxHeader.DLC = Len;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.StdId = ID & 0x7FF;
    TxHeader.ExtId = 0;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.TransmitGlobalTime = DISABLE;

    return (HAL_CAN_AddTxMessage(hcan, &TxHeader, Data, &used_mailbow));
}   


void CAN_ReceiveData(CAN_HandleTypeDef *hcan)
{

    CAN_RxHeaderTypeDef header;
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &header, &CAN_RX_data);
}


