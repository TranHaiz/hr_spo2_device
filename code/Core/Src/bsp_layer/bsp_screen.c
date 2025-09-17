/**
 * @file       ssd1306_app.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-01
 * @author     Hai Tran
 *
 * @brief      This is ssd1306 application layer support draw graph,..
 *
 */

/* Includes ----------------------------------------------------------- */
#include "bsp_screen.h"
/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */

#ifdef BSP_VERSION_1
screen_type_t screen_1 =
		{
				.oled.handle = &hi2c1,
				.oled.add = SSD1306_I2C_SA,

				.menu = &menu_main,
				.select = 0,
				.scroll = 0,
				.scope = BSP_SCREEN_SCOPE_x15};
#endif

/* Private variables -------------------------------------------------- */
#ifdef BSP_VERSION_2
/**
 * @brief   OLED screen instance for higher layer usage
 *
 * @details This variable defines the screen object including:
 *          - I2C handle
 *          - I2C device address
 *          - Initial cursor position (x, y)
 */
bsp_screen_type_t screen_1 =
		{
				.handle = &hi2c1,
				.add = SSD1306_I2C_SA,
				.cursor.x = 0,
				.cursor.y = 0};
#endif

/**
 * @brief   Names of the days of the week for display
 */
static const char *bsp_screen_day_in_week[7] =
		{
				"SUNDAY",
				"MONDAY",
				"TUESDAY",
				"WEDNESDAY",
				"THURSDAY",
				"FRIDAY",
				"SATURDAY"};

#ifdef BSP_VERSION_1
/* Private function prototypes ---------------------------------------- */
void bsp_screen_graph_init(screen_type_t *screen);
void bsp_screen_plot_data(screen_type_t *screen, uint32_t index, uint32_t data, uint8_t between_space);
void bsp_screen_draw_bitmap(screen_type_t *screen, const uint8_t *bitmap, uint8_t w, uint8_t h, state_ssd1306_t state);
void bsp_screen_history_part(screen_type_t *screen, patient_data_history *obj, state_ssd1306_t state);

/* Function definitions ----------------------------------------------- */
void bsp_screen_init(screen_type_t *screen)
{
	drv_ssd1306_init(&screen->oled);
}

