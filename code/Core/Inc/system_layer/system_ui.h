/**
 * @file       system_display.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-15
 * @author     Hai Tran
 *
 * @brief      System display module.
 *             It handles the user interface based on requests and
 *             data packets received from the process control module.
 */


/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYSTEM_DISPLAY_H
#define __SYSTEM_DISPLAY_H

/* Includes ----------------------------------------------------------- */
#include "system_data_manager.h"
#include "bsp_screen.h"

/* Public defines ----------------------------------------------------- */


/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief  Supported UI screen types
 */
typedef enum
{
	SYS_UI_NONE,
	SYS_UI_MENU,
	SYS_UI_GRAPH_SPO2,
	SYS_UI_GRAPH_HEART_RATE,
	SYS_UI_HISTORY_LIST,
	SYS_UI_SET_TIME,
	SYS_UI_SET_CONTRAST,
	SYS_UI_SET_VOLUME,
	SYS_UI_SET_STATUS_VERIFY,
	SYS_UI_MEASURE_ANNOUNCE,
	SYS_UI_MEASURE_WAIT,
	SYS_UI_MEASURE_RESULT,
	SYS_UI_VERIFY,
	SYS_UI_VERIFY_PASSWORD,
	SYS_UI_VERIFY_RFID
}
sys_ui_type_t;

/**
 * @brief  UI pointer structure (selection and scroll position)
 */
typedef struct
{
	int select;
	int	scroll;
}
sys_ui_pointer_t;

/**
 * @brief  UI graph information
 */
typedef struct
{
	uint32_t *graph_data;
	uint32_t lenght;
	bsp_screen_scope_t scope;
}
sys_ui_graph_infor_t;

/**
 * @brief  UI menu information
 */
typedef struct
{
	common_menu_type_t *menu;
	sys_ui_pointer_t pointer;
}
sys_ui_menu_info_t;

/**
 * @brief  UI history list information
 */
typedef struct
{
	common_patient_record_t *records;
	uint8_t select;
}
sys_ui_his_list_info_t;

/**
 * @brief  UI measurement result information
 */
typedef struct
{
	common_patient_data_t data;
	uint8_t select;
}
sys_ui_msr_result_info_t;

/* Typedefs for specific UI elements */
typedef uint32_t sys_ui_password_t; /*UI password information*/
typedef uint8_t sys_ui_contrast_setting_t; /*UI set contrast information*/
typedef uint8_t sys_ui_volume_setting_t; /*UI set volume information*/

/**
 * @brief  UI time setting information
 */
typedef struct
{
	common_timeline_t time;
	uint8_t select;
}
sys_ui_time_setting_t;

/**
 * @brief  UI display status verify information
 */
typedef bool sys_ui_display_status_t;

/**
 * @brief  UI information union for multiple screen types
 *
 * @note   Some UI screens (e.g., SYS_UI_NONE, SYS_UI_MEASURE_ANNOUNCE,
 *         SYS_UI_MEASURE_WAIT, SYS_UI_VERIFY) do not require additional
 *         information, therefore they are not included here.
 */
typedef union
{
	sys_ui_menu_info_t menu_info;	//UI_MENU
	sys_ui_his_list_info_t list_info; //UI_HISTORY_LIST
	sys_ui_graph_infor_t graph_info; //SYS_UI_GRAPH_SPO2, SYS_UI_GRAPH_HEART_RATE
	sys_ui_msr_result_info_t msr_result_info; //SYS_UI_MEASURE_RESULT
	sys_ui_password_t password_info; //SYS_UI_VERIFY_PASSWORD
	sys_ui_time_setting_t time_setting_info; //SYS_UI_SET_TIME
	sys_ui_contrast_setting_t contrast_info; //SYS_UI_SET_CONTRAST
	sys_ui_volume_setting_t volume_info; //SYS_UI_SET_VOLUME
	sys_ui_display_status_t verify_status_info;// SYS_UI_SET_STATUS_VERIFY
}
sys_ui_info_t;
/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize UI display module
 */
void sys_ui_init(void);

/**
 * @brief  Notify that UI display action is completed
 */
void sys_ui_display_action_done(void);

/**
 * @brief  Notify that UI display action is not completed
 */
void sys_ui_display_action_fail(void);

/**
 * @brief  Control the UI display for a given screen
 *
 * @param[in]  ui_screen  UI screen type
 * @param[in]  info       Associated UI information
 */
void sys_ui_display_control(sys_ui_type_t ui_screen, sys_ui_info_t info);
#endif // __SYSTEM_DISPLAY_H
/* End of file -------------------------------------------------------- */
