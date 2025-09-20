
/**
 * @file       system_process_control.c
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


/* Includes ----------------------------------------------------------- */
#include "system_process_control.h"
#include "bsp_power.h"
/* Private defines ---------------------------------------------------- */
#define UI_REQUEST_VER_2

//Maximum Ox scope can be changed
#define	SYS_PROCESS_NUM_SCOPES						(6)
/* Private enumerate/structure ---------------------------------------- */

/**
 * @brief   Request flag to update the UI.
 */
typedef enum
{
	SYS_PROCESS_REQUEST_UI_NONE,
	SYS_PROCESS_REQUEST_UI
}
sys_process_request_ui_t;

/**
 * @brief   Sensitivity settings for screen contrast and buzzer volume.
 */
typedef struct
{
	uint8_t volume_info;
	uint8_t contrast_info;
}
sys_process_sensity_t;

/**
 * @brief   UI context buffer, mapped to the corresponding sys_ui_type_t.
 *
 * @details Stores all runtime information used by the UI system,
 *          including:
 *          	- Current menu pointer and navigation state.
 *          	- Patient data (current and past records).
 *          	- Graph information for displaying history or measurements.
 *          	- System time information.
 *          	- User sensitivity settings (contrast, volume).
 *          	- Password buffer for verification.
 *          	- Verify status (on/off)
 */
typedef struct
{
	sys_ui_pointer_t pointer;
	common_menu_type_t *menu;

	common_patient_record_t *past_records;
	common_patient_data_t current_record;
	sys_ui_graph_infor_t graph_info;

	common_timeline_t time;

	sys_process_sensity_t sensity;
	uint32_t password_buff;

	bool verify_status;
}
sys_process_ui_context_t;
/* Private macros ----------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */
/* ----------------- VERIFY ----------------- */
/**
 * @brief Handle entering new password
 */
static void handle_enter_password(void);

/**
 * @brief Handle deleting password
 */
static void handle_delete_password(void);

/**
 * @brief Handle checking password validity
 */
static void handle_check_password(void);

/**
 * @brief Reset password to default (0)
 */
static void handle_reset_password(void);

/**
 * @brief Handle verification success
 */
static void handle_verify_ok(void);
/* ----------------- MAIN MENU ----------------- */

/* ----------------- MENU HISTORY ----------------- */
/**
 * @brief Handle deleting selected history data
 */
static void handle_delete_data(void);

/* ----------------- MENU HISTORY LIST ----------------- */

/* ----------------- MENU SETTING ----------------- */
/**
 * @brief Save new setting configuration
 */
static void handle_save_new_setting(void);

/* ----------------- SETTING TIME ----------------- */
/**
 * @brief Start time setting
 */
static void handle_set_time_strart(void);

/**
 * @brief   Format the given time structure into a valid datetime.
 */
static void handle_format_time(common_timeline_t *time);

/**
 * @brief Increment time value
 */
static void handle_set_time_inc(void);

/**
 * @brief Decrement time value
 */
static void handle_set_time_dec(void);

/**
 * @brief		Setting time by number
*/
static void handle_set_time_enter_num(void);

/**
 * @brief Save time setting confirmation
 */
static void handle_set_time_save_ok(void);


/* ----------------- SETTING CONTRAST ----------------- */
/**
 * @brief Increase display contrast
 */
static void handle_set_contrast_inc(void);

/**
 * @brief Decrease display contrast
 */
static void handle_set_contrast_dec(void);

/**
 * @brief Set contrast via numeric input
 */
static void handle_set_contrast_numbers(void);

/* ----------------- SETTING VOLUME ----------------- */
/**
 * @brief Increase volume
 */
static void handle_set_volume_inc(void);

/**
 * @brief Decrease volume
 */
static void handle_set_volume_dec(void);

/**
 * @brief Set volume via numeric input
 */
static void handle_set_volume_numbers(void);
/* ----------------- SETTING VERIF------------- */
/**
 * @brief Set status verify on/off(on = 1, off = 0)
 */
static void handle_change_status_verify(void);
/* ----------------- SETTING RFID------------- */
/**
 * @brief Set up to read new rfid code
 */
static void handle_set_up_read_new_rfid(void);

/**
 * @brief Set up default mode rfid
 */
static void handle_set_default_read_rfid(void);

/**
 * @brief Save new rfid code
 */
static void handle_save_new_rfid_code(void);

/* ----------------- SETTING PASSWORD------------- */
/**
 * @brief Save new password code
 */
static void handle_save_new_password(void);
/* ----------------- MEASURE ----------------- */

/* ----------------- MEASURING ----------------- */
/**
 * @brief Handle measuring sensor data
 */
static void handle_measuring_sensor_data(void);

/* ----------------- MEASURE RESULT ----------------- */
/**
 * @brief Save measurement result to memory
 */
static void handle_save_data(void);
/* ----------------- GRAPH  ----------------- */
/**
 * @brief Display graph on screen
 */
static void handle_graph(void);

/**
 * @brief Shift graph view to the right
 */
static void handle_shift_right_graph(void);

/**
 * @brief Shift graph view to the left
 */
static void handle_shift_left_graph(void);

/**
 * @brief Zoom out graph display
 */
static void handle_zoom_out_graph(void);

/**
 * @brief Zoom in graph display
 */
static void handle_zoom_in_graph(void);
/* ----------------- HISTORY LIST ----------------- */
/**
 * @brief Plot history list on display
 */
static void handle_plot_history_list(void);

/**
 * @brief Move selection down in history list
 */
static void handle_inc_history_list(void);

/**
 * @brief Move selection up in history list
 */
static void handle_dec_history_list(void);

/* ----------------- DELETE HISTORY ----------------- */

/* ----------------- TURN OFF ----------------- */
/**
 * @brief 	Reset and turn off all
 */
static void handle_turn_off_ok(void);

/* ----------------- COMMMON FUNCTION ----------------- */
/**
 * @brief Navigate to next menu
 */
static void handle_next_menu(void);

/**
 * @brief Navigate to previous menu
 */
static void handle_prev_menu(void);

/**
 * @brief Increment selection point
 */
static void handle_inc_point(void);

/**
 * @brief Decrement selection point
 */
static void handle_dec_point(void);

/**
 * @brief Reset selection point
 */
static void handle_reset_point(void);

/* Private variables -------------------------------------------------- */
static sys_process_ui_context_t ui_context = {0}; //UI context buffer
static sys_process_request_ui_t s_request_ui = 0; //Request update UI flag
static sys_process_running_state_t s_curent_running_state = SYS_PROCESS_RUN_MENU_VERIFY;