void bsp_screen_menu_display(screen_type_t *screen)
{
	// CLear screen
	drv_ssd1306_black_screen(&screen->oled);
	// Set cursor at (0;0)
	drv_ssd1306_set_cursor(&screen->oled, 0, 0);

	// WRITE MENU
	if (screen->menu->opt[3][0] == NULL)
	{
		for (int i = 0; i < 3; i++) // Use font11x18, so maximum can display is 3
		{
			// Display menu option
			drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, screen->menu->opt[i], (i == screen->select));

			// Enter next line
			drv_ssd1306_enter(&screen->oled);
		}
	}
	else
	{
		for (int i = 0; i < 3; i++) // Use font11x18, so maximum can display is 3
		{
			// Display menu option
			drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT,
															 screen->menu->opt[i + screen->select - 1 * screen->scroll], (i == screen->scroll));
			/*
			 *(i == scroll) means that selected so invert display
			 */

			// Enter next line
			drv_ssd1306_enter(&screen->oled);
		}
	}

	// UPDATE SCRREEN
	drv_ssd1306_update_screen(&screen->oled, screen->oled.buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_history_graph(screen_type_t *screen, uint32_t *data, uint32_t start_index, uint32_t size)
{
	// Stop index - maximum can display
	uint32_t stop = (120 / (screen->scope));

	// check if enough data to display
	if (start_index + stop > size)
	{
		return FAIL; // MAXIMUM DATA, CAN'T NOT DISPLAY MORE
	}

	// if data < stop then display less
	if (size < stop)
	{
		stop = size;
	}

	// clear screen
	drv_ssd1306_black_screen(&screen->oled);

	// OX, OY INIT
	bsp_screen_graph_init(screen);

	// DRAW DATA ON GRAPH
	for (int i = 0; i < stop; i++)
	{
		bsp_screen_plot_data(screen, i + 1, data[start_index + i], screen->scope);
	}

	// UPDATE SCREEN
	drv_ssd1306_update_screen(&screen->oled, screen->oled.buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_result_display(screen_type_t *screen, data_patient *data)
{
	// Clean screen
	drv_ssd1306_black_screen(&screen->oled);
	// Set cursor at (0; 0)
	drv_ssd1306_set_cursor(&screen->oled, 0, 0);

	// Result of heart rate
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, "HR:", 0);
	drv_ssd1306_write_float_numbers(&screen->oled, BSP_SCREEN_GENERAL_FONT, data->hr, 0);

	// Enter
	drv_ssd1306_enter(&screen->oled);
	screen->oled.cursor.y -= 2; // align for compatible

	// result of spo2
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, "SPO2:", 0);
	drv_ssd1306_write_float_numbers(&screen->oled, BSP_SCREEN_GENERAL_FONT, data->spo2, 0);

	// Set fixed cursor for icon
	screen->oled.cursor.y = 0x20;
	screen->oled.cursor.x = 0;

	// Add icon: save, again, save and again
	for (int i = 0; i < 3; i++)
	{
		// Draw icon
		bsp_screen_draw_bitmap(screen, icon_in_result_display[i], 32, 32, (i == screen->select));
		// Space
		drv_ssd1306_space(&screen->oled);
	}

	// Update screen
	drv_ssd1306_update_screen(&screen->oled, screen->oled.buffer, DRV_SSD1306_BUFFER_SIZE);
}

//
// void time_setting_display(timeline_t *current_time, uint8_t select)
//{
//	//Clean screen
//	ssd1306_black_screen();
//	//Set cursor at (0; 0)
//	ssd1306_set_cursor(0, 0);
//
//	ssd1306_write_numbers(GENERAL_FONT, current_time->day, (0 == select));	 //DD
//	ssd1306_write_string(GENERAL_FONT, "/", 0);	  				 //'/'
//	ssd1306_write_numbers(GENERAL_FONT, current_time->month, (1 == select)); //MM
//	ssd1306_write_string(GENERAL_FONT, "/", 0);	  				 //'/'
//	ssd1306_write_numbers(GENERAL_FONT, current_time->year, (2 == select));  //YY
//
//	ssd1306_enter();
//
//	ssd1306_write_string(GENERAL_FONT, DATE_IN_WEEK[current_time->date - 1], (3 == select)); //Date
//
//	ssd1306_enter();
//
//	ssd1306_write_numbers(GENERAL_FONT, current_time->hour, (4 == select)); 	//Hour
//	ssd1306_write_string(GENERAL_FONT, ":", 0);	  					//':'
//	ssd1306_write_numbers(GENERAL_FONT, current_time->minute, (5 == select));   //Minute
//	ssd1306_write_string(GENERAL_FONT, ":", 0);	  					//':'
//	ssd1306_write_numbers(GENERAL_FONT, current_time->second, (6 == select));	//Second
//
//	ssd1306_update_screen(ssd1306_buffer, SSD1306_BUFFER_SIZE);
//}
//
// void screen_sensity_setting(char *str, uint32_t value)
//{
//	//Clean screen
//	ssd1306_black_screen();
//	//Set cursor at (0; 0)
//	ssd1306_set_cursor(0, 0);
//
//	ssd1306_write_string(font16x26, str, 0);
//
//	ssd1306_set_cursor(25, 30);
//
//	ssd1306_write_char(font16x26, '-', 0);
//
//	ssd1306_write_numbers(font16x26, value, 1);
//
//	ssd1306_write_char(font16x26, '+', 0);
//
//	ssd1306_update_screen(ssd1306_buffer, SSD1306_BUFFER_SIZE);
//}
//
// void screen_contrast_setting(uint32_t value)
//{
//	set_contrast_control((uint8_t) value);
//	screen_sensity_setting("Contrast", value);
//}
// void sensity_volume_setting(uint32_t value)
//{
//	//Add adjust volume buzzer at this
//
//	screen_sensity_setting("_Volume_", value);
//}
//
void bsp_screen_history_list(screen_type_t *screen, patient_data_history *obj)
{
	// CLear screen
	drv_ssd1306_black_screen(&screen->oled);
	// Set cursor at (0;0)
	drv_ssd1306_set_cursor(&screen->oled, 0, 0);

	// Selected background
	if (screen->scroll == 0)
	{
		for (int i = 0; i < ((DRV_SSD1306_HEIGHT / 2) - 2); i++)
		{
			for (int j = 0; j < DRV_SSD1306_WIDTH; j++)
			{
				drv_ssd1306_white_pixel(&screen->oled, j, i);
			}
		}
	}
	else
	{
		for (int i = ((DRV_SSD1306_HEIGHT / 2) - 2); i < DRV_SSD1306_HEIGHT; i++)
		{
			for (int j = 0; j < DRV_SSD1306_WIDTH; j++)
			{
				drv_ssd1306_white_pixel(&screen->oled, j, i);
			}
		}
	}

	// WRITE LIST
	for (int i = 0; i < 2; i++) // History maximum can display is 2
	{
		// Display menu option
		bsp_screen_history_part(screen, &obj[i + screen->select - 1 * (screen->scroll)], (i == screen->scroll));
		/*
		 *(i == scroll) means that selected so invert display
		 */

		// Enter next line
		drv_ssd1306_set_cursor(&screen->oled, 0, 32);
	}

	// Update screen
	drv_ssd1306_update_screen(&screen->oled, screen->oled.buffer, DRV_SSD1306_BUFFER_SIZE);
}
//
// void screen_enter_password_display(uint32_t value)
//{
//	//Clean screen
//	ssd1306_black_screen();
//	//Set cursor at (0; 0)
//	ssd1306_set_cursor(0, 0);
//
//	ssd1306_write_string(font7x10, "Enter ur password", 0);
//
//	ssd1306_set_cursor(0, 25);
//
//	ssd1306_write_char(font11x18, '>', 0);
//	ssd1306_space();
//	ssd1306_write_numbers(font11x18, value, 1);
//
//	//Update screen
//	ssd1306_update_screen(ssd1306_buffer, SSD1306_BUFFER_SIZE);
//}
//
void bsp_screen_announce_measure(screen_type_t *screen)
{
	// CLear screen
	drv_ssd1306_black_screen(&screen->oled);
	// Set cursor at (0;0)
	drv_ssd1306_set_cursor(&screen->oled, 0, 0);

	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, "Put", DRV_SSD1306_WHITE_BLACK);

	drv_ssd1306_enter(&screen->oled);

	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, "on", DRV_SSD1306_WHITE_BLACK);

	drv_ssd1306_enter(&screen->oled);

	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, "!!", DRV_SSD1306_WHITE_BLACK);

	drv_ssd1306_set_cursor(&screen->oled, 30, 0);

	bsp_screen_draw_bitmap(screen, icon_please_put_on, 64, 64, DRV_SSD1306_WHITE_BLACK);

	// UPDATE SCRREEN
	drv_ssd1306_update_screen(&screen->oled, screen->oled.buffer, DRV_SSD1306_BUFFER_SIZE);
}
//
////warning function, use it compatible
// void screen_measuring_display(void)
//{
//	//CLear screen
//	ssd1306_black_screen();
//
//	ssd1306_write_string(GENERAL_FONT, "Wait..wait.", 0);
//
//	//draw loading at row 4
//	for(int j = 4; j < 9; j++)
//	{
//		for(int i = (SSD1306_WIDTH * j); i < (SSD1306_WIDTH * (j + 1)); i++)
//		{
//			//Add break condition at here
//
//			ssd1306_buffer[i] = 0xff;
//
//			//UPDATE SCRREEN
//			ssd1306_update_screen(ssd1306_buffer, SSD1306_BUFFER_SIZE);
//
//			HAL_Delay(5);
//		}
//	}
// }
//
void bsp_screen_measure(screen_type_t *screen)
{
	// CLear screen
	drv_ssd1306_black_screen(&screen->oled);
	// Set cursor at (0;0)
	drv_ssd1306_set_cursor(&screen->oled, 0, 0);

	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, "ENTER OK", 0);
	drv_ssd1306_enter(&screen->oled);
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_GENERAL_FONT, "TO MEASURE", 0);

	// UPDATE SCRREEN
	drv_ssd1306_update_screen(&screen->oled, screen->oled.buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_draw_img(screen_type_t *screen, uint8_t *img)
{
	drv_ssd1306_update_screen(&screen->oled, img, DRV_SSD1306_BUFFER_SIZE);
}
/* Private definitions ----------------------------------------------- */
int add = 0;

void bsp_screen_graph_init(screen_type_t *screen)
{
	// OY
	for (int i = 0; i < DRV_SSD1306_HEIGHT; i++)
	{
		drv_ssd1306_white_pixel(&screen->oled, BSP_SCREEN_GRAPH_MARGIN_LEFT, i);

		// DRAW -|-
		if (((i % BSP_SCREEN_OY_SCOPE) == 0) && (i >= BSP_SCREEN_OY_SCOPE) && (i <= 60))
		{
			drv_ssd1306_white_pixel(&screen->oled, BSP_SCREEN_GRAPH_MARGIN_LEFT - 1, i); // ADD PIXEL LEFT
			drv_ssd1306_white_pixel(&screen->oled, BSP_SCREEN_GRAPH_MARGIN_LEFT + 1, i); // ADD PIXEL RIGHT
		}
	}
	// OX
	for (int i = 0; i < DRV_SSD1306_WIDTH; i++)
	{
		drv_ssd1306_white_pixel(&screen->oled, i, DRV_SSD1306_HEIGHT - GRAPH_MARGIN_BOTTOM);

		/**
		 *        |
		 *  DRAW ---
		 *  	  	|
		 */
		if (((i % screen->scope) == 4) && (i >= (screen->scope + 4)) && (i <= (DRV_SSD1306_WIDTH - 4)))
		{
			// ADD PIXEL DOWN
			drv_ssd1306_white_pixel(&screen->oled, i, DRV_SSD1306_HEIGHT - GRAPH_MARGIN_BOTTOM + 1);
			// ADD PIXEL UP
			drv_ssd1306_white_pixel(&screen->oled, i, DRV_SSD1306_HEIGHT - GRAPH_MARGIN_BOTTOM - 1);

			add++;
		}
	}
}

void bsp_screen_plot_data(screen_type_t *screen, uint32_t index, uint32_t data, uint8_t between_space)
{
	// DRAW NEW DATA
	for (int i = GRAPH_MARGIN_BOTTOM; i < data + GRAPH_MARGIN_BOTTOM; i++)
	{
		drv_ssd1306_white_pixel(&screen->oled, index * between_space + BSP_SCREEN_GRAPH_MARGIN_LEFT, DRV_SSD1306_HEIGHT - 2 - i);
		/*add 2 align because write pixel algorithm*/
	}
}

void bsp_screen_draw_bitmap(screen_type_t *screen, const uint8_t *bitmap, uint8_t w, uint8_t h, state_ssd1306_t state)
{
	for (uint8_t i = 0; i < w; i++)
	{
		for (uint8_t j = 0; j < (h / 8); j++)
		{
			uint8_t byte = bitmap[i + j * w];
			for (uint8_t b = 0; b < 8; b++)
			{
				// main
				if (byte & (1 << b))
				{
					if (state)
					{
						drv_ssd1306_white_pixel(&screen->oled, screen->oled.cursor.x + i, screen->oled.cursor.y + j * 8 + b);
					}
					else
					{
						drv_ssd1306_black_pixel(&screen->oled, screen->oled.cursor.x + i, screen->oled.cursor.y + j * 8 + b);
					}
				}
				// background
				else
				{
					if (state)
					{
						drv_ssd1306_black_pixel(&screen->oled, screen->oled.cursor.x + i, screen->oled.cursor.y + j * 8 + b);
					}
					else
					{
						drv_ssd1306_white_pixel(&screen->oled, screen->oled.cursor.x + i, screen->oled.cursor.y + j * 8 + b);
					}
				}
			}
		}
	}
	screen->oled.cursor.x += w;
}

void bsp_screen_history_part(screen_type_t *screen, patient_data_history *obj, state_ssd1306_t state)
{
	// Write time
	drv_ssd1306_write_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.day, state);		// DD
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, "/", state);							//'/'
	drv_ssd1306_write_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.month, state); // MM
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, "/", state);							//'/'
	drv_ssd1306_write_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.year, state);	// YY
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, "; ", state);

	drv_ssd1306_write_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.hour, state);	 // Hour
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, ":", state);							 //':'
	drv_ssd1306_write_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.minute, state); // Minute
	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, ":", state);							 //':'
	drv_ssd1306_write_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.second, state); // Second

	drv_ssd1306_enter(&screen->oled);

	// Write data

	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, "HR:", state);
	drv_ssd1306_write_float_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->data.hr, state);

	drv_ssd1306_enter(&screen->oled);

	drv_ssd1306_write_string(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, "Spo2:", state);
	drv_ssd1306_write_float_numbers(&screen->oled, BSP_SCREEN_HISTORY_LIST_FONT, obj->data.spo2, state);
}
#endif

