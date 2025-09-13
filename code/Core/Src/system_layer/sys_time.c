/**
 * @file       sys_time.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-8
 * @author     Dai Tran
 *
 * @brief      This is system service layer for time feature, base on bsp timer
 *
 */

/* Includes ----------------------------------------------------------- */
#include "sys_time.h"
/* Private defines ---------------------------------------------------- */

#define SYS_TIME_WAIT_FOR_VERIFY  (10)  /*!< Time (seconds) wait for turn into sleep mode*/
                                       /*!< in MENU_VERIFY */
#define SYS_TIME_WAIT_FOR_RUNNING	(30) /*!< Time (seconds) wait for turn into sleep mode*/
                                       /*!< in other ui */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */
volatile sys_time_flag_status_t s_time_timeout_flag = SYS_TIME_STOP;
/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */
/**
 * @brief  Enable system time flag.
 *
 * This function sets the system time flag (`s_time_flag`)
 * to the state `SYS_TIME_TIMEOUT`.
 * It is typically used to indicate that a timeout has occurred.
 *
 * @note   This function updates a static global variable.
 */
static void sys_time_enable_flag(void);
/* Function definitions ----------------------------------------------- */

void sys_time_reset(void)
{
  bsp_timer_reset(&bsp_timer);        /*!< Reset underlying hardware timer counter */
  bsp_timer.second_tick = 0;          /*!< Clear software tick counter */
  s_time_timeout_flag = SYS_TIME_NO_TIMEOUT; /*!< Reset system timeout flag */
}


void sys_time_set(sys_process_running_state_t state)
{
  switch (state)
  {
  case SYS_PROCESS_RUN_VERIFY_PASSWORD:   /*!< Process state: waiting for password verification */
  case SYS_PROCESS_RUN_VERIFY_RFID:       /*!< Process state: waiting for RFID verification */
  case SYS_PROCESS_RUN_MENU_VERIFY:       /*!< Process state: waiting for menu verification */
  {
    /*!< Init timer with verify timeout */
    bsp_timer_init(&bsp_timer, sys_time_enable_flag, SYS_TIME_WAIT_FOR_VERIFY);

    /*!< Start timer with interrupt */
    bsp_timer_start_it(&bsp_timer);

    /*!< Reset timeout flag */
    s_time_timeout_flag = SYS_TIME_NO_TIMEOUT;
    break;
  }
  default:  /*!< All other process states */
  {
    /*!< Init timer with running timeout */
    bsp_timer_init(&bsp_timer, sys_time_enable_flag, SYS_TIME_WAIT_FOR_RUNNING);

    /*!< Start timer with interrupt */
    bsp_timer_start_it(&bsp_timer);

    /*!< Reset timeout flag */
    s_time_timeout_flag = SYS_TIME_NO_TIMEOUT;
    break;
   }
  }
}


void sys_time_stop(void)
{
  bsp_timer.second_tick = 0;            /*!< Clear software tick counter */
  bsp_timer.second_threshold = 0;       /*!< Clear threshold to disable timeout condition */
  bsp_timer_reset(&bsp_timer);          /*!< Reset underlying hardware timer counter */
  s_time_timeout_flag = SYS_TIME_STOP;  /*!< Update system flag to indicate timer stopped */
  bsp_timer_stop_it(&bsp_timer);        /*!< Stop timer interrupt */
}


void sys_time_sleep_mode(void)
{
  bsp_power_sleep_mode(); /*!< Enter MCU sleep mode and wait for interrupt */
}

void sys_time_delay(uint32_t milisecond)
{
  /*!< Call the BSP-level delay function to pause execution for the specified time in milliseconds */
  bsp_timer_delay(milisecond);
}
/* Private definitions ----------------------------------------------- */
static void sys_time_enable_flag(void)
{
 s_time_timeout_flag = SYS_TIME_TIMEOUT; /*!< Set system timeout flag when timer expires */
}
/* End of file ------------------------------------------------------- */
