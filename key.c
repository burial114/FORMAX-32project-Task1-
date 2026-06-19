#include "key.h"
#include "RGB.h"

static struct {
    uint8_t raw_state;
    uint8_t stable_state;
    uint8_t last_state;
    uint8_t debounce_cnt;
    uint8_t debounce_target;   // 2次扫描确认（40ms*2=80ms）
    uint32_t press_start_tick;
    uint8_t long_press_sent;
    uint8_t current_event;
    uint8_t current_key;

} key_info = {
    .debounce_target = 2,
    .current_event = KEY_EVENT_NONE,
    .current_key = KEY_NONE,
};

static uint8_t Key_ReadAll(void)
{
    uint8_t state = 0;
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8) == GPIO_PIN_RESET) state |= 0x01;
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_RESET) state |= 0x02;
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_RESET) state |= 0x04;
    return state;
}

void Key_Init(void)
{
    key_info.raw_state = Key_ReadAll();
    key_info.stable_state = key_info.raw_state;
    key_info.last_state = key_info.raw_state;
}

void Key_Scan(void)   // 每40ms调用一次
{
    uint8_t raw = Key_ReadAll();

    // 消抖
    if (raw != key_info.stable_state) {
        if (++key_info.debounce_cnt >= key_info.debounce_target) {
            key_info.stable_state = raw;
            key_info.debounce_cnt = 0;
        }
    } else {
        key_info.debounce_cnt = 0;
    }

    // 检测边缘变化
    uint8_t changed = key_info.last_state ^ key_info.stable_state;
    uint8_t released = changed & key_info.last_state;   // 从1变0 => 松开

    // 处理松开事件：产生短按事件
    if (released & 0x01) {
        key_info.current_key = KEY_1;
        key_info.current_event = KEY_EVENT_SHORT;
    }
    if (released & 0x02) {
        key_info.current_key = KEY_2;
        key_info.current_event = KEY_EVENT_SHORT;
    }
    if (released & 0x04) {
        key_info.current_key = KEY_Task;
        key_info.current_event = KEY_EVENT_SHORT;
    }

    key_info.last_state = key_info.stable_state;
}

uint8_t Key_GetEvent(void)
{
    uint8_t evt = key_info.current_event;
    key_info.current_event = KEY_EVENT_NONE;
    return evt;
}

uint8_t Key_Get(void)
{
    uint8_t key = key_info.current_key;
    key_info.current_key = KEY_NONE;
    return key;
}

uint8_t Key_IsPressed(uint8_t key_num)
{
    switch (key_num) {
        case KEY_1:      return (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8) == GPIO_PIN_RESET);
        case KEY_2:      return (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_RESET);
        case KEY_Task:   return (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_RESET);
        default:         return 0;
    }
}