#ifdef BSP_VERSION_2
/* Private function prototypes ---------------------------------------- */
/**
 * @brief   	Draw the Ox and Oy on the OLED screen
 *
 * @details 	This function renders the X (horizontal) and Y (vertical)
 *          	axes as dash marks or ticks on the screen, according to the
 *          	specified scale. It prepares the grid for graph plotting.
 *
 * @param[in]   screen  Pointer to the screen object
 * @param[in]   scope   Spacing between points or ticks on the axes
 *
 * @return 	None
 *
 */
void bsp_screen_graph_init(bsp_screen_type_t *screen, bsp_screen_scope_t scope);

/**
 * @brief      Plot a data point as a vertical bar on the OLED screen
 *
 * @details    This function draws a single data point in bar form at the specified X-axis index.
 *             The height of the bar is determined by the `data` value. The `between_space` parameter
 *             sets the horizontal spacing between consecutive bars, allowing for a bar-graph style display.
 *
 * @param[in]  screen          Pointer to the screen object
 * @param[in]  index           Position along the X-axis for this bar
 * @param[in]  data            Height of the bar, representing the data value
 * @param[in]  between_space   Horizontal spacing between bars
 *
 * @return     None
 */
void bsp_screen_plot_data(bsp_screen_type_t *screen, uint32_t index, uint32_t data, uint8_t between_space);