//Ox scope list
const bsp_screen_scope_t s_process_ox_scope[SYS_PROCESS_NUM_SCOPES] =
{
	BSP_SCREEN_SCOPE_x30,
	BSP_SCREEN_SCOPE_x20,
	BSP_SCREEN_SCOPE_x15,
	BSP_SCREEN_SCOPE_x10,
	BSP_SCREEN_SCOPE_x5,
	BSP_SCREEN_SCOPE_x2
};

// Maximum selectable items in each system running state
const int max_select[RUNNING_STATE_SIZE] =
{
    [SYS_PROCESS_RUN_MENU_MAIN]              = 4,
    [SYS_PROCESS_RUN_MENU_HISTORY]           = 3,
    [SYS_PROCESS_RUN_MENU_HISTORY_GRAPH]     = 2,
    [SYS_PROCESS_RUN_MENU_SETTING]           = 4,
    [SYS_PROCESS_RUN_SETTING_TIME]           = 7,
    [SYS_PROCESS_RUN_SETTING_VERIFY]         = 3,
    [SYS_PROCESS_RUN_MEASURE_RESULT]         = 3,
		[SYS_PROCESS_RUN_MENU_VERIFY]		 				 = 2
};

// Maximum scroll in each system running state, max option actual in screen
const int max_scroll[RUNNING_STATE_SIZE] =
{
    [SYS_PROCESS_RUN_MENU_MAIN]              = 3,
    [SYS_PROCESS_RUN_MENU_HISTORY]           = 2,
    [SYS_PROCESS_RUN_MENU_HISTORY_GRAPH]     = 2,
		[SYS_PROCESS_RUN_HISTORY_LIST]     		 	 = 2,
    [SYS_PROCESS_RUN_MENU_SETTING]           = 3,
    [SYS_PROCESS_RUN_SETTING_VERIFY]         = 3,
		[SYS_PROCESS_RUN_MENU_VERIFY]			 			 = 2
};

//UI correspond in each system running state
const sys_ui_type_t ui_request_table[RUNNING_STATE_SIZE] =
{
    [SYS_PROCESS_RUN_MENU_MAIN]        	 	= SYS_UI_MENU,
    [SYS_PROCESS_RUN_MENU_HISTORY]     	 	= SYS_UI_MENU,
    [SYS_PROCESS_RUN_MENU_HISTORY_GRAPH] 	= SYS_UI_MENU,
    [SYS_PROCESS_RUN_MENU_SETTING]     		= SYS_UI_MENU,
    [SYS_PROCESS_RUN_HISTORY_LIST]     		= SYS_UI_HISTORY_LIST,
    [SYS_PROCESS_RUN_GRAPH_SPO2]       		= SYS_UI_GRAPH_SPO2,
    [SYS_PROCESS_RUN_GRAPH_HEART_RATE] 		= SYS_UI_GRAPH_HEART_RATE,
    [SYS_PROCESS_RUN_DELETE_HISTORY]   		= SYS_UI_NONE,
    [SYS_PROCESS_RUN_SETTING_TIME]     		= SYS_UI_SET_TIME,
    [SYS_PROCESS_RUN_SETTING_CONTRAST] 		= SYS_UI_SET_CONTRAST,
    [SYS_PROCESS_RUN_SETTING_VOLUME]   		= SYS_UI_SET_VOLUME,
    [SYS_PROCESS_RUN_SETTING_VERIFY]      = SYS_UI_MENU,
    [SYS_PROCESS_RUN_SET_NEW_RFID]        = SYS_UI_VERIFY_RFID,
    [SYS_PROCESS_RUN_SET_NEW_PASSWORD]    = SYS_UI_VERIFY_PASSWORD,
    [SYS_PROCESS_RUN_SET_STATUS_VERIFY]   = SYS_UI_SET_STATUS_VERIFY,
    [SYS_PROCESS_RUN_MEASURE]          		= SYS_UI_MEASURE_ANNOUNCE,
    [SYS_PROCESS_RUN_MEASURING]        		= SYS_UI_MEASURE_WAIT,
    [SYS_PROCESS_RUN_MEASURE_RESULT]   		= SYS_UI_MEASURE_RESULT,
    [SYS_PROCESS_RUN_MENU_VERIFY]         = SYS_UI_MENU,
    [SYS_PROCESS_RUN_VERIFY_PASSWORD]  		= SYS_UI_VERIFY_PASSWORD,
    [SYS_PROCESS_RUN_VERIFY_RFID]      		= SYS_UI_VERIFY_RFID,
    [SYS_PROCESS_RUN_TURN_OFF]         		= SYS_UI_NONE
};

/**
 * @brief   FSM transition table for system running states.
 *
 * @details Each row defines:
 *          	- Current state
 *          	- Selection index (or -1 for "any")
 *          	- Input event
 *          	- Next state
 *          	- Handler function
 */
