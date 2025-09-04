/**
 * @file       drv_ssd1306.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-15
 * @author     Hai Tran
 *
 * @brief      SSD1306 OLED display driver providing abstraction
 *             for I2C communication and graphics rendering.
 *
 */

/* Includes ----------------------------------------------------------- */
#include "drv_ssd1306.h"
#include <string.h> // memcpy

/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */
font_type_t current_font;

/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */

/* Function definitions ----------------------------------------------- */
/* I2C Write Function */
void drv_ssd1306_write_command(drv_ssd1306_type_t *oled, uint8_t command)
{
	HAL_I2C_Mem_Write(oled->handle, ((oled->add << 1) | 0), SSD1306_CONTROL_BYTE_COMMAND, 1, &command, 1, 1000);
}

void drv_ssd1306_write_data(drv_ssd1306_type_t *oled, uint8_t *buffer, uint16_t size)
{
	HAL_I2C_Mem_Write(oled->handle, ((oled->add << 1) | 0), SSD1306_CONTROL_BYTE_DATA, 1, buffer, size, 1000);
}

/* Charge Bump Setting */

void drv_ssd1306_set_charge_bump(drv_ssd1306_type_t *oled, uint8_t charge_bump)
{
	drv_ssd1306_write_command(oled, CHARGE_BUMP_SETTING);
	drv_ssd1306_write_command(oled, charge_bump);
}

/* Fundamental */
void drv_ssd1306_entire_display_off(drv_ssd1306_type_t *oled)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_DISPLAY_OFF);
}

void drv_ssd1306_entire_display_on(drv_ssd1306_type_t *oled)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_ENTIRE_DISPLAY_ON);
}

void drv_ssd1306_set_normal_display(drv_ssd1306_type_t *oled)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_NORMAL_DISPLAY);
}

void drv_ssd1306_set_inverse_display(drv_ssd1306_type_t *oled)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_INVERSE_DISPLAY);
}

void drv_ssd1306_set_display_off(drv_ssd1306_type_t *oled)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_DISPLAY_OFF);
}

void drv_ssd1306_set_display_on(drv_ssd1306_type_t *oled)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_DISPLAY_ON);
}

void drv_ssd1306_set_contrast_control(drv_ssd1306_type_t *oled, uint8_t value)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_CONTRAST_CONTROL);
	drv_ssd1306_write_command(oled, value);
}

/* Scrolling Command */

/* Addressing Setting */
void drv_ssd1306_set_lower_column_start_address_for_page_addressing_mode
(drv_ssd1306_type_t *oled, uint8_t addr)
{
	drv_ssd1306_write_command(oled, addr);
}

void drv_ssd1306_set_higher_column_start_address_for_page_addressing_mode
(drv_ssd1306_type_t *oled, uint8_t addr)
{
	drv_ssd1306_write_command(oled, addr);
}

void drv_ssd1306_set_memory_addressing_mode(drv_ssd1306_type_t *oled, uint8_t mode)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_MEMORY_ADDRESSING_MODE);
	drv_ssd1306_write_command(oled, mode);
}

void drv_ssd1306_set_column_address(drv_ssd1306_type_t *oled, uint8_t start, uint8_t end)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_COLUMN_ADDRESS);
	drv_ssd1306_write_command(oled, start);
	drv_ssd1306_write_command(oled, end);
}

void drv_ssd1306_set_page_address(drv_ssd1306_type_t *oled, uint8_t start, uint8_t end)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_PAGE_ADDRESS);
	drv_ssd1306_write_command(oled, start);
	drv_ssd1306_write_command(oled, end);
}

void drv_ssd1306_set_page_start_address_for_page_addressing_mode
(drv_ssd1306_type_t *oled, uint8_t page)
{
	drv_ssd1306_write_command(oled, page);
}

/* Hardware Configuration */
void drv_ssd1306_set_display_start_line(drv_ssd1306_type_t *oled, uint8_t start_line)
{
	drv_ssd1306_write_command(oled, start_line);
}

void drv_ssd1306_set_segment_remap(drv_ssd1306_type_t *oled, uint8_t mapping)
{
	drv_ssd1306_write_command(oled, mapping);
}

void drv_ssd1306_set_multiplex_ratio(drv_ssd1306_type_t *oled, uint8_t mux)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_MULTIPLEX_RATIO);
	drv_ssd1306_write_command(oled, mux);
}

void drv_ssd1306_set_com_output_scan_direction(drv_ssd1306_type_t *oled, uint8_t mode)
{
	drv_ssd1306_write_command(oled, mode);
}
void drv_ssd1306_set_display_offset(drv_ssd1306_type_t *oled, uint8_t vertical_shift)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_DISPLAY_OFFSET);
	drv_ssd1306_write_command(oled, vertical_shift);
}

void drv_ssd1306_set_com_pins_hardware_config
(drv_ssd1306_type_t *oled, uint8_t com_pin_config, uint8_t com_left_right_remap)
{
	uint8_t buffer = 0x02 | (com_pin_config << 4) | (com_left_right_remap << 5);

	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_COM_PINS_HARDWARE_CONFIG);
	drv_ssd1306_write_command(oled, buffer);
}