/**
 * @brief      Draw a bitmap image on the OLED screen
 *
 * @details    Renders a monochrome bitmap at the current cursor position using the specified state.
 *
 * @param[in]  screen   Pointer to the screen object
 * @param[in]  bitmap   Pointer to the bitmap data array
 * @param[in]  w        Width of the bitmap in pixels
 * @param[in]  h        Height of the bitmap in pixels
 * @param[in]  state    Drawing mode
 *
 * @return     None
 */
void bsp_screen_draw_bitmap(bsp_screen_type_t *screen,
														const uint8_t *bitmap, uint8_t w,
														uint8_t h,
														drv_ssd1306_state_t state);

/**
 * @brief      Display a single patient history entry on the OLED screen
 *
 * @details    Writes the timestamp (date and time) and measurement data (HR and SpO2)
 *             for one record in a formatted style using the history list font.
 *
 * @param[in]  screen  Pointer to the screen object
 * @param[in]  obj     Pointer to the patient record to display
 * @param[in]  state   Drawing mode (set, clear, invert)
 *
 * @return     None
 */
void bsp_screen_history_part(bsp_screen_type_t *screen,
														 common_patient_record_t *obj,
														 drv_ssd1306_state_t state);

/* Function definitions ----------------------------------------------- */
void bsp_screen_init(bsp_screen_type_t *screen, uint8_t contrast)
{
	drv_ssd1306_init(screen, contrast);
}

