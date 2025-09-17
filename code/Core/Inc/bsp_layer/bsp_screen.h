/**
 * @file       ssd1306_app.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-01
 * @author     Hai Tran
 *
 * @brief      This is ssd1306 application layer support draw graph,..
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_SCREEN_H
#define __BSP_SCREEN_H

/* Includes ----------------------------------------------------------- */
#include "bsp_storage.h"
#include "font.h"
#include "common.h"
#include "drv_ssd1306.h"
#include <stdbool.h>

/* Public defines ----------------------------------------------------- */
#define BSP_SCREEN_GENERAL_FONT (font11x18) // Default font
#define BSP_SCREEN_HISTORY_LIST_FONT (font7x10)
#define BSP_SCREEN_OY_SCOPE (5)							// Spacing between 2 points on Oy
#define BSP_SCREEN_GRAPH_MARGIN_LEFT (30)		// Left margin of graph area
#define BSP_SCREEN_GRAPH_MARGIN_BOTTOM (14) // Bottom margin of graph area
#define BSP_SCREEN_WIDTH (130)
#define BSP_SCREEN_HEIGHT (64)
#define BSP_SCREEN_GRAPH_WIDTH (BSP_SCREEN_WIDTH - BSP_SCREEN_GRAPH_MARGIN_LEFT)

#define BSP_VERSION_2
/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief   Defines horizontal scope options for the Ox axis.
 *
 * @details Each value represents the number of pixels between two points.
 *          For example, SCOPEx30 means the distance between two points is 30 pixels.
 */
typedef enum
{
	BSP_SCREEN_SCOPE_x30 = 30, // 120 / 30 = 4 point
	BSP_SCREEN_SCOPE_x20 = 20, // 120 / 30 = 6 point
	BSP_SCREEN_SCOPE_x15 = 15, // 120 / 30 = 8 point
	BSP_SCREEN_SCOPE_x10 = 10, // 120 / 30 = 12 point
	BSP_SCREEN_SCOPE_x5 = 5,	 // 120 / 30 = 24 point
	BSP_SCREEN_SCOPE_x2 = 2		 // 120 / 30 = 120 point
} bsp_screen_scope_t;


#ifdef BSP_VERSION_1
typedef struct
{
	ssd1306_type_t oled;
	uint32_t select;
	uint32_t scroll;
	scope_type_t scope;
	common_menu_type_t *menu;
} screen_type_t;
#endif

#ifdef BSP_VERSION_2
/**
 * @brief   This typedef abstracts the SSD1306 driver type
 *          for use as the BSP screen object.
 */
typedef drv_ssd1306_type_t bsp_screen_type_t;
#endif

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
/**
 * @brief   Screen object accessible to higher layers
 *
 * @details This external variable represents the main screen
 *          instance and can be used by upper-level modules
 *          for display operations.
 */
extern bsp_screen_type_t screen_1;

/* Public function prototypes ----------------------------------------- */
#ifdef BSP_VERSION_1
void bsp_screen_init(screen_type_t *screen);

void bsp_screen_menu_display(screen_type_t *screen);

void bsp_screen_history_graph(screen_type_t *screen, uint32_t *data, uint32_t start_index, uint32_t size);

void bsp_screen_plot_graph_v2(screen_type_t *screen, uint32_t *data, uint32_t size);

void bsp_screen_draw_img(screen_type_t *screen, uint8_t *img);

void bsp_screen_result_display(screen_type_t *screen, data_patient *data);

void bsp_screen_setting_time(screen_type_t *screen, common_timeline_t *current_time);

void bsp_screen_history_list(screen_type_t *screen, patient_data_history *obj);

void bsp_screen_announce_measure(screen_type_t *screen);

void bsp_screen_measuring_display(screen_type_t *screen);

void bsp_screen_measure(screen_type_t *screen);
#endif

#ifdef BSP_VERSION_2
/**
 * @brief  Initialize the screen with specified contrast.
 *
 * @param[in]  screen    Pointer to screen instance.
 * @param[in]  contrast  Contrast value to set.
 *
 * @return None
 */
