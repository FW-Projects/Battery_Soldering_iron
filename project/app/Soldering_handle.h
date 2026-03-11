#ifndef _FWG2_HANDLE_H
#define _FWG2_HANDLE_H
#include "at32l021.h"

#include "stdbool.h"

/*     GPIO DEFINE
 *     DIRECT  HANDLE HOT OUTPUT   (TMR2_CHANNEL_1)
 *     DIRECT  HANDLE FAN OUTPUT   (TMR9_CHANNEL_2)
 *     DIRECT  HANDLE HOT CHECK    (ADC_CHANNEL_10)
 */


typedef struct
{
	float set_temp;
	float actual_temp;
	float pwm_out;
} handle_parameter_t;


typedef struct
{


} general_parameter_t;

typedef struct
{
	handle_parameter_t base;


} Solderingiron_Handle;

extern Solderingiron_Handle sFW_t;

void Solderingiron_Init(Solderingiron_Handle *FW);

#endif
