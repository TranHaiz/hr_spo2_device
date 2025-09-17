/**
 * @file       system_display.c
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

/* Includes ----------------------------------------------------------- */
#include <system_ui.h>

/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */

/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */

/* Function definitions ----------------------------------------------- */
void sys_ui_init(void)
{
	// Get the latest configuration from storage
	common_cfg_t cfg = sys_data_get_lastest_setting();

	// Init screen with lastest config contrast
	bsp_screen_init(&screen_1, cfg.screen_contrast);

	// Display my idol
	bsp_screen_draw_img(&screen_1, icon_ute);
}

void sys_ui_display_action_done(void)
{
	bsp_screen_draw_img(&screen_1, icon_action_done);
	//HAL_Delay(500);
	bsp_timer_delay(500);
}

void sys_ui_display_action_fail(void)
{
  bsp_screen_draw_img(&screen_1, icon_action_fail);
  //HAL_Delay(500);
  bsp_timer_delay(500);
}

void sys_ui_display_control(sys_ui_type_t ui_screen, sys_ui_info_t info)
{
	switch (ui_screen)
	{
	case SYS_UI_MENU:
	{
		// Display menu with selection highlight
		bsp_screen_menu_display(&screen_1, info.menu_info.menu, 
														info.menu_info.pointer.select,
														info.menu_info.pointer.scroll);

		break;
	}
	case SYS_UI_HISTORY_LIST:
	{
		bsp_screen_history_list(&screen_1, info.list_info.records, info.list_info.select);

		break;
	}
	case SYS_UI_GRAPH_SPO2:
	case SYS_UI_GRAPH_HEART_RATE:
	{
		bsp_screen_history_graph(	&screen_1, info.graph_info.graph_data, 
															info.graph_info.lenght,
								 							info.graph_info.scope);

		break;
	}
	case SYS_UI_MEASURE_ANNOUNCE:
	{
		bsp_screen_announce_measure(&screen_1);
		break;
	}
	case SYS_UI_MEASURE_WAIT:
	{
		bsp_screen_measuring_display(&screen_1);
		break;
	}
	case SYS_UI_MEASURE_RESULT:
	{
		bsp_screen_result_display(&screen_1, 
															&info.msr_result_info.data,
								  						info.msr_result_info.select);

		break;
	}
	case SYS_UI_VERIFY_PASSWORD:
	{
		bsp_screen_enter_password_display(&screen_1, info.password_info);
		break;
	}
	case SYS_UI_VERIFY_RFID:
	{
		bsp_screen_enter_rfid_display(&screen_1);
		break;
	}
	case SYS_UI_SET_TIME:
	{
		bsp_screen_setting_time(&screen_1, 
														&info.time_setting_info.time, 
														info.time_setting_info.select);

		break;
	}
	case SYS_UI_SET_CONTRAST:
	{
		bsp_screen_set_contrast(&screen_1, info.contrast_info);
		break;
	}
	case SYS_UI_SET_VOLUME:
	{
		bsp_screen_set_volume(&screen_1, info.volume_info);
		break;
	}
	case SYS_UI_SET_STATUS_VERIFY:
	{
	  bsp_screen_display_status(&screen_1, info.verify_status_info);
	  break;
	}
	default:
		break;
	}
}
/* Private definitions ----------------------------------------------- */

/* End of file -------------------------------------------------------- */
