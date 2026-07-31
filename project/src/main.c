/* add user code begin Header */
/**
  **************************************************************************
  * @file     main.c
  * @brief    main program
  **************************************************************************
  *                       Copyright notice & Disclaimer
  *
  * The software Board Support Package (BSP) that is made available to
  * download from Artery official website is the copyrighted work of Artery.
  * Artery authorizes customers to use, copy, and distribute the BSP
  * software and its related documentation for the purpose of design and
  * development in conjunction with Artery microcontrollers. Use of the
  * software is governed by this copyright notice and the following disclaimer.
  *
  * THIS SOFTWARE IS PROVIDED ON "AS IS" BASIS WITHOUT WARRANTIES,
  * GUARANTEES OR REPRESENTATIONS OF ANY KIND. ARTERY EXPRESSLY DISCLAIMS,
  * TO THE FULLEST EXTENT PERMITTED BY LAW, ALL EXPRESS, IMPLIED OR
  * STATUTORY OR OTHER WARRANTIES, GUARANTEES OR REPRESENTATIONS,
  * INCLUDING BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY,
  * FITNESS FOR A PARTICULAR PURPOSE, OR NON-INFRINGEMENT.
  *
  **************************************************************************
  */
/* add user code end Header */

/* Includes ------------------------------------------------------------------*/
#include "at32l021_wk_config.h"
#include "wk_adc.h"
#include "wk_tmr.h"
#include "wk_wdt.h"
#include "wk_gpio.h"
#include "wk_system.h"

/* private includes ----------------------------------------------------------*/
/* add user code begin private includes */
#include "tmt.h"
#include "PID_operation.h"
#include "Soldering_handle.h"
#include "adc_filter.h"
#include "output_handle.h"
#include "key_handle.h"
#include "potentiometer_handle.h"
#include "perf_counter.h"
#include "EventRecorder.h"
/* add user code end private includes */

/* private typedef -----------------------------------------------------------*/
/* add user code begin private typedef */

/* add user code end private typedef */

/* private define ------------------------------------------------------------*/
/* add user code begin private define */
#define FEED_DOG_TIME 100

/* add user code end private define */

/* private macro -------------------------------------------------------------*/
/* add user code begin private macro */

/* add user code end private macro */

/* private variables ---------------------------------------------------------*/
/* add user code begin private variables */



/* add user code end private variables */

/* private function prototypes --------------------------------------------*/
/* add user code begin function prototypes */
void feed_dog_task(void);
void output_task(void);
void key_task(void);
void pot_task(void);
/* add user code end function prototypes */

/* private user code ---------------------------------------------------------*/
/* add user code begin 0 */

/* add user code end 0 */

/**
  * @brief main function.
  * @param  none
  * @retval none
  */
int main(void)
{
  /* add user code begin 1 */

  /* add user code end 1 */

  /* system clock config. */
  wk_system_clock_config();

  /* config periph clock. */
  wk_periph_clock_config();

  /* nvic config. */
  wk_nvic_config();

  /* timebase config. */
  wk_timebase_init();

  /* init gpio function. */
  wk_gpio_config();

  /* init wdt function. */
  wk_wdt_init();

  /* init adc1 function. */
  wk_adc1_init();

  /* init tmr3 function. */
  wk_tmr3_init();

  /* add user code begin 2 */
	tmt_init();
  tmt.create(feed_dog_task, FEED_DOG_TIME);
  tmt.create(key_task, KEY_HANDLE_TIME);
  tmt.create(output_task, OUTPUT_HANDLE_TIME);
  tmt.create(pot_task, POT_TASK_TIME);
  filter_init(&hot_adc, ADC_CHANNEL_2);
  Solderingiron_Init(&sFW_t);
   init_cycle_counter(true);
  EventRecorderInitialize(0, 1);
  PID_Init(&pid_210, 200, 1, 10, 9999);
  
   /* ---- 1. 初始化电位器，输出范围0~100（百分比） ---- */
    potentiometer_init(&pot_volume, 100, 450);
	
  /* add user code end 2 */

  while(1)
  {
    /* add user code begin 3 */
	  tmt.run();
    /* add user code end 3 */
  }
}

  /* add user code begin 4 */




void feed_dog_task(void)
{
  static bool first_in = false;
  if (first_in == false)
  {
    first_in = true;
    /* if enabled, please feed the dog through wdt_counter_reload() function */
//  	 wdt_enable();
  }
  wdt_counter_reload();
}


void key_task(void)
{
	key_handle();
}

void output_task(void)
{
	output_handle();
	
}

void pot_task(void)
{
	pot_handle();
	
}
  /* add user code end 4 */