void bsp_screen_init(bsp_screen_type_t *screen, uint8_t contrast);

/**
 * @brief  Display a menu on the screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  menu    Pointer to menu structure to display.
 * @param[in]  select  Current selected item index.
 * @param[in]  scroll  Scroll offset for menu view.
 *
 * @note	Because the screen can only display 3 items while the menu type
 * 				may contain 4 options.
 * 				Example: When select = 3 and scroll = 2, the screen will display
 * 				options 2, 3 and 4.
 *
 * @return None
 */
void bsp_screen_menu_display(bsp_screen_type_t *screen,
														 common_menu_type_t *menu,
														 uint32_t select,
														 uint32_t scroll);

/**
 * @brief  Display a history graph on the screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  data    Pointer to array of data points.
 * @param[in]  size    Number of data points.
 * @param[in]  scope   Graph scope resolution.
 *
 * @return None
 */
void bsp_screen_history_graph(bsp_screen_type_t *screen,
															uint32_t *data,
															uint32_t size,
															bsp_screen_scope_t scope);

/**
 * @brief  Draw an image on the screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  img     Pointer to image data buffer.
 *
 * @return None
 */
void bsp_screen_draw_img(bsp_screen_type_t *screen, uint8_t *img);

/**
 * @brief  Display measurement results.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  data    Pointer to patient data structure.
 * @param[in]  select  Index of the selected option.
 *
 * @note	3 selected option include:
 * 					- save and quit
 * 					- don't save, try again
 * 					- save and try again
 *
 * @return None
 */
void bsp_screen_result_display(bsp_screen_type_t *screen, common_patient_data_t *data, uint32_t select);

/**
 * @brief  Display time setting interface.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  time    Pointer to time structure.
 * @param[in]  select  Index of the selected field.
 *
 * @return None
 */
void bsp_screen_setting_time(bsp_screen_type_t *screen, common_timeline_t *time, uint32_t select);

/**
 * @brief  Display a list of patient history records.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  obj     Pointer to patient record object.
 * @param[in]  select  Index of the screen view.
 *
 * @return None
 */
void bsp_screen_history_list(bsp_screen_type_t *screen, common_patient_record_t *obj, uint32_t select);

/**
 * @brief  Display measurement announcement screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 *
 * @return None
 */
void bsp_screen_announce_measure(bsp_screen_type_t *screen);

/**
 * @brief  Display measuring screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 *
 * @return None
 */
void bsp_screen_measuring_display(bsp_screen_type_t *screen);

/**
 * @brief  Display measurement process screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 *
 * @return None
 */
void bsp_screen_measure(bsp_screen_type_t *screen);

/**
 * @brief  Display enter password screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  value   Current password value entered.
 *
 * @return None
 */
void bsp_screen_enter_password_display(bsp_screen_type_t *screen, uint32_t value);

/**
 * @brief  Display enter RFID screen.
 *
 * @param[in]  screen  Pointer to screen instance.
 *
 * @return None
 */
void bsp_screen_enter_rfid_display(bsp_screen_type_t *screen);

/**
 * @brief  Set screen contrast.
 *
 * @param[in]  screen    Pointer to screen instance.
 * @param[in]  contrast  Contrast value to set.
 *
 * @return None
 */
void bsp_screen_set_contrast(bsp_screen_type_t *screen, uint8_t contrast);

/**
 * @brief  Set screen volume.
 *
 * @param[in]  screen  Pointer to screen instance.
 * @param[in]  volume  Volume value to set.
 *
 * @return None
 */
void bsp_screen_set_volume(bsp_screen_type_t *screen, uint8_t volume);

void bsp_screen_turn_off(bsp_screen_type_t *screen);
void bsp_screen_turn_on(bsp_screen_type_t *screen);

void bsp_screen_display_status(bsp_screen_type_t *screen, bool status);
#endif

#endif // __BSP_SCREEN_H
/* End of file -------------------------------------------------------- */
