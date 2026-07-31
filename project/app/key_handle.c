#include "key_handle.h"
#include "Soldering_handle.h"
#include "cmsis_armclang.h"
#include "PID_operation.h"
#include <string.h>
KEY_DEFINE(key_switch, GPIOB, GPIO_PINS_5, 0);


#define KEY_COUNT 1
static handle_event EVENT = END_EVENT;
key_obj *keys[KEY_COUNT] = {&key_switch};
key_event_t key_event[KEY_COUNT];




void handle_key_events(void)
{
	static bool first_in = false;
	static uint8_t composite_time = 0;

	if (first_in == false)
	{
		first_in = true;
		key_set_scan_interval(KEY_TASK_TIME);
		key_set_timing_simple(&key_switch, KEY_TASK_TIME, 1500, 0, 50);

	}
	for (int i = 0; i < KEY_COUNT; i++)
	{
		key_event[i] = key_event_check(keys[i]);
	}

	if (key_event[0] != KEY_NONE)
	{
		switch (key_event[0])
		{
			case KEY_SHORT_PRESS:
				if(sFW_t.base.switch_flag == CLOSE)
				{
					sFW_t.base.switch_flag = OPEN;
				}
				else if(sFW_t.base.switch_flag == OPEN)
				{
					sFW_t.base.switch_flag = CLOSE;
				}
				break;
			case KEY_LONG_PRESS_CONTINUE:
				break;
			default:
				break;
		}
	}
	
}



void key_handle(void)
{
	static handle_event event = END_EVENT;
	static uint8_t set_done = FALSE;

	handle_key_events();
}