const sys_process_state_running_transition_t fsm_running_table[FSM_TABLE_RUNNING_SIZE] =
{
	{ SYS_PROCESS_RUN_MENU_MAIN, 0, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MEASURE, handle_next_menu }, //Measure display
	{ SYS_PROCESS_RUN_MENU_MAIN, 1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MENU_HISTORY, handle_next_menu },	//Menu history display
	{ SYS_PROCESS_RUN_MENU_MAIN, 2, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MENU_SETTING, handle_next_menu },	//Menu setting display
	{ SYS_PROCESS_RUN_MENU_MAIN, 3, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_TURN_OFF, handle_turn_off_ok }, //Turn off
	{ SYS_PROCESS_RUN_MENU_MAIN, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_MENU_MAIN,  handle_inc_point }, //Increase point
	{ SYS_PROCESS_RUN_MENU_MAIN, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_MENU_MAIN, handle_dec_point }, //Decrease point

	{ SYS_PROCESS_RUN_MENU_HISTORY, 0, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_HISTORY_LIST, handle_plot_history_list }, //Menu spo2 history
	{ SYS_PROCESS_RUN_MENU_HISTORY, 1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, handle_next_menu }, //Menu heart rate history
	{ SYS_PROCESS_RUN_MENU_HISTORY, 2, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MENU_HISTORY, handle_delete_data }, //Delete all history
	{ SYS_PROCESS_RUN_MENU_HISTORY, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_MENU_HISTORY, handle_inc_point },	//Increase select and scroll
	{ SYS_PROCESS_RUN_MENU_HISTORY, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_MENU_HISTORY, handle_dec_point },	//Decrease select and scroll
	{ SYS_PROCESS_RUN_MENU_HISTORY, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_MAIN, handle_prev_menu }, //Back to main menu

	{ SYS_PROCESS_RUN_HISTORY_LIST, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_HISTORY_LIST, handle_inc_history_list }, //Increase select and scroll
	{ SYS_PROCESS_RUN_HISTORY_LIST, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_HISTORY_LIST, handle_dec_history_list }, //Decrease select and scroll
	{ SYS_PROCESS_RUN_HISTORY_LIST, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_HISTORY, handle_reset_point }, //Back to menu history

	{ SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, 0, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_GRAPH_SPO2, handle_graph }, //Display graph spo2
	{ SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, 1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_GRAPH_HEART_RATE, handle_graph }, //Display graph heart rate
	{ SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, handle_inc_point }, //Increase point
	{ SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, handle_dec_point }, //Decrease point
	{ SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_HISTORY, handle_prev_menu }, //Back to menu history

	{ SYS_PROCESS_RUN_MENU_SETTING, 0, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SETTING_TIME, handle_set_time_strart }, //Display setting time
	{ SYS_PROCESS_RUN_MENU_SETTING, 1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SETTING_CONTRAST, NULL }, //Display setting contrast
	{ SYS_PROCESS_RUN_MENU_SETTING, 2, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SETTING_VOLUME, NULL }, //Display setting volume
	{ SYS_PROCESS_RUN_MENU_SETTING, 3, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SETTING_VERIFY, handle_next_menu }, //Display setting verify
	{ SYS_PROCESS_RUN_MENU_SETTING, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_MENU_SETTING, handle_inc_point },	//Increase select and scroll
	{ SYS_PROCESS_RUN_MENU_SETTING, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_MENU_SETTING, handle_dec_point }, //Decrease select and scroll
	{ SYS_PROCESS_RUN_MENU_SETTING, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_MAIN, handle_prev_menu }, //Back to main menu

	{ SYS_PROCESS_RUN_SETTING_TIME, -1, SYS_INPUT_EVENT_BTN_RIGHT, SYS_PROCESS_RUN_SETTING_TIME, handle_inc_point }, //Shift right, Select + 1
	{ SYS_PROCESS_RUN_SETTING_TIME, -1, SYS_INPUT_EVENT_BTN_LEFT, SYS_PROCESS_RUN_SETTING_TIME, handle_dec_point }, //Shift left, Select - 1
	{ SYS_PROCESS_RUN_SETTING_TIME, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_SETTING_TIME, handle_set_time_dec }, //Shift down
	{ SYS_PROCESS_RUN_SETTING_TIME, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_SETTING_TIME, handle_set_time_inc }, //Inc time
	{ SYS_PROCESS_RUN_SETTING_TIME, -1, SYS_INPUT_EVENT_BTN_NUMBER, SYS_PROCESS_RUN_SETTING_TIME, handle_set_time_enter_num }, //Enter number, display buffer
	{ SYS_PROCESS_RUN_SETTING_TIME, -1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MENU_SETTING, handle_set_time_save_ok }, //Save setting
	{ SYS_PROCESS_RUN_SETTING_TIME, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_SETTING, handle_reset_point }, //Back to menu setting

	{ SYS_PROCESS_RUN_SETTING_CONTRAST, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_SETTING_CONTRAST, handle_set_contrast_dec }, //Decrease contrast
	{ SYS_PROCESS_RUN_SETTING_CONTRAST, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_SETTING_CONTRAST, handle_set_contrast_inc }, //Increase contrast
	{ SYS_PROCESS_RUN_SETTING_CONTRAST, -1, SYS_INPUT_EVENT_BTN_NUMBER, SYS_PROCESS_RUN_SETTING_CONTRAST, handle_set_contrast_numbers }, //Set by enter number
	{ SYS_PROCESS_RUN_SETTING_CONTRAST, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_SETTING, handle_save_new_setting }, //Back to menu setting

	{ SYS_PROCESS_RUN_SETTING_VOLUME, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_SETTING_VOLUME, handle_set_volume_dec }, //Decrease volume
	{ SYS_PROCESS_RUN_SETTING_VOLUME, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_SETTING_VOLUME, handle_set_volume_inc }, //Increase volume
	{ SYS_PROCESS_RUN_SETTING_VOLUME, -1, SYS_INPUT_EVENT_BTN_NUMBER, SYS_PROCESS_RUN_SETTING_VOLUME, handle_set_volume_numbers }, //Enter number
	{ SYS_PROCESS_RUN_SETTING_VOLUME, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_SETTING, handle_save_new_setting }, //Back to menu setting

	{ SYS_PROCESS_RUN_SETTING_VERIFY, 0, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SET_STATUS_VERIFY,  NULL }, // Enter set status verify
	{ SYS_PROCESS_RUN_SETTING_VERIFY, 1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SET_NEW_PASSWORD,  NULL }, // Enter change password
	{ SYS_PROCESS_RUN_SETTING_VERIFY, 2, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SET_NEW_RFID,  handle_set_up_read_new_rfid }, // Enter change rfid
	{ SYS_PROCESS_RUN_SETTING_VERIFY, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_SETTING_VERIFY,  handle_inc_point }, // Increase point
	{ SYS_PROCESS_RUN_SETTING_VERIFY, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_SETTING_VERIFY, handle_dec_point }, // Decrease point
	{ SYS_PROCESS_RUN_SETTING_VERIFY, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_SETTING, handle_prev_menu }, // Back to menu setting

	{ SYS_PROCESS_RUN_SET_STATUS_VERIFY, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_SETTING_VERIFY,  handle_save_new_setting },// Back to menu setting verify
	{ SYS_PROCESS_RUN_SET_STATUS_VERIFY, -1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SET_STATUS_VERIFY,  handle_change_status_verify }, // Change verify status

	{ SYS_PROCESS_RUN_SET_NEW_RFID, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_SETTING_VERIFY,  handle_set_default_read_rfid },// Back to menu setting verify
	{ SYS_PROCESS_RUN_SET_NEW_RFID, -1, SYS_INPUT_EVENT_CHECK_OK, SYS_PROCESS_RUN_SETTING_VERIFY,  handle_save_new_rfid_code },// Back to menu setting verify

	{ SYS_PROCESS_RUN_SET_NEW_PASSWORD, -1, SYS_INPUT_EVENT_BTN_NUMBER, SYS_PROCESS_RUN_SET_NEW_PASSWORD, handle_enter_password }, //Enter number password
	{ SYS_PROCESS_RUN_SET_NEW_PASSWORD, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_SET_NEW_PASSWORD, handle_delete_password }, //Delete pass
	{ SYS_PROCESS_RUN_SET_NEW_PASSWORD, -1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_SETTING_VERIFY, handle_save_new_password }, // Save new password
	{ SYS_PROCESS_RUN_SET_NEW_PASSWORD, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_SETTING_VERIFY, handle_reset_password }, // Back to menu setting verify

	{ SYS_PROCESS_RUN_MEASURE, -1, SYS_INPUT_EVENT_MEASURE_START, SYS_PROCESS_RUN_MEASURING, NULL }, //Polling sensor, display wait menu
	{ SYS_PROCESS_RUN_MEASURE, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_MAIN, handle_reset_point }, //Back to main menu

	{ SYS_PROCESS_RUN_MEASURING, -1, SYS_INPUT_EVENT_MEASURE_DONE, SYS_PROCESS_RUN_MEASURE_RESULT, handle_measuring_sensor_data }, //Result coming

	{ SYS_PROCESS_RUN_MEASURE_RESULT, -1, SYS_INPUT_EVENT_BTN_RIGHT, SYS_PROCESS_RUN_MEASURE_RESULT, handle_inc_point }, //Shift right, select + 1
	{ SYS_PROCESS_RUN_MEASURE_RESULT, -1, SYS_INPUT_EVENT_BTN_LEFT, SYS_PROCESS_RUN_MEASURE_RESULT, handle_dec_point }, //Shift left, select - 1
	{ SYS_PROCESS_RUN_MEASURE_RESULT, 0, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MENU_MAIN, handle_save_data }, //Save and quit
	{ SYS_PROCESS_RUN_MEASURE_RESULT, 1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MEASURE, handle_reset_point }, //Don't save and try again
	{ SYS_PROCESS_RUN_MEASURE_RESULT, 2, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_MEASURE, handle_save_data }, //Save and try again

	{ SYS_PROCESS_RUN_GRAPH_SPO2, -1, SYS_INPUT_EVENT_BTN_RIGHT, SYS_PROCESS_RUN_GRAPH_SPO2, handle_shift_right_graph }, //Shift right, select + 1
	{ SYS_PROCESS_RUN_GRAPH_SPO2, -1, SYS_INPUT_EVENT_BTN_LEFT, SYS_PROCESS_RUN_GRAPH_SPO2, handle_shift_left_graph }, //Shift left, select - 1
	{ SYS_PROCESS_RUN_GRAPH_SPO2, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_GRAPH_SPO2, handle_zoom_out_graph }, //Zoom out
	{ SYS_PROCESS_RUN_GRAPH_SPO2, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_GRAPH_SPO2, handle_zoom_in_graph }, //Zoom in
	{ SYS_PROCESS_RUN_GRAPH_SPO2, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, handle_reset_point }, //Back to menu history graph

	{ SYS_PROCESS_RUN_GRAPH_HEART_RATE, -1, SYS_INPUT_EVENT_BTN_RIGHT, SYS_PROCESS_RUN_GRAPH_HEART_RATE, handle_shift_right_graph }, //Shift right, select + 1
	{ SYS_PROCESS_RUN_GRAPH_HEART_RATE, -1, SYS_INPUT_EVENT_BTN_LEFT, SYS_PROCESS_RUN_GRAPH_HEART_RATE, handle_shift_left_graph }, //Shift left, select - 1
	{ SYS_PROCESS_RUN_GRAPH_HEART_RATE, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_GRAPH_HEART_RATE, handle_zoom_out_graph }, //Zoom out, scroll + 1
	{ SYS_PROCESS_RUN_GRAPH_HEART_RATE, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_GRAPH_HEART_RATE, handle_zoom_in_graph }, //Zoom in, scroll - 1
	{ SYS_PROCESS_RUN_GRAPH_HEART_RATE, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_HISTORY_GRAPH, handle_reset_point }, //Back to menu graph 

	{ SYS_PROCESS_RUN_MENU_VERIFY, 0, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_VERIFY_PASSWORD, NULL }, //Enter password verify
	{ SYS_PROCESS_RUN_MENU_VERIFY, 1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_VERIFY_RFID, NULL }, //Enter RFID verify
	{ SYS_PROCESS_RUN_MENU_VERIFY, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_MENU_VERIFY,  handle_inc_point }, //Increase point
	{ SYS_PROCESS_RUN_MENU_VERIFY, -1, SYS_INPUT_EVENT_BTN_UP, SYS_PROCESS_RUN_MENU_VERIFY,  handle_dec_point }, //Decrease point

	{ SYS_PROCESS_RUN_VERIFY_PASSWORD, -1, SYS_INPUT_EVENT_BTN_NUMBER, SYS_PROCESS_RUN_VERIFY_PASSWORD, handle_enter_password }, //Enter number password
	{ SYS_PROCESS_RUN_VERIFY_PASSWORD, -1, SYS_INPUT_EVENT_BTN_DOWN, SYS_PROCESS_RUN_VERIFY_PASSWORD, handle_delete_password }, //Delete pass
	{ SYS_PROCESS_RUN_VERIFY_PASSWORD, -1, SYS_INPUT_EVENT_BTN_OK, SYS_PROCESS_RUN_VERIFY_PASSWORD, handle_check_password }, // Verify
	{ SYS_PROCESS_RUN_VERIFY_PASSWORD, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_VERIFY, handle_reset_password }, // Back to verify menu
	//{ RUN_VERIFY_PASSWORD, -1, EVENT_CHECK_OK, RUN_MENU_MAIN, NULL }, //Verify completely

	{ SYS_PROCESS_RUN_VERIFY_RFID, -1, SYS_INPUT_EVENT_CHECK_OK, SYS_PROCESS_RUN_MENU_MAIN, handle_verify_ok }, //Verify completely

	/*This is potential BUG*/
	{ SYS_PROCESS_RUN_VERIFY_RFID, -1, SYS_INPUT_EVENT_BTN_QUIT, SYS_PROCESS_RUN_MENU_VERIFY, NULL }, //Back to verify menu
};
/* Public variables --------------------------------------------------- */