/* Timing & Driving Scheme Setting */
void drv_ssd1306_set_display_clock_divide_ratio_and_osc_freq
(drv_ssd1306_type_t *oled, uint8_t divide_ratio, uint8_t osc_freq)
{
	uint8_t buffer = (osc_freq << 4) | divide_ratio;

	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_DISPLAY_CLOCK_DIVIDE_RATIO_AND_OSC_FREQ);
	drv_ssd1306_write_command(oled, buffer);
}

void drv_ssd1306_set_pre_charge_period(drv_ssd1306_type_t *oled, uint8_t phase_1, uint8_t phase_2)
{
	uint8_t buffer = (phase_2 << 4) | phase_1;

	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_PRE_CHARGE_PERIOD);
	drv_ssd1306_write_command(oled, buffer);
}

void drv_ssd1306_set_v_comh_deselect_level(drv_ssd1306_type_t *oled, uint8_t deselect_level)
{
	drv_ssd1306_write_command(oled, DRV_SSD1306_SET_V_COMH_DESELECT_LEVEL);
	drv_ssd1306_write_command(oled, deselect_level);
}

/* SSD1306 Sub Function */
void drv_ssd1306_black_screen(drv_ssd1306_type_t *oled)
{
	for (int i = 0; i < DRV_SSD1306_BUFFER_SIZE; i++)
	{
		oled->buffer[i] = 0x00;
	}
}

void drv_ssd1306_white_screen(drv_ssd1306_type_t *oled)
{
	for (int i = 0; i < DRV_SSD1306_BUFFER_SIZE; i++)
	{
		oled->buffer[i] = 0xFF;
	}
}

// write pixel
void drv_ssd1306_black_pixel(drv_ssd1306_type_t *oled, uint8_t x, uint8_t y)
{
	// (y / 8) * SSD1306_WIDTH : page
	// y % 8 : data bit D0 - D7
	oled->buffer[x + (y / 8) * DRV_SSD1306_WIDTH] &= ~(1 << (y % 8));
}

void drv_ssd1306_white_pixel(drv_ssd1306_type_t *oled, uint8_t x, uint8_t y)
{
	// (y / 8) * SSD1306_WIDTH : page
	// y % 8 : data bit D0 - D7
	oled->buffer[x + (y / 8) * DRV_SSD1306_WIDTH] |= 1 << (y % 8);
}

/* SSD1306 Main Function */
void drv_ssd1306_init(drv_ssd1306_type_t *oled, uint8_t contrast)
{
	// SSD1306 App Note 5p

	//Enable 64 lnes
	drv_ssd1306_set_multiplex_ratio(oled, 63);

	//No vertical shift
	drv_ssd1306_set_display_offset(oled, 0);

	//Start at line 0
	drv_ssd1306_set_display_start_line(oled, 0x40);

	//Column address 127 is mapped to SEG0
	drv_ssd1306_set_segment_remap(oled, 0xA1);

	//Scan from COM63 to COM0
	drv_ssd1306_set_com_output_scan_direction(oled, 0xC8);

	/* Set COM pins hardware configuration:
	 - 1 = alternative COM pin configuration
	 - 0 = disable COM Left/Right remap
	 */
	drv_ssd1306_set_com_pins_hardware_config(oled, 1, 0);

	//Set medium brightness
	drv_ssd1306_set_contrast_control(oled, contrast);

	drv_ssd1306_entire_display_off(oled);
	//ssd1306_write_command(ENTIRE_DISPLAY_OFF);

	drv_ssd1306_set_normal_display(oled);
	//ssd1306_write_command(SET_NORMAL_DISPLAY);

	//Clock divide = 1, osc freq = 8 (default for stable display)
	drv_ssd1306_set_display_clock_divide_ratio_and_osc_freq(oled, 0, 8);

	//Enable charge pump (for internal VCC mode)
	drv_ssd1306_set_charge_bump(oled, 0x14);

	drv_ssd1306_set_display_on(oled);
	//ssd1306_write_command(ENTIRE_DISPLAY_ON);

	// Clear Ram Data
	drv_ssd1306_black_screen(oled);

	// Set cursor 0, 0
	drv_ssd1306_set_cursor(oled, 0, 0);

	//
	drv_ssd1306_update_screen(oled, oled->buffer, DRV_SSD1306_BUFFER_SIZE);
}

void drv_ssd1306_update_screen
(drv_ssd1306_type_t *oled, uint8_t ssd1306_buffer[DRV_SSD1306_BUFFER_SIZE], uint32_t size)
{
//    if(size != SSD1306_BUFFER_SIZE)
//    {
//        return; //Wrong size
//    }

	//Update screen
	for (int i = 0; i < DRV_SSD1306_PAGE; i++)
	{
		drv_ssd1306_set_page_start_address_for_page_addressing_mode(oled, 0xB0 + i);
		drv_ssd1306_set_lower_column_start_address_for_page_addressing_mode(oled, 0x00);
		drv_ssd1306_set_higher_column_start_address_for_page_addressing_mode(oled, 0x10);

		drv_ssd1306_write_data(oled, &ssd1306_buffer[DRV_SSD1306_WIDTH * i], DRV_SSD1306_WIDTH);
	}
}

