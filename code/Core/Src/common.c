/**
 * @file       common.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-25
 * @author     Hai Tran
 *
 * @brief      This file defines common types used across the project.
 *
 */

/* Includes ----------------------------------------------------------- */
#include "common.h"

/* Private defines ---------------------------------------------------- */


/* Private enumerate/structure ---------------------------------------- */


/* Private macros ----------------------------------------------------- */


/* Public variables --------------------------------------------------- */
common_menu_type_t menu_main =
{
		.prev = NULL,
		.next = {
					NULL,
					&menu_history,
					&menu_setting,
					NULL,
				},
		.opt = {
					"__Measure__",
					"__History__",
					"__Setting__",
					"__TurnOff__"
				},

};
common_menu_type_t menu_setting =
{
		.prev = &menu_main,
		.opt =
		{
				"__TIME_SET_",
				"__CONTRAST_",
				"__VOLUME___",
				"__VERIFY___",
		},
		.next = { NULL, NULL, NULL, &menu_setting_verify, },

};

common_menu_type_t menu_setting_verify =
{
    .prev = &menu_setting,
    .opt =
    {
        "__STATUS___",
        "__PASSWORD_",
        "__RFID_CARD",
        NULL,
    },
    .next = { NULL, NULL, NULL, NULL, },

};

common_menu_type_t menu_history_graph = {
		.prev = &menu_history,
		.opt = {
					"_GRAPH_SPO2",
					"_GRAPH_HR__",
					NULL,
					NULL,
				},
		.next = { NULL, NULL, NULL, NULL, },

};

common_menu_type_t menu_history =
{
		.prev = &menu_main,
		.opt =
		{
				"__LIST_____",
				"__GRAPH____",
				"__DELETE___",
				NULL,
		},
		.next =
		{
				NULL,
				&menu_history_graph,
				NULL,
				NULL,
		},

};

common_menu_type_t menu_verify =
{
	.prev = NULL,
	 .opt =
		{
			"__PASSWORD_",
			"__RFID_CARD",
			NULL,
			NULL,
		},
		.next = { NULL, NULL, NULL, NULL, },
};

/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */
/* Private definitions ----------------------------------------------- */
/* End of file -------------------------------------------------------- */