/* Function definitions ----------------------------------------------- */
void sys_process_control_init(void)
{
	//Get lastest setting
	common_cfg_t lastest_cfg = sys_data_get_lastest_setting();

	//Assign to buffer
	ui_context.sensity.contrast_info = lastest_cfg.screen_contrast;
	ui_context.sensity.volume_info 	= lastest_cfg.buzzer_volume;
	ui_context.verify_status = lastest_cfg.verify_status;
	s_input_valid_password = (lastest_cfg.password)? lastest_cfg.password : s_input_valid_password;
  if(memcmp(lastest_cfg.uid, SYS_INPUT_NONE_RFID_CODE, SYS_INPUT_RFID_CODE_LENGHT) != 0)
  {
    memcpy(s_input_valid_rfid, lastest_cfg.uid, SYS_INPUT_RFID_CODE_LENGHT);
  }
	// Set default UI base on status verify ON or OFF
	if(ui_context.verify_status)
	{
	  ui_context.menu = &menu_verify;
	  s_curent_running_state = SYS_PROCESS_RUN_MENU_VERIFY;
	}
	else
	{
	  ui_context.menu = &menu_main;
	  s_curent_running_state = SYS_PROCESS_RUN_MENU_MAIN;
	}


	//Setup buzzer
	bsp_buzzer_init(&buzzer_1);
	bsp_buzzer_set_volume(&buzzer_1, ui_context.sensity.volume_info);
}