/**
 *
 * @brief this function write char
 *
 * @param[in] state - 0: white char, black background
 *                  - 1: black char, white background
 */
char drv_ssd1306_write_char
(drv_ssd1306_type_t *oled, font_type_t font, char ch, drv_ssd1306_state_t state)
{
	uint32_t b;

	// Printable Characters : 32 - 126
	if (ch < 32 || ch > 126)
		return DRV_SSD1306_FAIL;

	// Check remaining space on current line
	if (DRV_SSD1306_WIDTH < (oled->cursor.x + font.width) ||
	DRV_SSD1306_HEIGHT < (oled->cursor.y + font.height))
	{
		// Not enough space on current line
		return DRV_SSD1306_FAIL;
	}

	// Use the font to write
	for (int i = 0; i < font.height; i++)
	{
		b = font.data[(ch - 32) * font.height + i];

		for (int j = 0; j < font.width; j++)
		{
			if ((b << j) & 0x8000)
			{
				if ((state & 0x1) == 0)
				{
					drv_ssd1306_white_pixel
					(oled, oled->cursor.x + j, oled->cursor.y + i);
				}
				else
				{
					drv_ssd1306_black_pixel
					(oled, oled->cursor.x + j, oled->cursor.y + i);
				}
			}
			else
			{
				if (((~state) & 0x1) == 0)
				{
					drv_ssd1306_white_pixel
					(oled, oled->cursor.x + j, oled->cursor.y + i);
				}
				else
				{
					drv_ssd1306_black_pixel
					(oled, oled->cursor.x + j, oled->cursor.y + i);
				}
			}
		}
	}

	// The current space is now taken
	oled->cursor.x += font.width;

	// Return written char for validation
	return DRV_SSD1306_TRUE;
}

char drv_ssd1306_write_string
(drv_ssd1306_type_t *oled, font_type_t font, char *str, drv_ssd1306_state_t state)
{
	current_font = font;

	// Write until null-byte
	while (*str)
	{
		uint8_t check_write =
		(drv_ssd1306_write_char(oled, font, *str, state) != DRV_SSD1306_TRUE);
		if (check_write)
		{
			// Char could not be written
			return DRV_SSD1306_FAIL;
		}

		// next char
		str++;
	}

	// Everything ok
	return DRV_SSD1306_TRUE;
}

char drv_ssd1306_write_numbers
(drv_ssd1306_type_t *oled, font_type_t font, uint32_t num, drv_ssd1306_state_t state)
{
	uint8_t buff[11];

	if (num == 0)
	{
		drv_ssd1306_write_char(oled, font, '0', state);
	}

	int i = 0;
	while ((num > 0) && (i < 10))
	{
		buff[i] = (num % 10) + '0'; //Change number to char and tủn it into buffer
		i++; //Increase index
		num /= 10; //Remove the last digit
	}

	for (int j = i - 1; j >= 0; j--)
	{
		uint8_t check = drv_ssd1306_write_char(oled, font, buff[j], state);

		//Check write status
		if (check == DRV_SSD1306_FAIL)
		{
			return DRV_SSD1306_FAIL;
			break;
		}
	}

	//everything ok
	return DRV_SSD1306_TRUE;
}

char drv_ssd1306_write_float_numbers
(drv_ssd1306_type_t *oled, font_type_t font, float num, drv_ssd1306_state_t state)
{
	//buffer contain integer part of number
	uint32_t buff_int = (uint32_t) num;

	//buffer contain decimal part of number
	uint32_t buff_decimal = (num - ((uint32_t) num)) * 100;

	//print integer part
	drv_ssd1306_write_numbers(oled, font, buff_int, state);

	//'.' between integer and decimal part
	drv_ssd1306_write_char(oled, font, ',', state);

	oled->cursor.x -= 2; //align space after ','

	//print decimal part
	drv_ssd1306_write_numbers(oled, font, buff_decimal, state);

	//everything complete
	return DRV_SSD1306_TRUE;
}

void drv_ssd1306_set_cursor(drv_ssd1306_type_t *oled, uint8_t x, uint8_t y)
{
	oled->cursor.x = x;
	oled->cursor.y = y;
}

void drv_ssd1306_enter(drv_ssd1306_type_t *oled)
{
	oled->cursor.x = 0;
	oled->cursor.y = oled->cursor.y + current_font.height;
}

void drv_ssd1306_space(drv_ssd1306_type_t *oled)
{
	oled->cursor.x += current_font.width;
}
/* Private definitions ----------------------------------------------- */

/* End of file -------------------------------------------------------- */
