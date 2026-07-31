#include "output_handle.h"
#include "Soldering_handle.h"
#include "PID_operation.h"   
#include "wk_system.h"
#include "math.h"
#include "adc_filter.h"


#define LED1_OPEN  gpio_bits_set(GPIOA,GPIO_PINS_12);
#define LED1_CLOSE gpio_bits_reset(GPIOA,GPIO_PINS_12);
#define LED2_OPEN  gpio_bits_set(GPIOA,GPIO_PINS_11);
#define LED2_CLOSE gpio_bits_reset(GPIOA,GPIO_PINS_11);

static void check_error_state(void);
static void check_handle(void);
static void check_rpc(void);
void fan_control(void);
void Led_Blink_Indicator(uint16_t pwm_value, uint32_t system_time_ms);
uint8_t Check_temp_difference(uint16_t in_set, uint16_t in_real, char in_dif);

uint8_t off_set_buff[26] = {8, 7, 5, 4, 3, 2, 2, 2, 1, 0,
							0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
							0, 0, 0, 0, 0, 0};
							
							
				
							
							
void output_handle(void)
{
	if(sFW_t.base.switch_flag == OPEN)
	{
 		if(sFW_t.base.hot_state == SUB_HOT)
		{
			LED2_OPEN;
			LED1_CLOSE;
		}
		else if(sFW_t.base.hot_state == ADD_HOT)
		{
			LED2_OPEN;
			LED1_CLOSE;
		}
		else if(sFW_t.base.hot_state == PID_HOT)
		{
			LED1_CLOSE;
			LED2_CLOSE;
		} 
	}
	else
	{
		LED2_OPEN;
		LED1_OPEN;
	}
}


 

void pwm_control(void)
{
	static float last_set_temp = 0;
	static float temp = 0;
	static uint16_t hot_temp = 0;
	static uint8_t v_num = 0;
	
	temp = sFW_t.base.actual_temp;

	/* get temp */
//	sFW_t.base.actual_temp = move_average_filter(&hot_adc) >> 2;
	sFW_t.base.actual_temp = get_adcval_average(ADC_CHANNEL_2, 10) >> 2;

	if(sFW_t.base.last_set_temp != sFW_t.base.set_temp)
	{
		sFW_t.base.last_set_temp = sFW_t.base.set_temp;
		PID_Clear_I(&pid_210);
		
	}
	/* pid control */
		if (temp <= (sFW_t.base.set_temp + 30) &&
			temp >= (sFW_t.base.set_temp - 30))
		{
			sFW_t.base.pwm_out = PID_Position_Calc(&pid_210, sFW_t.base.set_temp, temp);
			sFW_t.base.hot_state = PID_HOT;
		}
		else if (temp > (sFW_t.base.set_temp + 30))
		{                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
			PID_Clear_I(&pid_210);
			sFW_t.base.pwm_out = 0;
			sFW_t.base.hot_state = SUB_HOT;
		}
		else
		{
			PID_Clear_I(&pid_210);
			sFW_t.base.pwm_out = 9999;
			sFW_t.base.hot_state = ADD_HOT;
		}
}


uint8_t linear_correction(uint16_t user_set_temp)
{
	static uint8_t n = 0;
	static uint16_t check_start = 0;
	static uint8_t check_value = 0;

	if (user_set_temp < 300)
	{
		check_value = 0;
		check_start = 200;
                                                                                                                                                                                                                              
		for (n = 0; n < 10; n++)
		{
			if (user_set_temp <= (check_start + check_value))
			{
			    return (off_set_buff[n]);
			}
			else
			{
				check_start += 10;
			}
		} 
	}
	else
	{
		check_value = 0;
		check_start = 300;
		
		for (n = 10; n < 27; n++)
		{
			if (user_set_temp <= (check_start + check_value))
			{
				return (off_set_buff[n]);
			}
			else
			{
				check_start += 10;
			}
		}
	}

	return (off_set_buff[n]);
}