sys_process_running_state_t sys_process_running_state_control(sys_input_event_t event)
{
  /* --- 1. Handle timeout event (auto power-off) --- */
  if (event == SYS_INPUT_EVENT_TIMEOUT)
  {
		//Set state to SYS_PROCESS_RUN_TURN_OFF
    s_curent_running_state = SYS_PROCESS_RUN_TURN_OFF;
		//Execute shutdown actions
    handle_turn_off_ok();

    return s_curent_running_state;
  }

	/* --- 2. Wake up if the system was in TURN_OFF state --- */
  if(s_curent_running_state == SYS_PROCESS_RUN_TURN_OFF)
  {
		//Set to default state
    if(ui_context.verify_status)
    {
      s_curent_running_state = SYS_PROCESS_RUN_MENU_VERIFY;
    }
    else
    {
      s_curent_running_state = SYS_PROCESS_RUN_MENU_MAIN;
    }
		//Turn on screen
	  bsp_screen_turn_on(&screen_1);
		//Request UI
	  s_request_ui = SYS_PROCESS_REQUEST_UI;
	  // Set mode read RFID
	  sys_input_change_input_rfid_state(SYS_INPUT_CHECK_RFID);
	  
		return s_curent_running_state;
  }

	/* --- 3. Search the FSM transition table for a valid match --- */
	for (int i = 0; i < FSM_TABLE_RUNNING_SIZE; i++)
	{
		int match_state = (s_curent_running_state == fsm_running_table[i].current_state);
		int match_event = (event == fsm_running_table[i].event);
		int match_selected = (ui_context.pointer.select == fsm_running_table[i].selected)
				|| (fsm_running_table[i].selected == -1);

		//If all conditions are satisfied → perform state transition
		if (match_state && match_event && match_selected)
		{
			s_curent_running_state = fsm_running_table[i].next_state;

			//Execute associated action (if any)
			if (fsm_running_table[i].action != NULL)
			{
				fsm_running_table[i].action();
			}

			//Mark that UI needs to be refreshed
			s_request_ui = SYS_PROCESS_REQUEST_UI;
			break;
		}
	}

	return s_curent_running_state;
}

sys_ui_type_t sys_process_ui_request(sys_process_running_state_t state)
{
	// Case 1: No UI update request → return "no UI"
	if(s_request_ui == SYS_PROCESS_REQUEST_UI_NONE)
	{
		return SYS_UI_NONE;
	}
	//Case 2: UI update requested → return mapped UI and reset request flag
	else
	{
		s_request_ui = SYS_PROCESS_REQUEST_UI_NONE;
		return ui_request_table[state];
	}

}

void sys_process_ui_context_update(sys_ui_type_t ui, sys_ui_info_t *ui_info)
{
	*ui_info = (sys_ui_info_t){0};
	switch (ui)
	{
	case SYS_UI_MENU:
	{
		ui_info->menu_info.menu = ui_context.menu;
		ui_info->menu_info.pointer.select = ui_context.pointer.select;
		ui_info->menu_info.pointer.scroll = ui_context.pointer.scroll;
		break;
	}
	case SYS_UI_HISTORY_LIST:
	{
		ui_info->list_info.records = ui_context.past_records;
		ui_info->list_info.select = ui_context.pointer.scroll;
		break;
	}
	case SYS_UI_GRAPH_SPO2:
	{
		ui_info->graph_info.scope = s_process_ox_scope[ui_context.pointer.scroll];
		ui_info->graph_info.graph_data = sys_data_get_data_graph_spo2(ui_context.pointer.select,
																	  ui_context.graph_info.lenght);
		ui_info->graph_info.lenght = ui_context.graph_info.lenght;
		break;
	}
	case SYS_UI_GRAPH_HEART_RATE:
	{
		ui_info->graph_info.scope = s_process_ox_scope[ui_context.pointer.scroll];
		ui_info->graph_info.graph_data = sys_data_get_data_graph_hr(ui_context.pointer.select,
																	ui_context.graph_info.lenght);
		ui_info->graph_info.lenght = ui_context.graph_info.lenght;

		break;
	}
	case SYS_UI_MEASURE_RESULT:
	{
		ui_info->msr_result_info.data = ui_context.current_record;
		ui_info->msr_result_info.select = ui_context.pointer.select;
		break;
	}
	case SYS_UI_VERIFY_PASSWORD:
	{
		ui_info->password_info = ui_context.password_buff;
		break;
	}
	case SYS_UI_SET_TIME:
	{
		ui_info->time_setting_info.time = ui_context.time;
		ui_info->time_setting_info.select = ui_context.pointer.select;
		break;
	}
	case SYS_UI_SET_CONTRAST:
	{
		ui_info->contrast_info = ui_context.sensity.contrast_info;
		break;
	}
	case SYS_UI_SET_VOLUME:
	{
		ui_info->volume_info = ui_context.sensity.volume_info;
		break;
	}
	case SYS_UI_SET_STATUS_VERIFY:
	{
	  ui_info->verify_status_info = ui_context.verify_status;
	  break;
	}
	default:
		break;
	}
}

sys_input_manager_state_t sys_process_input(sys_process_running_state_t state)
{
	switch(state)
	{
	case SYS_PROCESS_RUN_MEASURE:
	{
		return SYS_INPUT_STATE_SENSOR_DETECT;
	}
	case SYS_PROCESS_RUN_MEASURING:
	{
		return SYS_INPUT_STATE_SENSOR;
	}
	case SYS_PROCESS_RUN_VERIFY_RFID:
	{
		return SYS_INPUT_STATE_RFID;
	}
	case SYS_PROCESS_RUN_SET_NEW_RFID:
	{
	  return SYS_INPUT_STATE_RFID;
	}
	default:
		return SYS_INPUT_STATE_BTN;
	}
}


/* Private definitions ----------------------------------------------- */

