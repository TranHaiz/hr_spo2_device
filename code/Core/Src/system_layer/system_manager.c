/**
 * @file       system_manager.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-28
 * @author     Hai Tran
 *
 * @brief      System manager module.
 *             It controls the overall work flow and manages data flow
 *             between system services and modules, including input manager,
 *             process control, UI updates, system time and data management.
 *
 */

/* Includes ----------------------------------------------------------- */
#include "system_manager.h"

/* Private defines ---------------------------------------------------- */


/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */

/* Private variables -------------------------------------------------- */
sys_input_event_t event = SYS_INPUT_EVENT_NONE;

sys_process_running_state_t state = SYS_PROCESS_RUN_MENU_VERIFY;

sys_ui_type_t ui;

sys_ui_info_t ui_data = (sys_ui_info_t){0};

sys_input_manager_state_t input = SYS_INPUT_STATE_BTN;
/* Private function prototypes ---------------------------------------- */

/* Function definitions ----------------------------------------------- */
void sys_manager_init(void)
{
  sys_process_control_init();
  sys_input_init();
  sys_ui_init();
  sys_data_init();
  sys_time_set(state);
  //HAL_Delay(1000);
  sys_time_delay(1000);
}

void sys_manager_running(void)
{
    if (s_time_timeout_flag != SYS_TIME_TIMEOUT)
    {
      event = sys_input_manager(input);
    }
    else if (s_time_timeout_flag == SYS_TIME_TIMEOUT)
    {
      event = SYS_INPUT_EVENT_TIMEOUT;
      // Stop timer count
      sys_time_stop();
    }

    //Running when event come
    if(event != SYS_INPUT_EVENT_NONE)
    {
      //Set new state if have
      state = sys_process_running_state_control(event);

      //Set new timeout base on state
      sys_time_set(state);

      //Update UI
      ui = sys_process_ui_request(state);
      sys_process_ui_context_update(ui, &ui_data);
      sys_ui_display_control(ui, ui_data);

      //Input process
      input = sys_process_input(state);

      //Update data flow control
      event = SYS_INPUT_EVENT_NONE;
      sys_input_reset();

      // Reset timeout flag
      sys_time_reset();
    }
    if(state == SYS_PROCESS_RUN_MEASURING)
    {
      //HAL_Delay(10);
      sys_time_delay(10);
    }
    else if(state != SYS_PROCESS_RUN_VERIFY_RFID)
    {
      //HAL_Delay(1);
      sys_time_delay(1);
    }

}
/* Private definitions ----------------------------------------------- */

/* End of file -------------------------------------------------------- */
