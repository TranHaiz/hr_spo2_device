/**
 * @file       common.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-25
 * @author     Hai Tran
 *
 * @brief      This file defines common types and variables used
 * 			   across the project.
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __COMMON_H
#define __COMMON_H
/* Includes ----------------------------------------------------------- */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "bsp_rfid.h"
/* Public defines ----------------------------------------------------- */
#define COMMON_MAX_OPT_MENU 	(4)


/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Enumeration for days in week (Monday->Sunday)
 */
typedef enum
{
  SUNDAY = 1,
  MONDAY,
  TUESDAY,
  WEDNESDAY,
  THURSDAY,
  FRIDAY,
  SATURDAY
}
common_day_in_week_t;

/**
 * @brief Driver-level time structure for DS1307
 *
 * This structure stores decoded time/date information
 * read from or written to the DS1307 RTC module.
 */
typedef struct
{
  uint8_t       		second;   /*!< Seconds [0-59] */
  uint8_t       		minute;   /*!< Minutes [0-59] */
  uint8_t       		hour;     /*!< Hours [0-23] */
  common_day_in_week_t 	day;      /*!< Day of week [1-7] */
  uint8_t       		date;     /*!< Day of month [1-31] */
  uint8_t       		month;    /*!< Month [1-12] */
  uint32_t      		year;     /*!< Full year (e.g. 2025) */
}
common_timeline_t;

typedef struct
{
	float spo2;
	float hr;
}
common_patient_data_t;

typedef struct
{
	common_timeline_t time;
	common_patient_data_t data;
}
common_patient_record_t;

typedef struct
{
	uint8_t screen_contrast;
	uint8_t buzzer_volume;
	bool verify_status;
	uint32_t password;
	uint8_t uid[BSP_RFID_UID_LENGTH];
}
common_cfg_t;

typedef struct menu
{
	struct menu *prev; // POINTER TO PREVIOUS

	char opt[COMMON_MAX_OPT_MENU][11]; // MENU	OPTION

	struct menu *next[COMMON_MAX_OPT_MENU]; // POINTER TO NEXT, ENTER TO OPTION
}
common_menu_type_t;
/* Public macros ------------------------------------------------------ */


/* Public variables --------------------------------------------------- */
extern common_menu_type_t menu_main;
extern common_menu_type_t menu_setting;
extern common_menu_type_t menu_setting_verify;
extern common_menu_type_t menu_history;
extern common_menu_type_t menu_verify;
extern common_menu_type_t menu_history_graph;

/* Public function prototypes ----------------------------------------- */

#endif // __COMMON_H

/* End of file -------------------------------------------------------- */