/* ----------------- VERIFY ----------------- */
static void handle_enter_password(void)
{
	//Get the number from the pressed button
	uint8_t num = sys_input_get_btn_pressed();

	//Check if the pressed button is a valid digit
	if((num >= 0) && (num < 10)) 
	{
		uint32_t pass = 0;

		//Append the new digit to the existing password buffer
		pass = ui_context.password_buff*10 + ((uint32_t) num);

		//Only accept if the result is within 8 digits
		if(pass <= 99999999)
		{
			ui_context.password_buff = pass;
		}
	}
}
static void handle_delete_password(void)
{
	ui_context.password_buff /= 10;
}

static void handle_reset_password(void)
{
	ui_context.password_buff = 0;
}

static void handle_check_password(void)
{
	//Compare entered password with the correct password
	if(ui_context.password_buff == s_input_valid_password)
	{
		//Password is correct
		sys_ui_display_action_done();
		//Switch state to main menu
		s_curent_running_state = SYS_PROCESS_RUN_MENU_MAIN;
		ui_context.menu = &menu_main;

		ui_context.password_buff = 0; //Reset pass
	}
	else
	{
		//Password is incorrect → reset input
		handle_reset_password();
	}
}

static void handle_verify_ok(void)
{
	ui_context.menu = &menu_main;
	handle_reset_point();
	sys_ui_display_action_done();
}
/* ----------------- MAIN MENU ----------------- */


/* ----------------- MENU HISTORY ----------------- */

static void handle_delete_data(void)
{
	sys_data_delete_patient_data();
	sys_ui_display_action_done();
}

/* ----------------- MENU HISTORY LIST ----------------- */

/* ----------------- MENU SETTING ----------------- */
static void handle_save_new_setting(void)
{
	//Get new setting
	common_cfg_t new;
	new.screen_contrast = ui_context.sensity.contrast_info;
	new.buzzer_volume = ui_context.sensity.volume_info;
	new.verify_status = ui_context.verify_status;
	new.password = s_input_valid_password;
	memcpy(new.uid, s_input_valid_rfid, SYS_INPUT_RFID_CODE_LENGHT);
	//Save new setting
	bsp_buzzer_set_volume(&buzzer_1, new.buzzer_volume);
	sys_data_save_new_setting(new);
}

/* ----------------- SETTING TIME ----------------- */
void handle_set_time_strart(void)
{
	//Get current time
	ui_context.time = bsp_rtc_get(&rtc1);
	handle_reset_point();
}

static void handle_format_time(common_timeline_t *time)
{
	//Validate year (range: 2000–2099)
  time->year = (time->year < 2000)? 2099 : (time->year > 2099)? 2000 : time->year;
  //Validate month (range: 1–12)
	time->month = (time->month < 1)? 1 : (time->month > 12)? 12 : time->month;

  uint8_t max_date = 0;
  //Find max date
  uint32_t n = time->year;
  //Case 1: Leap year, fed has 29 days
  if (((n % 400 == 0) || ((n % 4 == 0) && (n % 100 != 0))) && (time->month == 2))
  {
     max_date = 29;
  }
	//Case 2: If not leap year
  else
  {
    switch(time->month)
    {
    case 2:
    {
      max_date = 28;
      break;
    }
    case 4:
    case 6:
    case 9:
    case 11:
    {
      max_date = 30;
      break;
    }
    default:
    {
      max_date = 31;
      break;
    }
    }
  }

  //Adjust date
  time->date = (time->date <= 0)? max_date : (time->date > max_date)? 1 : time->date;
  //Adjust day
  time->day = (time->day < SUNDAY)? SATURDAY : (time->day > SATURDAY)? SUNDAY : time->day;
  //Adjust hour
  time->hour = (time->hour < 0)? 23 : (time->hour > 23)? 0 : time->hour;
  //Adjust minute
  time->minute = (time->minute < 0)? 59 : (time->minute > 59)? 0 : time->minute;
  //Adjust second
  time->second = (time->second < 0)? 59 : (time->second > 59)? 0 : time->second;
}

void handle_set_time_inc(void)
{
	//Increase based on the selected field in the UI context
	switch(ui_context.pointer.select)
	{
	//Date
	case 0:
	{
	  ui_context.time.date++;
		break;
	}
	//Month
	case 1:
	{
	  ui_context.time.month++;
		break;
	}
	//Year
	case 2:
	{
	  ui_context.time.year++;
		break;
	}
	//Day
	case 3:
	{
	  ui_context.time.day++;
		break;
	}
	//Hour
	case 4:
	{
	  ui_context.time.hour++;
		break;
	}
	//Minute
	case 5:
	{
	  ui_context.time.minute++;
		break;
	}
	//Second
	case 6:
	{
	  ui_context.time.second++;
		break;
	}
	}
	//Format time after increment to keep values in valid ranges
	handle_format_time(&ui_context.time);
}

void handle_set_time_dec(void)
{
  switch(ui_context.pointer.select)
  {
  //Date
  case 0:
  {
    ui_context.time.date--;
    break;
  }
  //Month
  case 1:
  {
    ui_context.time.month--;
    break;
  }
  //Year
  case 2:
  {
    ui_context.time.year--;
    break;
  }
  //Day
  case 3:
  {
    ui_context.time.day--;
    break;
  }
  //Hour
  case 4:
  {
    ui_context.time.hour--;
    break;
  }
  //Minute
  case 5:
  {
    ui_context.time.minute--;
    break;
  }
  //Second
  case 6:
  {
    ui_context.time.second--;
    break;
  }
  }
	//Format time after increment to keep values in valid ranges
  handle_format_time(&ui_context.time);
}

static void handle_set_time_enter_num(void)
{
	//Get number from pressed button
  uint8_t num = sys_input_get_btn_pressed();
	//Check valid input range (0–9)
  if((num >= 0) && (num < 10))
  {
    switch(ui_context.pointer.select)
    {
    //Date(1 - 31)
    case 0:
    {
      uint32_t buff = (ui_context.time.date * 10) + num;
      ui_context.time.date = (buff > 31)? num : buff;
      break;
    }
    //Month(1 - 12)
    case 1:
    {
      uint32_t buff = (ui_context.time.month * 10) + num;
      ui_context.time.month = (buff > 12)? num : buff;
      break;
    }
    //Year (2000–2099 → keep only last 2 digits editable)
    case 2:
    {
      uint32_t buff_year = ui_context.time.year % 100;
      uint32_t buff = (buff_year * 10) + num;
      buff_year = (buff > 99)? num : buff;
      ui_context.time.year = ((ui_context.time.year / 100)*100) + buff_year;
      break;
    }
    //Day of week (not editable by number input)
    case 3:
    {
      break;
    }
    //Hour(0 - 23)
    case 4:
    {
      uint32_t buff = (ui_context.time.hour * 10) + num;
      ui_context.time.hour = (buff > 23)? num : buff;
      break;
    }
    //Minute(0 - 59)
    case 5:
    {
      uint32_t buff = (ui_context.time.minute * 10) + num;
      ui_context.time.minute = (buff > 59)? num : buff;
      break;
    }
    //Second(0 - 59)
    case 6:
    {
      uint32_t buff = (ui_context.time.second * 10) + num;
      ui_context.time.second = (buff > 59)? num : buff;
      break;
    }
    }
  }
	//Format time after increment to keep values in valid ranges
  handle_format_time(&ui_context.time);
}

