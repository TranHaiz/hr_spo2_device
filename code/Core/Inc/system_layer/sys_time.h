/**
 * @file       sys_time.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-8
 * @author     Dai Tran
 *
 * @brief      This is system service layer for time, base on bsp_timer
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYS_TIME_H
#define __SYS_TIME_H

/* Includes ----------------------------------------------------------- */
#include "system_process_control.h"
#include "bsp_timer.h"
#include "bsp_power.h"
#include <stdbool.h>
/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Enumeration for system time timeout status.
 *
 */
typedef enum
{
  SYS_TIME_STOP,       /**< Timer stopped*/
  SYS_TIME_NO_TIMEOUT, /**< No timeout occurred. */
  SYS_TIME_TIMEOUT,    /**< Timeout occurred. */
}
sys_time_flag_status_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern volatile sys_time_flag_status_t s_time_timeout_flag; /**< timeout flag used in higher layer */
/* Private variables -------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */
/**
 * @brief Reset the system time service.
 *
 * This function resets the BSP timer counter, clears the internal second tick,
 * and sets the system time flag status back to SYS_TIME_NO_TIMEOUT.
 *
 * @attention Should be called before starting a new timing operation.
 *
 */
void sys_time_reset(void);

/**
 * @brief  Configure and start system timer based on process state.
 *
 * This function sets up the BSP timer with a timeout threshold
 * that depends on the current running process state. After initialization,
 * the timer interrupt is started and the timeout flag is reset.
 *
 * @param[in]  state  Current system process state to determine timer threshold.
 *
 */
void sys_time_set(sys_process_running_state_t state);

/**
 * @brief  Stop system timer and clear related states.
 *
 * This function resets the software tick counter, clears the threshold,
 * resets the hardware timer, updates the system timeout flag, and stops
 * the timer interrupt.
 *
 * @return  None
 */
void sys_time_stop(void);

/**
 * @brief  Put system into sleep mode.
 *
 * This function calls the BSP power driver to place the MCU into
 * sleep mode until an interrupt occurs.
 *
 * @return  None
 */
void sys_time_sleep_mode(void);

/**
 * @brief Provides a delay in milliseconds for system-level timing operations.
 *
 * @param milisecond Duration of the delay in milliseconds.
 */
void sys_time_delay(uint32_t milisecond);

#endif //__SYS_TIME_H

/* End of file ------------------------------------------------------- */
