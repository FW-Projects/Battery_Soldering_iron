#include "Soldering_handle.h"
#include <string.h>

Solderingiron_Handle sFW_t;

void Solderingiron_Init(Solderingiron_Handle *FW)
{
	FW->base.actual_temp = 0x00;
	FW->base.set_temp = 200;
	FW->base.pwm_out = 0x00;
	FW->base.switch_flag = CLOSE;
	FW->base.flink_flag = false;
	FW->base.hot_state = SUB_HOT;
}