static void handle_set_time_save_ok(void)
{
	handle_reset_point();
	//configure new time
	rtc1.time = ui_context.time;
	bsp_rtc_set(&rtc1);
	sys_ui_display_action_done();
}
/* ----------------- SETTING CONTRAST ----------------- */
static void handle_set_contrast_inc(void)
{
	ui_context.sensity.contrast_info = (ui_context.sensity.contrast_info >= 255)? 0 : ui_context.sensity.contrast_info + 1;
}
static void handle_set_contrast_dec(void)
{
	ui_context.sensity.contrast_info = (ui_context.sensity.contrast_info <= 0)? 255 : ui_context.sensity.contrast_info - 1;
}

static void handle_set_contrast_numbers(void)
{
	//Get number from pressed button
	uint8_t num = sys_input_get_btn_pressed();
	//Append digit to the current contrast value
	uint16_t buff = (uint16_t)(ui_context.sensity.contrast_info * 10) + num;
	//Validate range (0–255), reset if out of bounds
	ui_context.sensity.contrast_info = (buff > 255)? num : buff;
}
/* ----------------- SETTING VOLUME ----------------- */
static void handle_set_volume_inc(void)
{
	ui_context.sensity.volume_info = (ui_context.sensity.volume_info >= 255)? 0 : ui_context.sensity.volume_info + 1;
}
static void handle_set_volume_dec(void)
{
	ui_context.sensity.volume_info = (ui_context.sensity.volume_info <= 0)? 255 : ui_context.sensity.volume_info - 1;
}

static void handle_set_volume_numbers(void)
{
	//Get number from pressed button
	uint8_t num = sys_input_get_btn_pressed();
	//Append digit to the current volume value
	uint16_t buff = (uint16_t)(ui_context.sensity.volume_info * 10) + num;
	//Validate range (0–100), reset if out of bounds
	ui_context.sensity.volume_info = (buff > 100)? num : buff;
}
/* ----------------- SETTING VERIFY------------- */
static void handle_change_status_verify(void)
{
  ui_context.verify_status = (ui_context.verify_status)? 0 : 1;
}
/* ----------------- SETTING RFID------------- */
static void handle_set_up_read_new_rfid(void)
{
  sys_input_change_input_rfid_state(SYS_INPUT_READ_RFID);
}

static void handle_set_default_read_rfid(void)
{
  sys_input_change_input_rfid_state(SYS_INPUT_CHECK_RFID);
}

static void handle_save_new_rfid_code(void)
{
  sys_input_get_new_rfid_code(s_input_valid_rfid); // Set new rfid code
  handle_save_new_setting(); // Save new rfid code
  sys_input_change_input_rfid_state(SYS_INPUT_CHECK_RFID); // Change state after set
}

/* ----------------- SETTING PASSWORD------------- */
static void handle_save_new_password(void)
{
  s_input_valid_password = ui_context.password_buff; // Save new password
  handle_save_new_setting();
  ui_context.password_buff = 0; // Delete buff
  sys_ui_display_action_done();// Announce save done
  sys_time_delay(200);
}
/* ----------------- MEASURE ----------------- */

/* ----------------- MEASURING ----------------- */
static void handle_measuring_sensor_data(void)
{
	ui_context.current_record = sys_input_get_current_data();
	bsp_buzzer_one_beep(&buzzer_1, buzzer_1.volume); //One beep to announce

	if((ui_context.current_record.hr <= 40) ||
	   (ui_context.current_record.spo2 <=80))
	{
	  bsp_buzzer_four_beep(&buzzer_1, buzzer_1.volume);
	}
}

/* ----------------- MEASURE RESULT ----------------- */

static void handle_save_data(void)
{
	//Get new record
	common_patient_data_t buffer = ui_context.current_record;
	//Check enough space?
	sys_data_mem_status_t status = sys_data_check_valid_patient_data_space();
	// Case 1: Enough space -> save the record
	if(status == SYS_DATA_ENOUGH_SPACE)
	{
		sys_data_save_new_patient_data(buffer);
	}
	// Case 2: Not enough space -> notify user via screen
	else
	{
	  sys_ui_display_action_fail();
	}
}

/* ----------------- GRAPH SPO2 ----------------- */
static void handle_graph(void)
{
	//Reser pointer
	handle_reset_point();
	//Count how many valid patient records are available
	uint32_t check_data_valid = sys_data_count_patient_data();
	//Calculate graph length based on selected scope/scale
	ui_context.graph_info.lenght = (SYS_DATA_MAX_POINT_ON_GRAPH / s_process_ox_scope[ui_context.pointer.scroll]);

	//Limit graph length to the number of valid records
	if(ui_context.graph_info.lenght > check_data_valid)
	{
		ui_context.graph_info.lenght = check_data_valid;
	}
}
static void handle_shift_right_graph(void)
{
	//Count how many valid patient records are available
	uint32_t max = sys_data_count_patient_data();
	//Calculate graph length based on selected scope/scale
	ui_context.graph_info.lenght = (SYS_DATA_MAX_POINT_ON_GRAPH / s_process_ox_scope[ui_context.pointer.scroll]);

	//If no records exist, do nothing
	if(max == 0)
	{
		return;
	}
	//Increase start index safely (cannot go beyond max - 1)
	ui_context.pointer.select = (ui_context.pointer.select >= (max - 1))? ui_context.pointer.select : ui_context.pointer.select + 1;
	// Recalculate graph length so it does not exceed remaining records
	if(ui_context.graph_info.lenght > max)
	{
		ui_context.graph_info.lenght = max - ui_context.pointer.select;
	}
}
static void handle_shift_left_graph(void)
{
	//Count how many valid patient records are available
	uint32_t check_data_valid = sys_data_count_patient_data();
	//Calculate graph length based on selected scope/scale
	ui_context.graph_info.lenght = (SYS_DATA_MAX_POINT_ON_GRAPH / s_process_ox_scope[ui_context.pointer.scroll]);

	//If no records exist, do nothing
	if(check_data_valid == 0)
	{
		return;
	}
	// Recalculate graph length so it does not exceed remaining records
	if(ui_context.graph_info.lenght > check_data_valid)
	{
		ui_context.graph_info.lenght = check_data_valid - ui_context.pointer.select;
	}
	//Decrease start index safely
	ui_context.pointer.select = (ui_context.pointer.select <= 0)? ui_context.pointer.select : ui_context.pointer.select - 1;
}
static void handle_zoom_out_graph(void)
{
	//Increase scroll index until the maximum scope is reached
	ui_context.pointer.scroll = (ui_context.pointer.scroll >= (SYS_PROCESS_NUM_SCOPES - 1))? ui_context.pointer.scroll : ui_context.pointer.scroll + 1;
	//Recalculate graph length based on updated scope
	ui_context.graph_info.lenght = (SYS_DATA_MAX_POINT_ON_GRAPH / s_process_ox_scope[ui_context.pointer.scroll]);
}
static void handle_zoom_in_graph(void)
{
	// Decrease scroll index until the minimum scope is reached
	ui_context.pointer.scroll = (ui_context.pointer.scroll == 0)? ui_context.pointer.scroll : ui_context.pointer.scroll - 1;
	// Recalculate graph length based on updated scope
	ui_context.graph_info.lenght = (SYS_DATA_MAX_POINT_ON_GRAPH / s_process_ox_scope[ui_context.pointer.scroll]);
}
/* ----------------- GRAPH HEART RATE ----------------- */

