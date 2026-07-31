#include "Soldering_handle.h"
#include "adc_filter.h"
#include "potentiometer_handle.h"
#include <string.h>

potentiometer_t pot_volume; 

void pot_handle(void)
{
	static uint16_t pot_adc_value = 0x00;
	static uint16_t pot_data = 0x00;
	  /* ---- 读取ADC原始值 ---- */
	pot_adc_value = get_adcval_average(ADC_CHANNEL_0,10);
	
	/* ---- 更新电位器状态（滤波、映射、变化检测） ---- */
	potentiometer_update(&pot_volume, pot_adc_value);
	
	/* ---- 获取处理后的值 ---- */
    pot_data = potentiometer_get_value(&pot_volume);
	
	/* ---- 检测是否发生变化（事件驱动） ---- */
	if (potentiometer_has_changed(&pot_volume)) {
		/* 电位器值发生了变化，执行相应操作 */
//		printf("Volume changed to: %d%%\r\n", volume_percent);
		
		/* 例如：更新音量 */
		// update_volume(volume_percent);
		sFW_t.base.set_temp = pot_data;
		
		/* 清除变化标志，避免重复处理 */
		potentiometer_clear_change_flag(&pot_volume);
	}
	
}


/**
 * @brief 初始化电位器结构体
 * @param pot      电位器结构体指针
 * @param min_val  输出最小值（例如：0）
 * @param max_val  输出最大值（例如：100，对应百分比）
 */
void potentiometer_init(potentiometer_t *pot, uint16_t min_val, uint16_t max_val)
{
    /* 清空结构体 */
    memset(pot, 0, sizeof(potentiometer_t));
    
    /* 设置输出范围 */
    pot->output_min = min_val;
    pot->output_max = max_val;
    pot->last_output_value = 0xFFFF; // 强制第一次触发变化检测
    
    /* 初始化滤波缓冲区（用中间值填充） */
    for (int i = 0; i < POT_FILTER_SAMPLES; i++) {
        pot->filter_buffer[i] = 2048; // 12位ADC中间值
    }
    pot->filter_index = 0;
}


/**
 * @brief 更新电位器值（在ADC读取后调用）
 * @param pot      电位器结构体指针
 * @param adc_raw  ADC原始值（0~4095）
 */
void potentiometer_update(potentiometer_t *pot, uint16_t adc_raw)
{
    uint32_t sum = 0;
    uint16_t new_filtered;
    uint16_t mapped_value;
    int16_t diff;
    
    /* ---- 1. 保存原始值 ---- */
    pot->raw_value = adc_raw;
    
    /* ---- 2. 滑动平均滤波（使用uint8_t buffer节省内存） ---- */
    pot->filter_buffer[pot->filter_index] = (uint8_t)(adc_raw >> 4); // 右移4位，压缩到8位
    
    /* 更新索引（循环覆盖） */
    pot->filter_index++;
    if (pot->filter_index >= POT_FILTER_SAMPLES) {
        pot->filter_index = 0;
    }
    
    /* 计算平均值（累加后再左移4位还原） */
    for (int i = 0; i < POT_FILTER_SAMPLES; i++) {
        sum += pot->filter_buffer[i];
    }
    new_filtered = (uint16_t)((sum << 4) / POT_FILTER_SAMPLES);
    
    /* ---- 3. 死区滤波（防止微小抖动） ---- */
    diff = (int16_t)new_filtered - (int16_t)pot->filtered_value;
    if (diff > POT_DEAD_ZONE || diff < -POT_DEAD_ZONE) {
        /* 超过死区阈值才更新 */
        pot->filtered_value = new_filtered;
    }
    /* 否则保持原值不变，起到滤波作用 */
    
    /* ---- 4. 映射到用户输出范围 ---- */
    if (pot->output_max > pot->output_min) {
        /* 线性映射公式：out = (value - 0) * (max - min) / 4095 + min */
        mapped_value = (uint32_t)pot->filtered_value * 
                       (pot->output_max - pot->output_min) / 4095 + 
                       pot->output_min;
    } else {
        mapped_value = pot->filtered_value; // 范围无效时直接输出原始值
    }
    
    /* ---- 5. 变化检测（带滞回，防止临界点抖动） ---- */
    int16_t output_diff = (int16_t)mapped_value - (int16_t)pot->last_output_value;
    
    if (output_diff > POT_HYSTERESIS || output_diff < -POT_HYSTERESIS) {
        /* 变化超过滞回值，认为有效变化 */
        if (pot->last_output_value == 0xFFFF) {
            /* 第一次初始化，不触发变化标志 */
            pot->last_output_value = mapped_value;
            pot->value_changed = false;
        } else {
            pot->last_output_value = mapped_value;
            pot->value_changed = true;
        }
    } else {
        /* 变化量小于滞回值，保持不变 */
        pot->value_changed = false;
    }
}

/**
 * @brief 获取当前输出的电位器值（已映射到用户范围）
 * @param pot 电位器结构体指针
 * @return uint16_t 映射后的值
 */
uint16_t potentiometer_get_value(potentiometer_t *pot)
{
    return pot->last_output_value;
}

/**
 * @brief 获取原始ADC值
 * @param pot 电位器结构体指针
 * @return uint16_t 原始ADC值（0~4095）
 */
uint16_t potentiometer_get_raw(potentiometer_t *pot)
{
    return pot->raw_value;
}

/**
 * @brief 检查电位器值是否发生了变化
 * @param pot 电位器结构体指针
 * @return true: 值已变化, false: 值未变化
 */
bool potentiometer_has_changed(potentiometer_t *pot)
{
    return pot->value_changed;
}

/**
 * @brief 清除变化标志（处理完变化事件后调用）
 * @param pot 电位器结构体指针
 */
void potentiometer_clear_change_flag(potentiometer_t *pot)
{
    pot->value_changed = false;
}