void bsp_screen_menu_display(bsp_screen_type_t *screen,
														 common_menu_type_t *menu,
														 uint32_t select,
														 uint32_t scroll)
{
	// CLear screen
	drv_ssd1306_black_screen(screen);
	// Set cursor at (0;0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	// Plot menu
	if (menu->opt[3][0] == NULL)
	{
		// Menu has 3 or fewer options
		for (int i = 0; i < 3; i++) // Max 3 options with font11x18
		{
			// Display the i-th menu option, highlight if selected
			drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, menu->opt[i], (i == select));

			// Enter next line
			drv_ssd1306_enter(screen);
		}
	}
	else
	{
		for (int i = 0; i < 3; i++) // Max 3 visible options at a time
		{
			// Display the menu option corresponding to scroll offset, highlight current scroll
			drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, menu->opt[i + select - 1 * scroll], (i == scroll));

			// Enter next line
			drv_ssd1306_enter(screen);
		}
	}

	// Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_history_graph(bsp_screen_type_t *screen,
															uint32_t *data,
															uint32_t size,
															bsp_screen_scope_t scope)
{
	//Stop index - maximum can display
	uint32_t stop = (BSP_SCREEN_GRAPH_WIDTH / scope);

	//Use less if data is smaller
	if (size < stop)
	{
		stop = size;
	}

	//Clear screen
	drv_ssd1306_black_screen(screen);

	//Draw Ox and Oy
	bsp_screen_graph_init(screen, scope);

	//Plot data
	for (int i = 0; i < stop - 1; i++)
	{
		bsp_screen_plot_data(screen, i + 1, data[i], scope);
	}

	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_result_display(bsp_screen_type_t *screen, common_patient_data_t *data, uint32_t select)
{
	// Clean screen
	drv_ssd1306_black_screen(screen);
	// Set cursor at (0; 0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	// Result of heart rate
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "HR:", 0);
	drv_ssd1306_write_float_numbers(screen, BSP_SCREEN_GENERAL_FONT, data->hr, 0);

	// Enter
	drv_ssd1306_enter(screen);
	screen->cursor.y -= 2; // align for compatible

	// result of spo2
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "SPO2:", 0);
	drv_ssd1306_write_float_numbers(screen, BSP_SCREEN_GENERAL_FONT, data->spo2, 0);

	// Set fixed cursor for icon
	screen->cursor.y = 0x20;
	screen->cursor.x = 0;

	//Add icon: save, again, save and again
	for (int i = 0; i < 3; i++)
	{
		//Draw icon
		bsp_screen_draw_bitmap(screen, icon_in_result_display[i], 32, 32, (i == select));
		// Space
		drv_ssd1306_space(screen);
	}

	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_setting_time(bsp_screen_type_t *screen, common_timeline_t *time, uint32_t select)
{
	// Clean screen
	drv_ssd1306_black_screen(screen);
	// Set cursor at (0; 0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	//Display date(DD/MM/YYYY)
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_GENERAL_FONT, time->date, (0 == select));	//DD
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "/", 0);											//'/'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_GENERAL_FONT, time->month, (1 == select)); //MM
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "/", 0);											//'/'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_GENERAL_FONT, time->year, (2 == select));	//YYYY

	drv_ssd1306_enter(screen);

	//Display day of week
	if (time->day == 0)
	{
		time->day = SUNDAY; //Ensure no unvalid parameter
	}
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, bsp_screen_day_in_week[time->day - 1], (3 == select)); // Date

	drv_ssd1306_enter(screen);

	//Display time (hour:minute:second)
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_GENERAL_FONT, time->hour, (4 == select));	 // Hour
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, ":", 0);											 //':'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_GENERAL_FONT, time->minute, (5 == select)); // Minute
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, ":", 0);											 //':'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_GENERAL_FONT, time->second, (6 == select)); // Second

	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

