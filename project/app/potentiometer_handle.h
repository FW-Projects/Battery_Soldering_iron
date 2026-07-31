#ifndef _POTENTIOMETER_HANDLE_H
#define _POTENTIOMETER_HANDLE_H
#include "stdbool.h"
#include "Soldering_handle.h"
#define POT_TASK_TIME          20

/* 电位器配置参数 */
#define POT_FILTER_SAMPLES       8     // 滤波采样次数（数值越大越平滑，响应越慢）
#define POT_DEAD_ZONE            5     // 死区阈值（避免电位器微小抖动导致数值频繁变化）
#define POT_HYSTERESIS           3     // 滞回值（配合死区使用，防止临界点抖动）


/* 电位器结构体（保存状态） */
typedef struct {
    uint16_t raw_value;           // 当前原始ADC值（0~4095）
    uint16_t filtered_value;      // 滤波后的值
    uint16_t last_output_value;   // 上次输出的值（用于变化检测）
    uint16_t output_min;          // 输出范围最小值（用户自定义）
    uint16_t output_max;          // 输出范围最大值（用户自定义）
    uint16_t filter_buffer[POT_FILTER_SAMPLES]; // 滤波缓冲区（注意用uint8_t节省内存）
    uint8_t filter_index;         // 当前缓冲区索引
    bool value_changed;           // 值是否发生变化标志
} potentiometer_t;

extern potentiometer_t pot_volume; 

/* 函数声明 */
void potentiometer_init(potentiometer_t *pot, uint16_t min_val, uint16_t max_val);
void potentiometer_update(potentiometer_t *pot, uint16_t adc_raw);
uint16_t potentiometer_get_value(potentiometer_t *pot);
uint16_t potentiometer_get_raw(potentiometer_t *pot);
bool potentiometer_has_changed(potentiometer_t *pot);
void potentiometer_clear_change_flag(potentiometer_t *pot);

void pot_handle(void);
#endif