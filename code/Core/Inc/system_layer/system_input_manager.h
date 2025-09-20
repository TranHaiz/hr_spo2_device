/**
 * @file       system_input_manager.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-15
 * @author     Hai Tran
 *
 * @brief      System input manager module.
 *             It manages supported inputs and sends the corresponding
 *             data to the process control module.
 */



/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYSTEM_INPUT_MANAGER_H
#define	__SYSTEM_INPUT_MANAGER_H

/* Includes ----------------------------------------------------------- */
#include "bsp_screen.h"
#include "bsp_touch_pad.h"
#include "bsp_rfid.h"
#include "bsp_hr_spo2.h"
/* Public defines ----------------------------------------------------- */
#define	SYS_INPUT_VALID_PASS	        (235)
#define SYS_INPUT_RFID_CODE_LENGHT    (11)
#define SYS_INPUT_PASSWORD_LENGHT     (8)

//#define SYS_INPUT_VALID_RFID	  ("E1DC60A3FE")
#define SYS_INPUT_VALID_RFID    ("10005E216F")
/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief  System input manager states
 */
typedef enum
{
	SYS_INPUT_STATE_BTN,
	SYS_INPUT_STATE_RFID,
	SYS_INPUT_STATE_SENSOR_DETECT,
	SYS_INPUT_STATE_SENSOR
}
sys_input_manager_state_t;

/**
 * @brief  System input events
 */
typedef enum
{
  SYS_INPUT_EVENT_NONE    		  = 0,
  SYS_INPUT_EVENT_BTN_NUMBER  	= 1,
  SYS_INPUT_EVENT_BTN_QUIT    	= 10,
  SYS_INPUT_EVENT_BTN_UP      	= 11,
  SYS_INPUT_EVENT_BTN_OK      	= 12,
  SYS_INPUT_EVENT_BTN_LEFT    	= 14,
  SYS_INPUT_EVENT_BTN_DOWN    	= 15,
  SYS_INPUT_EVENT_BTN_RIGHT   	= 16,
  SYS_INPUT_EVENT_CHECK_OK		  = 17, // Use for check or read rfid
  SYS_INPUT_EVENT_MEASURE_START	= 18,
  SYS_INPUT_EVENT_MEASURE_DONE 	= 19,

  SYS_INPUT_EVENT_TIMEOUT       = 20,
}
sys_input_event_t;

// Because the old version just read rfid end return CHECK_OK so it is created
typedef enum
{
  SYS_INPUT_CHECK_RFID,
  SYS_INPUT_READ_RFID
}
sys_input_rfid_event_state_t;
/* Public macros ------------------------------------------------------ */


/* Public variables --------------------------------------------------- */
extern uint8_t s_input_valid_rfid[SYS_INPUT_RFID_CODE_LENGHT];
extern uint32_t s_input_valid_password;

/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize system input manager
 */
void sys_input_init(void);

/**
 * @brief  Handle input for a given input manager state
 *
 * @param[in]  state   Input source state
 *
 * @return Event corresponding to the input
 */
sys_input_event_t sys_input_manager(sys_input_manager_state_t state);

/**
 * @brief  Get last pressed button
 *
 * @return Button code
 */
uint8_t sys_input_get_btn_pressed(void);

/**
 * @brief  Get current patient data from input manager
 *
 * @return Current patient data
 */
common_patient_data_t sys_input_get_current_data(void);

/**
 * @brief  Reset input manager state
 */
void sys_input_reset();

void sys_input_change_input_rfid_state(sys_input_rfid_event_state_t rfid_state);
void sys_input_get_new_rfid_code(uint8_t* rfid_code);
#endif // __SYSTEM_INPUT_MANAGER_H
/* End of file -------------------------------------------------------- */

