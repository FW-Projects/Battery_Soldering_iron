#ifndef _OUTPUT_HANDLE_H
#define _OUTPUT_HANDLE_H
#include <stdbool.h>
#include "wk_system.h"
#define OUTPUT_HANDLE_TIME 200


extern float direct_handle_pid_out;

void pwm_control(void);
void sleep_control(void);
void output_handle(void);
void rpc_control(void);
void check_current(void);
uint8_t linear_correction(uint16_t user_set_temp);

#endif