/* ----------------- HISTORY LIST ----------------- */
static void handle_plot_history_list(void)
{
	//Reset pointer
	handle_reset_point();
	//Caculate start index
	uint32_t start_index = ui_context.pointer.select - ui_context.pointer.scroll;
	//Get data from memory starting from this index
	ui_context.past_records = sys_data_get_history_list(start_index);
}
static void handle_inc_history_list(void)
{
	//Count how many valid patient records are available
	uint32_t max = sys_data_count_patient_data();
	//If there are valid records
	if(max != 0)
	{
		// Case 1:Already at the last record → reset pointer
	  if(ui_context.pointer.select >= (max - 1))
	  {
	    handle_reset_point();
	  }
		//Case 2: Not yet at the last record → move selection forward
	  else
	  {
	    ui_context.pointer.select++;

	    max = max_scroll[s_curent_running_state];
	    ui_context.pointer.scroll = (ui_context.pointer.scroll >= max - 1)? ui_context.pointer.scroll :
	                                                                        ui_context.pointer.scroll + 1;

	  }
	}
	//If no records are available, reset pointer
	else
	{
	  handle_reset_point();
	}
	//Update the history list starting index after increment
	uint32_t start_index = ui_context.pointer.select - ui_context.pointer.scroll;
	ui_context.past_records = sys_data_get_history_list(start_index);
}

static void handle_dec_history_list(void)
{
	//Count how many valid patient records are available
  uint32_t max = sys_data_count_patient_data();
	//If there are valid records
  if(max != 0)
  {
		//Case 1: Already at the first record → wrap around to the last
    if(ui_context.pointer.select <= 0)
    {
      ui_context.pointer.select = max - 1;
      ui_context.pointer.scroll = max_scroll[s_curent_running_state] - 1;
    }
		//Case 2: Not at the first record → move selection backward
    else
    {
      ui_context.pointer.select--;

      ui_context.pointer.scroll = (ui_context.pointer.scroll <= 0)? ui_context.pointer.scroll :
                                                                    ui_context.pointer.scroll - 1;
    }
  }
	//If no records exist, reset pointer
  else
  {
    handle_reset_point();
  }
	//Update the history list starting index after decrement
	uint32_t start_index = ui_context.pointer.select - ui_context.pointer.scroll;
	ui_context.past_records = sys_data_get_history_list(start_index);
}
/* ----------------- TURN OFF ----------------- */
static void handle_turn_off_ok(void)
{
	//Reset to default menu
  if(ui_context.verify_status)
  {
    ui_context.menu = &menu_verify;
  }
  else
  {
    ui_context.menu = &menu_main;
  }
	//Reset pointer (selection and scroll)
	handle_reset_point();
	//Turn off the screen
	bsp_screen_turn_off(&screen_1);
	// Enter low-power sleep mode
	bsp_power_sleep_mode();
}

/* ----------------- COMMMON FUNCTION ----------------- */
static void handle_reset_point(void)
{
	ui_context.pointer.select = 0;
	ui_context.pointer.scroll = 0;
}

static void handle_next_menu(void)
{
	//Check if the selected submenu exists
	if(ui_context.menu->next[ui_context.pointer.select] == NULL)
	{
		return; //No submenu → do nothing
	}
	//Move to the selected submenu
	ui_context.menu = ui_context.menu->next[ui_context.pointer.select];
	//Reset pointer (selection and scroll)
	handle_reset_point();
}

static void handle_prev_menu(void)
{
	//Check if a previous menu exists
	if(ui_context.menu->prev == NULL)
	{
		return; //No parent menu → do nothing
	}
	//Move back to the previous menu
	ui_context.menu = ui_context.menu->prev;
	//Reset pointer (selection and scroll)
	handle_reset_point();
}

static void handle_inc_point(void)
{
	int max = max_select[s_curent_running_state];
	//If selection is at the last item → wrap back to the first
	if(ui_context.pointer.select >= (max - 1))
	{
	  handle_reset_point();
	}
	else
	{
		//Move to the next item
	  ui_context.pointer.select++;
		//Update scroll to follow selection, but limit by max_scroll
	  max = max_scroll[s_curent_running_state];
	  ui_context.pointer.scroll = (ui_context.pointer.scroll >= (max - 1))? ui_context.pointer.scroll :
	      																																	ui_context.pointer.scroll + 1;
	}
}
static void handle_dec_point(void)
{
	//If selection is at the first item → wrap to the last
  if(ui_context.pointer.select <= 0)
  {
    ui_context.pointer.select = max_select[s_curent_running_state] - 1;
    ui_context.pointer.scroll = max_scroll[s_curent_running_state] - 1;
  }
  else
  {
		//Move to the previous item
    ui_context.pointer.select--;
		//Update scroll to follow selection, but prevent negative values
    ui_context.pointer.scroll = (ui_context.pointer.scroll <= 0)? ui_context.pointer.scroll :
            																											ui_context.pointer.scroll - 1;
  }
}

/* End of file -------------------------------------------------------- */
