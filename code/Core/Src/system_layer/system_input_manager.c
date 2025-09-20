/**
 * @file       system_input_manager.c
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

/* Includes ----------------------------------------------------------- */
#include "system_input_manager.h"
#include <string.h>
/* Private defines ---------------------------------------------------- */
#define SYS_INPUT_NONE_RFID_CODE    ("0000000000")
/* Private enumerate/structure ---------------------------------------- */
typedef enum
{
	SYS_INPUT_SEN_IDLE,
	SYS_INPUT_SEN_BEGIN
} input_sensor_start_t;

typedef enum
{
	SYS_INPUT_SEN_PENDING,
	SYS_INPUT_SEN_DONE
} input_sensor_state_t;

/* Private macros ----------------------------------------------------- */

/* Private variables -------------------------------------------------- */

// testing variables, replace by local when release
uint8_t s_input_btn = 0;
//uint32_t input_rfid = 0;

uint8_t input_sensor_state = 0; // change it when formatting
uint8_t input_sensor_start = 0; // change it when formatting

common_patient_data_t input_patient_data;

bsp_rfid_opeation_status_t status = BSP_RFID_OPERATION_STATUS_SUCCESS;

sys_input_rfid_event_state_t s_input_rfid_state = SYS_INPUT_CHECK_RFID;
/* Public variables --------------------------------------------------- */
uint8_t s_input_valid_rfid[SYS_INPUT_RFID_CODE_LENGHT] = "10005E216F"; // default valid rfid
uint32_t s_input_valid_password = 235; // Default

/* Private function prototypes ---------------------------------------- */
sys_input_event_t btn_to_event(uint8_t btn);
uint8_t uid_buff[BSP_RFID_UID_LENGTH];
/* Function definitions ----------------------------------------------- */
void sys_input_init(void)
{
  bsp_rfid_init();
  bsp_hr_spo2_init(&hr_spo2_sen_1);
	bsp_touch_pad_init();
}

sys_input_event_t sys_input_manager(sys_input_manager_state_t state)
{
	sys_input_event_t event = SYS_INPUT_EVENT_NONE;

	switch (state)
	{
	case SYS_INPUT_STATE_BTN:
	{
		// read button
		s_input_btn = bsp_touch_pad_read(&tp1);
		// make event
		if (s_input_btn != 0)
		{
			if (s_input_btn == 13)
			{
				s_input_btn = 0;
			}

			event = btn_to_event(s_input_btn);
		}

		break;
	}
	case SYS_INPUT_STATE_RFID:
	{
		// read id
	  status = bsp_rfid_read(&rfid1);
	  memcpy(uid_buff, rfid1.uid, BSP_RFID_UID_LENGTH);

	  // case 1: identify
	  if(s_input_rfid_state == SYS_INPUT_CHECK_RFID)
	  {

	    if (strcmp(rfid1.uid, s_input_valid_rfid) == 0)
      {
        event = SYS_INPUT_EVENT_CHECK_OK;
        memset(rfid1.uid, 0, BSP_RFID_UID_LENGTH);
        break;
      }
	  }
	  // case 2: just read
	  else
	  {
	    if(status != BSP_RFID_OPERATION_STATUS_FAILED)
      {
          event = SYS_INPUT_EVENT_CHECK_OK;
          // Still storage id in rfid1
          break;
      }

	  }


		// read button
		s_input_btn = bsp_touch_pad_read(&tp1);
		// make event
		if (s_input_btn != 0)
		{
			if (s_input_btn == 13)
			{
				s_input_btn = 0;
			}

			event = btn_to_event(s_input_btn);
		}

		break;
	}
	case SYS_INPUT_STATE_SENSOR_DETECT:
	{
		//Detect start
	  input_sensor_start = bsp_hr_spo2_detect_finger(&hr_spo2_sen_1);
		/*If detect user put on device*/
		if (input_sensor_start == SYS_INPUT_SEN_BEGIN)
		{
			event = SYS_INPUT_EVENT_MEASURE_START;
			input_sensor_start = SYS_INPUT_SEN_IDLE;
		}
		else
		{
			// read button
			s_input_btn = bsp_touch_pad_read(&tp1);
			// make event
			if (s_input_btn)
			{
				event = btn_to_event(s_input_btn);
			}
		}

		break;
	}
	case SYS_INPUT_STATE_SENSOR:
	{
		//Read sensor
	  input_sensor_state = bsp_hr_spo2_measure(&hr_spo2_sen_1);
		//Make event
		if (input_sensor_state == SYS_INPUT_SEN_DONE)
		{
		  input_patient_data = bsp_hr_spo2_get_value();
			event = SYS_INPUT_EVENT_MEASURE_DONE;
			input_sensor_state = SYS_INPUT_SEN_PENDING;
			break;
		}
		else
		{
		  event = SYS_INPUT_EVENT_NONE;
		}
		break;
	}
	}
	return event;
}

uint8_t sys_input_get_btn_pressed(void)
{
	return s_input_btn;
}

common_patient_data_t sys_input_get_current_data(void)
{
	return input_patient_data;
}

void sys_input_change_input_rfid_state(sys_input_rfid_event_state_t rfid_state)
{
  s_input_rfid_state = rfid_state;
}
void sys_input_get_new_rfid_code(uint8_t* rfid_code)
{
  memcpy(rfid_code, uid_buff, SYS_INPUT_RFID_CODE_LENGHT); // Assign new rfid code
  memset(uid_buff, 0, BSP_RFID_UID_LENGTH); // Delete after assign
}
/* Private definitions ----------------------------------------------- */
sys_input_event_t btn_to_event(uint8_t btn)
{
	sys_input_event_t event_buffer;
	if (btn < 10)
	{
		event_buffer = SYS_INPUT_EVENT_BTN_NUMBER;
	}
	else
	{
		event_buffer = btn;
	}
	return event_buffer;
}

void sys_input_reset()
{
	s_input_btn = 0;
}
/* End of file -------------------------------------------------------- */