// void screen_sensity_setting(char *str, uint32_t value)
//{
//	//Clean screen
//	ssd1306_black_screen();
//	//Set cursor at (0; 0)
//	ssd1306_set_cursor(0, 0);
//
//	ssd1306_write_string(font16x26, str, 0);
//
//	ssd1306_set_cursor(25, 30);
//
//	ssd1306_write_char(font16x26, '-', 0);
//
//	ssd1306_write_numbers(font16x26, value, 1);
//
//	ssd1306_write_char(font16x26, '+', 0);
//
//	ssd1306_update_screen(ssd1306_buffer, SSD1306_BUFFER_SIZE);
// }

// void screen_contrast_setting(uint32_t value)
//{
//	set_contrast_control((uint8_t) value);
//	screen_sensity_setting("Contrast", value);
// }
// void sensity_volume_setting(uint32_t value)
//{
//	//Add adjust volume buzzer at this
//
//	screen_sensity_setting("_Volume_", value);
// }

void bsp_screen_history_list(bsp_screen_type_t *screen, common_patient_record_t *obj, uint32_t select)
{
	//CLear screen
	drv_ssd1306_black_screen(screen);
	//Set cursor at (0;0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	//Draw selected background
	if (select == 0)
	{
		for (int i = 0; i < ((DRV_SSD1306_HEIGHT / 2) - 2); i++)
		{
			for (int j = 0; j < DRV_SSD1306_WIDTH; j++)
			{
				drv_ssd1306_white_pixel(screen, j, i);
			}
		}
	}
	else
	{
		for (int i = ((DRV_SSD1306_HEIGHT / 2) - 2); i < DRV_SSD1306_HEIGHT; i++)
		{
			for (int j = 0; j < DRV_SSD1306_WIDTH; j++)
			{
				drv_ssd1306_white_pixel(screen, j, i);
			}
		}
	}

	//Write up to 2 history records
	for (int i = 0; i < 2; i++) 
	{
		//Display individual history record
		bsp_screen_history_part(screen, &obj[i], (i == select));
		/*
		 *(i == scroll) means that selected so invert display
		 */

		//Enter next line
		drv_ssd1306_set_cursor(screen, 0, (BSP_SCREEN_HEIGHT / 2));
	}

	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_enter_password_display(bsp_screen_type_t *screen, uint32_t value)
{
	// CLear screen
	drv_ssd1306_black_screen(screen);
	// Set cursor at (0;0)
	drv_ssd1306_set_cursor(screen, 0, 4);

	//Display instruction
	drv_ssd1306_write_string(screen, font7x10, "Enter password", 0);

	//Move cursor to input line
	drv_ssd1306_set_cursor(screen, 0, 25);

	//Display input prompt '>'
	drv_ssd1306_write_char(screen, font11x18, '>', 0);
	drv_ssd1306_space(screen);

	//Display entered password value
	drv_ssd1306_write_numbers(screen, font11x18, value, 1);

	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_enter_rfid_display(bsp_screen_type_t *screen)
{
	drv_ssd1306_update_screen(screen, icon_rfid_please, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_announce_measure(bsp_screen_type_t *screen)
{
	//CLear screen
	drv_ssd1306_black_screen(screen);
	//Set cursor at (0;0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	//Write intruction
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "Put", DRV_SSD1306_WHITE_BLACK);

	drv_ssd1306_enter(screen);

	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "on", DRV_SSD1306_WHITE_BLACK);

	drv_ssd1306_enter(screen);

	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "!!", DRV_SSD1306_WHITE_BLACK);

	drv_ssd1306_set_cursor(screen, 30, 0);

	//Draw kawai icon
	bsp_screen_draw_bitmap(screen, icon_please_put_on, 64, 64, DRV_SSD1306_WHITE_BLACK);

	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}
//
////warning function, use it compatible
// void screen_measuring_display(void)
//{
//	//CLear screen
//	ssd1306_black_screen();
//
//	ssd1306_write_string(GENERAL_FONT, "Wait..wait.", 0);
//
//	//draw loading at row 4
//	for(int j = 4; j < 9; j++)
//	{
//		for(int i = (SSD1306_WIDTH * j); i < (SSD1306_WIDTH * (j + 1)); i++)
//		{
//			//Add break condition at here
//
//			ssd1306_buffer[i] = 0xff;
//
//			//UPDATE SCRREEN
//			ssd1306_update_screen(ssd1306_buffer, SSD1306_BUFFER_SIZE);
//
//			HAL_Delay(5);
//		}
//	}
// }
//
void bsp_screen_measure(bsp_screen_type_t *screen)
{
	//CLear screen
	drv_ssd1306_black_screen(screen);
	//Set cursor at (0;0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "ENTER OK", 0);
	drv_ssd1306_enter(screen);
	drv_ssd1306_write_string(screen, BSP_SCREEN_GENERAL_FONT, "TO MEASURE", 0);

	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_measuring_display(bsp_screen_type_t *screen)
{
	bsp_screen_draw_img(screen, icon_wait);
	return;
}

void bsp_screen_draw_img(bsp_screen_type_t *screen, uint8_t *img)
{
	drv_ssd1306_update_screen(screen, img, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_set_contrast(bsp_screen_type_t *screen, uint8_t contrast)
{
	//CLear screen
	drv_ssd1306_black_screen(screen);
	//Set cursor at (0;0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	//Write lable
	drv_ssd1306_write_string(screen, font16x26, "Contrast:", DRV_SSD1306_WHITE_BLACK);
	drv_ssd1306_set_cursor(screen, 24, 30); // Align center
	
	//Dsplay contrast value
	drv_ssd1306_write_string(screen, font16x26, "-", DRV_SSD1306_WHITE_BLACK);
	drv_ssd1306_write_numbers(screen, font16x26, (uint32_t)contrast, DRV_SSD1306_BLACK_WHITE);
	drv_ssd1306_write_string(screen, font16x26, "+", DRV_SSD1306_WHITE_BLACK);

	//Adjust screen contrast
	drv_ssd1306_set_contrast_control(screen, contrast);
	
	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_set_volume(bsp_screen_type_t *screen, uint8_t volume)
{
	//CLear screen
	drv_ssd1306_black_screen(screen);
	//Set cursor at (0;0)
	drv_ssd1306_set_cursor(screen, 0, 0);

	//Write lable
	drv_ssd1306_write_string(screen, font16x26, "Volume:", DRV_SSD1306_WHITE_BLACK);
	drv_ssd1306_set_cursor(screen, 24, 30); // Align center
	
	//Dsplay buzzer value
	drv_ssd1306_write_string(screen, font16x26, "-", DRV_SSD1306_WHITE_BLACK);
	drv_ssd1306_write_numbers(screen, font16x26, (uint32_t)volume, DRV_SSD1306_BLACK_WHITE);
	drv_ssd1306_write_string(screen, font16x26, "+", DRV_SSD1306_WHITE_BLACK);
	
	//Update screen
	drv_ssd1306_update_screen(screen, screen->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void bsp_screen_turn_off(bsp_screen_type_t *screen)
{
	drv_ssd1306_set_display_off(screen);
}

void bsp_screen_turn_on(bsp_screen_type_t *screen)
{
	drv_ssd1306_set_display_on(screen);
}

void bsp_screen_display_status(bsp_screen_type_t *screen, bool status){
  if(status)
  {
    bsp_screen_draw_img(screen, icon_on);
  }
  else
  {
    bsp_screen_draw_img(screen, icon_off);
  }
}
/* Private definitions ----------------------------------------------- */
void bsp_screen_graph_init(bsp_screen_type_t *screen, bsp_screen_scope_t scope)
{
	//Oy axis
	for (int y = 0; y < DRV_SSD1306_HEIGHT - BSP_SCREEN_GRAPH_MARGIN_BOTTOM; y++)
	{
		drv_ssd1306_white_pixel(screen, BSP_SCREEN_GRAPH_MARGIN_LEFT, y);

		//Draw -|-
		if ((y % BSP_SCREEN_OY_SCOPE) == 0 && y > 0)
		{
			drv_ssd1306_white_pixel(screen, BSP_SCREEN_GRAPH_MARGIN_LEFT - 1, y);
			drv_ssd1306_white_pixel(screen, BSP_SCREEN_GRAPH_MARGIN_LEFT + 1, y);
		}
	}

	//Ox axis
	for (int x = BSP_SCREEN_GRAPH_MARGIN_LEFT; x < DRV_SSD1306_WIDTH; x++)
	{
		drv_ssd1306_white_pixel(screen, x, DRV_SSD1306_HEIGHT - BSP_SCREEN_GRAPH_MARGIN_BOTTOM);

		// Draw +
		if (((x - BSP_SCREEN_GRAPH_MARGIN_LEFT) % scope == 0) && (x > BSP_SCREEN_GRAPH_MARGIN_LEFT))
		{
			if (DRV_SSD1306_HEIGHT - BSP_SCREEN_GRAPH_MARGIN_BOTTOM + 1 < DRV_SSD1306_HEIGHT)
				drv_ssd1306_white_pixel(screen, x, DRV_SSD1306_HEIGHT - BSP_SCREEN_GRAPH_MARGIN_BOTTOM + 1);

			drv_ssd1306_white_pixel(screen, x, DRV_SSD1306_HEIGHT - BSP_SCREEN_GRAPH_MARGIN_BOTTOM - 1);
		}
	}
}

void bsp_screen_plot_data(bsp_screen_type_t *screen, uint32_t index, uint32_t data, uint8_t between_space)
{
	//Plot new data
	for (int i = BSP_SCREEN_GRAPH_MARGIN_BOTTOM; i < data + BSP_SCREEN_GRAPH_MARGIN_BOTTOM; i++)
	{
		drv_ssd1306_white_pixel(screen, (index * between_space) + BSP_SCREEN_GRAPH_MARGIN_LEFT, DRV_SSD1306_HEIGHT - 2 - i);
		/*add 2 align because write pixel algorithm*/
	}
}

void bsp_screen_draw_bitmap(bsp_screen_type_t *screen,
														const uint8_t *bitmap,
														uint8_t w, uint8_t h,
														drv_ssd1306_state_t state)
{
	for (uint8_t i = 0; i < w; i++)
	{
		for (uint8_t j = 0; j < (h / 8); j++)
		{
			uint8_t byte = bitmap[i + j * w];
			for (uint8_t b = 0; b < 8; b++)
			{
				//Object
				if (byte & (1 << b))
				{
					if (state)
					{
						drv_ssd1306_white_pixel(screen, screen->cursor.x + i, screen->cursor.y + j * 8 + b);
					}
					else
					{
						drv_ssd1306_black_pixel(screen, screen->cursor.x + i, screen->cursor.y + j * 8 + b);
					}
				}
				//Background
				else
				{
					if (state)
					{
						drv_ssd1306_black_pixel(screen, screen->cursor.x + i, screen->cursor.y + j * 8 + b);
					}
					else
					{
						drv_ssd1306_white_pixel(screen, screen->cursor.x + i, screen->cursor.y + j * 8 + b);
					}
				}
			}
		}
	}
	screen->cursor.x += w;
}

void bsp_screen_history_part(bsp_screen_type_t *screen,
														 common_patient_record_t *obj,
														 drv_ssd1306_state_t state)
{
	//Display date: DD/MM/YY
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.date, state);	 // DD
	drv_ssd1306_write_string(screen, BSP_SCREEN_HISTORY_LIST_FONT, "/", state);							 //'/'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.month, state); // MM
	drv_ssd1306_write_string(screen, BSP_SCREEN_HISTORY_LIST_FONT, "/", state);							 //'/'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.year, state);	 // YY

	//Space between date and time
	drv_ssd1306_write_string(screen, BSP_SCREEN_HISTORY_LIST_FONT, " ", state);

	//Display time: HH:MM:SS
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.hour, state);		// Hour
	drv_ssd1306_write_string(screen, BSP_SCREEN_HISTORY_LIST_FONT, ":", state);								//':'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.minute, state); // Minute
	drv_ssd1306_write_string(screen, BSP_SCREEN_HISTORY_LIST_FONT, ":", state);								//':'
	drv_ssd1306_write_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->time.second, state); // Second

	drv_ssd1306_enter(screen);

	// Display heart rate
	drv_ssd1306_write_string(screen, BSP_SCREEN_HISTORY_LIST_FONT, "HR:", state);
	drv_ssd1306_write_float_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->data.hr, state);

	drv_ssd1306_enter(screen);

	//Display SpO2
	drv_ssd1306_write_string(screen, BSP_SCREEN_HISTORY_LIST_FONT, "Spo2:", state);
	drv_ssd1306_write_float_numbers(screen, BSP_SCREEN_HISTORY_LIST_FONT, obj->data.spo2, state);
}
#endif
/* End of file -------------------------------------------------------- */
