/**
 * @file       system_process_control.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-15
 * @author     Hai Tran
 *
 * @brief      System process control module.
 *             It handles state transitions, sends commands to the UI
 *             and data manager, input manager and performs minor auxiliary
 *             actions.
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYSTEM_STATE_CONTROL_H
#define __SYSTEM_STATE_CONTROL_H

/* Includes ----------------------------------------------------------- */
#include "system_ui.h"
#include  "system_input_manager.h"
#include "system_data_manager.h"
#include "bsp_buzzer.h"
/* Public defines ----------------------------------------------------- */
#define FSM_TABLE_RUNNING_SIZE    (100)
#define RUNNING_STATE_SIZE		    (22)
#define EVENT_MAX			            (19)
#define RUNNING_STATE_MAX	        RUNNING_STATE_SIZE
/* Public enumerate/structure ----------------------------------------- */
typedef void (*handler_data_t)(void);

/**
 * @brief Main state system
*/
typedef enum
{
  SYS_PROCESS_STATE_IDLE,
  SYS_PROCESS_STATE_VERIFY,
  SYS_PROCESS_STATE_RUNNING,
  SYS_PROCESS_STATE_WAIT_SLEEP,
  SYS_PROCESS_STATE_SLEEP
}
sys_process_state_t;

/**
 * @brief Sub state in running state
*/
typedef enum
{
  SYS_PROCESS_RUN_MENU_MAIN,

  SYS_PROCESS_RUN_MENU_HISTORY,
  SYS_PROCESS_RUN_MENU_HISTORY_GRAPH,

  SYS_PROCESS_RUN_MENU_SETTING,

  SYS_PROCESS_RUN_MENU_VERIFY,

  SYS_PROCESS_RUN_HISTORY_LIST,
  SYS_PROCESS_RUN_GRAPH_SPO2,
  SYS_PROCESS_RUN_GRAPH_HEART_RATE,

  SYS_PROCESS_RUN_DELETE_HISTORY,

  SYS_PROCESS_RUN_SETTING_TIME,
  SYS_PROCESS_RUN_SETTING_CONTRAST,
  SYS_PROCESS_RUN_SETTING_VOLUME,
  SYS_PROCESS_RUN_SETTING_VERIFY, // new
  SYS_PROCESS_RUN_SET_STATUS_VERIFY,// new
  SYS_PROCESS_RUN_SET_NEW_PASSWORD,// new
  SYS_PROCESS_RUN_SET_NEW_RFID, // new

  SYS_PROCESS_RUN_MEASURE,
  SYS_PROCESS_RUN_MEASURING,
  SYS_PROCESS_RUN_MEASURE_RESULT,

  SYS_PROCESS_RUN_VERIFY_PASSWORD,
  SYS_PROCESS_RUN_VERIFY_RFID,

  SYS_PROCESS_RUN_TURN_OFF
}
sys_process_running_state_t;

/**
 * @brief State running table
 */
typedef struct
{
  sys_process_running_state_t current_state; // Current state
  int selected; // Current selected
  sys_input_event_t event; // Event activate
  sys_process_running_state_t next_state; // Next state
  void (*action)(); // Action when transition
}
sys_process_state_running_transition_t;

/* Public macros ------------------------------------------------------ */


/* Public variables --------------------------------------------------- */


/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize system process control
 */
void sys_process_control_init(void);

/**
 * @brief  Process FSM transition based on input event
 *
 * @param[in]  event   Input event
 * 
 * @return Next running substate
 */
sys_process_running_state_t sys_process_running_state_control(sys_input_event_t event);

/**
 * @brief  Get UI type for a given state
 *
 * @param[in]  state   Running substate
 * 
 * @return UI type corresponding to state
 */
sys_ui_type_t sys_process_ui_request(sys_process_running_state_t state);

/**
 * @brief  Update UI context for given state
 *
 * @param[in]  ui        UI type
 * @param[in]  ui_info   Pointer to UI info structure
 */
void sys_process_ui_context_update(sys_ui_type_t ui, sys_ui_info_t *ui_info);

/**
 * @brief  Handle input processing for given state
 *
 * @param[in]  state   Running substate
 * 
 * @return Input manager state
 */
sys_input_manager_state_t sys_process_input(sys_process_running_state_t state);
#endif // __SYSTEM_STATE_CONTROL_H

/* End of file -------------------------------------------------------- */
