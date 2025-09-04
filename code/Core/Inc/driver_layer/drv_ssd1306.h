/**
 * @file       drv_ssd1306.h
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

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SSD1306_H__
#define __SSD1306_H__

/* Includes ----------------------------------------------------------- */

#include "font.h"
#include "icon.h"
#include "stm32f4xx_hal.h"

/* Public defines ----------------------------------------------------- */

// Start - Slave Address(R/W) - Control byte(D/C) - Data byte - Stop 
#define SSD1306_I2C_SA                  	(0x3C)    // Slave address
#define SSD1306_CONTROL_BYTE_DATA        	(0x40)
#define SSD1306_CONTROL_BYTE_COMMAND     	(0x00)

/* SSD1306 Constant */
#define DRV_SSD1306_WIDTH           (130)
#define DRV_SSD1306_HEIGHT          (64)
#define DRV_SSD1306_PAGE            (8)

#define DRV_SSD1306_BUFFER_SIZE     (1040)

#define DRV_SSD1306_BLACK           (0)
#define DRV_SSD1306_WHITE           (1)

/* Charge Bump Setting Command */
#define CHARGE_BUMP_SETTING         (0x8D)   

/* Fundamental Command */
#define DRV_SSD1306_SET_CONTRAST_CONTROL            (0x81)   
#define DRV_SSD1306_ENTIRE_DISPLAY_OFF              (0xA4)   
#define DRV_SSD1306_ENTIRE_DISPLAY_ON               (0xA5)
#define DRV_SSD1306_SET_NORMAL_DISPLAY              (0xA6)  
#define DRV_SSD1306_SET_INVERSE_DISPLAY             (0xA7)  
#define DRV_SSD1306_SET_DISPLAY_OFF                 (0xAE)  
#define DRV_SSD1306_SET_DISPLAY_ON                  (0xAF) 

/* Scrolling Command */
#define DRV_SSD1306_CONTINUMOUS_HORIZONTAL_SCROLL_SETUP
#define DRV_SSD1306_CONTINUOUS_VERTICAL_AND_HORIZONTAL_SCROLL_SETUP
#define DRV_SSD1306_DEACTIVATE_SCROLL                                          (0x2E)
#define DRV_SSD1306_ACTIVATE_SCROLL                                            (0x2F)
#define DRV_SSD1306_SET_VERTICAL_SCROLL_AREA                                   (0xA3)

/* Addrssing Setting Command */
#define DRV_SSD1306_SET_LOWER_COLUMN_START_ADDRESS_FOR_PAGE_ADDRESSING_MODE     // 0x00 - 0x0F
#define DRV_SSD1306_SET_HIGHER_COLUMN_START_ADDRESS_FOR_PAGE_ADDRESSING_MODE    // 0x10 - 0x1F
#define DRV_SSD1306_SET_MEMORY_ADDRESSING_MODE                                  (0x20)
#define DRV_SSD1306_SET_COLUMN_ADDRESS                                          (0x21)
#define DRV_SSD1306_SET_PAGE_ADDRESS                                            (0x22)
#define DRV_SSD1306_SET_PAGE_START_ADDRESS_FOR_PAGE_ADDRESSING_MODE             // 0xB0 - 0xB7

/* Hardware Configuration Command */
#define DRV_SSD1306_SET_DISPLAY_START_LINE        
#define DRV_SSD1306_SET_SEGMENT_REMAP              
#define DRV_SSD1306_SET_MULTIPLEX_RATIO                                         (0xA8)
#define DRV_SSD1306_SET_COM_OUPUT_SCAN_DIRECTION  
#define DRV_SSD1306_SET_DISPLAY_OFFSET                                          (0xD3)
#define DRV_SSD1306_SET_COM_PINS_HARDWARE_CONFIG                                (0xDA)

/* Timing & Driving Scheme Setting Command */
#define DRV_SSD1306_SET_DISPLAY_CLOCK_DIVIDE_RATIO_AND_OSC_FREQ                 (0xD5)
#define DRV_SSD1306_SET_PRE_CHARGE_PERIOD                                       (0xD9)
#define DRV_SSD1306_SET_V_COMH_DESELECT_LEVEL                                   (0xDB)

/*----------STATE FUNCTION----------*/
#define DRV_SSD1306_TRUE      (1)
#define DRV_SSD1306_FALSE     (0)
#define DRV_SSD1306_FAIL     	(-1)

/* Public enumerate/structure ----------------------------------------- */
typedef I2C_HandleTypeDef i2c_handle;

/* SSD1306 Struct */
/**
 * @details		screen state
 * 					- DRV_SSD1306_WHITE_BLACK: white char, black background
 * 					- DRV_SSD1306_BLACK_WHITE: black char, white background
 */
typedef enum
{
	DRV_SSD1306_WHITE_BLACK,
	DRV_SSD1306_BLACK_WHITE
}
drv_ssd1306_state_t;

/**
 * @brief   OLED cursor structure
 *
 * This structure defines the cursor position (x, y)
 * on the SSD1306 OLED display.
 */
typedef struct
{
	uint8_t x;
	uint8_t y;

}
drv_ssd1306_cursor_t;

/**
 * @brief   SSD1306 OLED driver class
 *
 * This structure represents the SSD1306 OLED display,
 * including I2C handle, device address, display buffer,
 * and cursor position.
 */
typedef struct
{
	i2c_handle *handle;
	uint16_t   add;
	uint8_t    buffer[DRV_SSD1306_BUFFER_SIZE];
	drv_ssd1306_cursor_t cursor;
}
drv_ssd1306_type_t;
/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern font_type_t current_font;
extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c2;

/* Public function prototypes ----------------------------------------- */
/* I2C Write Function */

/**
 * @brief Write command
 * 
 * @param[in] oled    Pointer to ssd1306_type_t variable
 * @param[in] command Select Command
 * 
 * @return  none
 */
void drv_ssd1306_write_command(drv_ssd1306_type_t *oled, uint8_t command);

/**
 * @brief Write data
 * 
 * @param[in]   oled    Pointer to ssd1306_type_t variable
 * @param[in]   buffer  1 byte pointer to data
 * @param[in]   size    Data size
 * 
 * @return  none
 */
void drv_ssd1306_write_data(drv_ssd1306_type_t *oled, uint8_t *buffer, uint16_t size);

/**
 * @brief Charge bump setting
 * 
 * @param[in]   oled        Pointer to ssd1306_type_t variable
 * @param[in]   charge_bump cmd to config charge bump
 * 
 * @note    if enable charge pump
 *               - 0x8D : Charge Pump Setting
 *               - 0x14 : Enable Charge Pump
 *               - 0xAF : Display ON
 *               - 0x10(disable, reset), 0x14(enable)
 * 
 * @return  none
 */
void drv_ssd1306_set_charge_bump(drv_ssd1306_type_t *oled, uint8_t charge_bump);

/* Fundamental Function */

/**
 * @brief  Resume display to show RAM content (normal mode).
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @note   This turns off entire display override and shows what's in display RAM.
 *
 * @return none
 */
void drv_ssd1306_entire_display_off(drv_ssd1306_type_t *oled);

/**
 * @brief  Force all pixels on, regardless of RAM content.
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @note   This is useful for testing or checking OLED pixels.
 *
 * @return none
 */
void drv_ssd1306_entire_display_on(drv_ssd1306_type_t *oled);

/**
 * @brief    Set normal display mode (white pixels ON, black pixels OFF).
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @details  This function sends command 0xA6 to the OLED controller.
 *           It sets the display to normal mode where:
 *             - 0 in display RAM = black pixel
 *             - 1 in display RAM = white pixel
 *
 * @return  none
 */
void drv_ssd1306_set_normal_display(drv_ssd1306_type_t *oled);

/**
 * @brief    Set inverted display mode (black pixels ON, white pixels OFF).
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @details  This function sends command 0xA7 to the OLED controller.
 *           It sets the display to inverted mode where:
 *             - 0 in display RAM = white pixel
 *             - 1 in display RAM = black pixel
 *
 * @note     Use this to highlight or emphasize the entire screen.
 *           Call set_normal_display() to return to normal mode (0xA6).ne
 *
 * @return   none
 */
void drv_ssd1306_set_inverse_display(drv_ssd1306_type_t *oled);

/**
 * @brief    Turn off the OLED display (sleep mode).
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @details  This function sends command 0xAE to the OLED controller.
 *           It turns off the display output without clearing the display RAM.
 *           The display enters sleep mode but retains its content in memory.
 *
 * @note     This is the default state after power-on or reset.
 *           Use set_display_on() to wake the display back up (command 0xAF).
 *
 * @return  none
 */
void drv_ssd1306_set_display_off(drv_ssd1306_type_t *oled);

/**
 * @brief    Turn on the OLED display (normal mode).
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @details  This function sends command 0xAF to the OLED controller.
 *           It wakes the display from sleep mode and resumes screen output.
 *
 * @note     This does not clear or change the display RAM content.
 *           Use after set_display_off() to resume display.
 *
 * @return   none
 */
void drv_ssd1306_set_display_on(drv_ssd1306_type_t *oled);

/**
 * @brief         Set OLED display contrast (0–255).
 * 
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @param  value  Contrast level.
 *                - 0: Lowest brightness
 *                - 255: Highest brightness
 *                - 127: Default
 *                
 * @note          Higher values increase brightness but may reduce OLED lifespan.
 *                
 * @return        none
 */
void drv_ssd1306_set_contrast_control(drv_ssd1306_type_t *oled, uint8_t value);

/* Scrolling Function */

/* Addressing Setting Function */

/**
 * @brief   Set lower 4 bits of column address in Page Addressing Mode.
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * 
 * @details This sets the low nibble (bits 0–3) of the column start address (0x00–0x0F).
 *          Used to specify where pixel data will be written in the current page.
 *
 * @param   addr  Lower column address (0x00 to 0x0F). Default is 0x00.
 *
 * @note    Combine with set_higher_column_start_address_for_page_addressing_mode()
 *          to set full 8-bit column address.
 *
 * @return  none
 */
void drv_ssd1306_set_lower_column_start_address_for_page_addressing_mode
(drv_ssd1306_type_t *oled, uint8_t addr);
/**
 * @brief   Set higher 4 bits of column address in Page Addressing Mode.
 *
 * @details This sets the high nibble (bits 4–7) of the column start address (0x10–0x1F).
 *          Used to complete the 8-bit column address when combined with lower part.
 *
 * @param[in]   oled  Pointer to ssd1306_type_t variable
 * @param[in]   addr  Higher column address (0x10 to 0x1F). Default is 0x10.
 *
 * @note    Must be used with set_lower_column_start_address_for_page_addressing_mode()
 *          to fully define the drawing start position in a page.
 *
 * @return  none
 */
void drv_ssd1306_set_higher_column_start_address_for_page_addressing_mode
(drv_ssd1306_type_t *oled, uint8_t addr);
/**
 * @brief  Set how display data is written to OLED memory.
 * 
 * @param[in]  oled  Pointer to ssd1306_type_t variable
 * @param[in]  mode  Addressing mode:
 *                      - 0: Horizontal
 *                      - 1: Vertical
 *                      - 2: Page (default)
 * 
 * @note   Controls how the OLED controller interprets data writes.
 *         - Horizontal: auto-increment column, wrap to next page.
 *         - Vertical: auto-increment page, wrap to next column.
 *         - Page: manual control of column/page.
 * 
 * @return none
 */
void drv_ssd1306_set_memory_addressing_mode(drv_ssd1306_type_t *oled, uint8_t mode);

/**
 * @brief  Set start and end column addresses for data write.
 * 
 * @param[in]  oled   Pointer to ssd1306_type_t variable
 * @param[in]  start  Column start address (0–127, default 0)
 * @param[in]  end    Column end address (0–127, default 127)
 * 
 * @note   Applies only in horizontal or vertical addressing mode.
 * 
 * @return none
 */
void drv_ssd1306_set_column_address
(drv_ssd1306_type_t *oled, uint8_t start, uint8_t end);

/**
 * @brief   Set the start and end page addresses for writing display data.
 *
 * @param[in]   oled   Pointer to ssd1306_type_t variable
 * @param[in]   start  Start page address (0–7), default is 0.
 * @param[in]   end    End page address (0–7), default is 7.
 *
 * @note    Applies in horizontal and vertical addressing modes.
 *          Each page corresponds to 8 vertical pixels.
 *
 * @return  none
 */
void drv_ssd1306_set_page_address
(drv_ssd1306_type_t *oled, uint8_t start, uint8_t end);

/**
 * @brief  Set start page address in Page Addressing Mode.
 *
 * @param[in]  oled  Pointer to ssd1306_type_t variable
 * @param[in]  page  Page address (0xB0 to 0xB7):
 *               - 0xB0 = page 0 (rows 0–7)
 *               - 0xB7 = page 7 (rows 56–63)
 *
 * @note   Used only in Page Addressing Mode.
 *
 * @return none
 */
void drv_ssd1306_set_page_start_address_for_page_addressing_mode
(drv_ssd1306_type_t *oled, uint8_t page);

/* Hardware Configuration Function */

/**
 * @brief  Set display start line (vertical scroll offset).
 *
 * @param[in]   oled       Pointer to ssd1306_type_t variable
 * @param[in]  start_line  Line address (0x40 to 0x7F). Default is 0x40 (line 0).
 *
 * @note   This sets which RAM line maps to the top of the display.
 *         Used for vertical scrolling or shifting content up/down.
 *
 * @return none
 */
void drv_ssd1306_set_display_start_line
(drv_ssd1306_type_t *oled, uint8_t start_line);

/**
 * @brief      Set segment mapping direction (column address to segment pins).
 *
 * @param[in]   oled    Pointer to ssd1306_type_t variable
 * @param[in]  mapping  Segment mapping option:
 *                      - 0xA0: column 0 → SEG0 (normal, default)
 *                      - 0xA1: column 127 → SEG0 (remapped)
 *
 * @return     none
 */
void drv_ssd1306_set_segment_remap
(drv_ssd1306_type_t *oled, uint8_t mapping);

/**
 * @brief      Set the multiplex ratio (number of active row lines).
 *
 * @param[in]  oled Pointer to ssd1306_type_t variable
 * @param[in]  mux  Multiplex ratio (15 to 63). Default is 63.
 *
 * @return     none
 */
void drv_ssd1306_set_multiplex_ratio
(drv_ssd1306_type_t *oled, uint8_t mux);

/**
 * @brief      Set COM output scan direction (vertical row order).
 *
 * @param[in]   oled Pointer to ssd1306_type_t variable
 * @param[in]  mode  Scan direction:
 *                   - 0xC0: Normal mode (COM0 → COM[N-1]) (default),
 *                   - 0xC8: Remapped mode (COM[N-1] → COM0).
 *
 * @return     none
 */
void drv_ssd1306_set_com_output_scan_direction
(drv_ssd1306_type_t *oled, uint8_t mode);

/**
 * @brief      Set vertical display offset (shift screen content up/down).
 *
 * @param[in]   oled           Pointer to ssd1306_type_t variable
 * @param[in]  vertical_shift  Number of rows to shift the display vertically (0–63).
 *                             Default is 0 (no shift).
 *
 * @return     none
 */
void drv_ssd1306_set_display_offset
(drv_ssd1306_type_t *oled, uint8_t vertical_shift);

/**
 * @brief      Set COM pins hardware configuration.
 *
 * @param[in]   oled                  Pointer to ssd1306_type_t variable
 * @param[in]  com_pin_config         COM pin configuration:
 *                                    - 0: Sequential COM pin configuration
 *                                    - 1: Alternative COM pin configuration (reset)
 *
 * @param[in]  com_left_right_remap  Left/right remap control:
 *                                    - 0: Disable (reset)
 *                                    - 1: Enable
 *
 * @return     none
 */
void drv_ssd1306_set_com_pins_hardware_config
(drv_ssd1306_type_t *oled, uint8_t com_pin_config, uint8_t com_left_right_remap);

/* Timing & Driving Scheme Setting Function */

/**
 * @brief      Set the display clock divide ratio and oscillator frequency.
 *
 * @param[in] oled           Pointer to ssd1306_type_t variable
 * @param[in]  divide_ratio  Clock divide ratio (0–15). 0 = reset.
 * @param[in]  osc_freq      Oscillator frequency (0b0000–0b1111), default is 0b1000.
 *
 * @return     none
 */
void drv_ssd1306_set_display_clock_divide_ratio_and_osc_freq
(drv_ssd1306_type_t *oled, uint8_t divide_ratio, uint8_t osc_freq);

/**
 * @brief      Set the pre-charge period for the OLED display.
 *
 * @param[in] oled      Pointer to ssd1306_type_t variable
 * @param[in]  phase_1  Duration of Phase 1 (0x01–0x15), default is 0x02.
 * @param[in]  phase_2  Duration of Phase 2 (0x01–0x15), default is 0x02.
 *
 * @return     none
 */
void drv_ssd1306_set_pre_charge_period
(drv_ssd1306_type_t *oled, uint8_t phase_1, uint8_t phase_2);

/**
 * @brief      Set VCOMH deselect level.
 *
 * @param[in]   oled           Pointer to ssd1306_type_t variable 
 * @param[in]  deselect_level  VCOMH level: 
 *                              - 0x00: ~0.43 × Vcc  
 *                              - 0x20 (reset): ~0.77 × Vcc  
 *                              - 0x30: ~0.83 × Vcc  
 *
 * @return     none
 */
void drv_ssd1306_set_v_comh_deselect_level
(drv_ssd1306_type_t *oled, uint8_t deselect_level);

/* SSD1306 Sub Function */
/**
 * @brief  Fill the entire buffer with black (all pixels off).
 *         Does not update the display.
 *
 * @param[in] oled   Pointer to ssd1306_type_t variable 
 * 
 * @return None
 */
void drv_ssd1306_black_screen(drv_ssd1306_type_t *oled);

/**
 * @brief  Fill the entire buffer with white (all pixels on).
 *         Does not update the display.
 *
 * @param[in] oled   Pointer to ssd1306_type_t variable 
 * @return None
 */
void drv_ssd1306_white_screen(drv_ssd1306_type_t *oled);

/**
 * @brief  Set one black pixel in the buffer at (x, y).
 *         This only modifies the ssd1306_buffer, not the screen.
 * @param[in] oled pointer to ssd1306_type_t variable
 * @param[in] x    Horizontal position (0 to SSD1306_WIDTH - 1)
 * @param[in] y    Vertical position (0 to SSD1306_HEIGHT - 1)
 */
void drv_ssd1306_black_pixel
(drv_ssd1306_type_t *oled, uint8_t x, uint8_t y);

/**
 * @brief  Set one white pixel in the buffer at (x, y).
 *         This only modifies the ssd1306_buffer, not the screen.
 * 
 * @param[in] oled pointer to ssd1306_type_t variable
 * @param[in] x  Horizontal position (0 to SSD1306_WIDTH - 1)
 * @param[in] y  Vertical position (0 to SSD1306_HEIGHT - 1)
 */
void drv_ssd1306_white_pixel
(drv_ssd1306_type_t *oled, uint8_t x, uint8_t y);

/**
 * @brief  Set the cursor position for subsequent text rendering.
 *
 * @param[in] oled pointer to ssd1306_type_t variable
 * @param[in] x  Horizontal position in pixels (0 to width-1).
 * @param[in] y  Vertical position in pixels (0 to height-1).
 * 
 * @return none
 */
void drv_ssd1306_set_cursor(drv_ssd1306_type_t *oled, uint8_t x, uint8_t y);

/**
 * @brief  Move cursor to the beginning of the next line (simulate newline).
 * 
 * @return none
 */
void drv_ssd1306_enter(drv_ssd1306_type_t *oled);

/**
 * @brief  Move cursor forward by the width of one space character.
 * 
 * @param[in] oled pointer to ssd1306_type_t variable
 * 
 * @return none
 */
void drv_ssd1306_space(drv_ssd1306_type_t *oled);

/*----------------------- SSD1306 Main Function -------------------------*/

/**
 * @brief  Initialize the basic config for oled
 * 
 * @param[in] oled pointer to ssd1306_type_t variable
 * @param[in] oled contrast value
 * 
 * @return none
 */
void drv_ssd1306_init(drv_ssd1306_type_t *oled, uint8_t contrast);


/**
 * @brief  Update oled screen
 * 
 * @param[in]   oled            Pointer to ssd1306_type_t variable
 * @param[in]   ssd1306_buffer  Pointer to oled data screen
 * @param[in]   size            Size of buffer 
 * 
 * @return none
 */
void drv_ssd1306_update_screen
(drv_ssd1306_type_t *oled, uint8_t ssd1306_buffer[DRV_SSD1306_BUFFER_SIZE], uint32_t size);

/**
 * @brief  Write a single character to the display buffer at current cursor position.
 *
 * @param[in] oled   Pointer to ssd1306_type_t variable
 * @param[in] font   Font to use.
 * @param[in] ch     ASCII character to write.
 * @param[in] state  Pixel state:
 *                      - 0: white char, black background
 *                      - 1: black char, white background
 * 
 * @return Result of the write operation.
 */
char drv_ssd1306_write_char
(drv_ssd1306_type_t *oled, font_type_t font, char ch, drv_ssd1306_state_t state);

/**
 * @brief  Write a string to the display buffer.
 *
 * @param[in] oled   Pointer to ssd1306_type_t variable
 * @param[in] font   Font to use.
 * @param[in] str    Pointer to the string to write.
 * @param[in] state  Pixel state:
 *                      - 0: white char, black background
 *                      - 1: black char, white background
 * 
 * @return Result of the write operation.
 */
char drv_ssd1306_write_string
(drv_ssd1306_type_t *oled, font_type_t font, char *str, drv_ssd1306_state_t state);

/**
 * @brief  Write a numbers to the display buffer.
 *
 * @param[in] oled   Pointer to ssd1306_type_t variable
 * @param[in] font   Font to use.
 * @param[in] str    Pointer to the string to write.
 * @param[in] state  Pixel state:
 *                      - 0: white char, black background
 *                      - 1: black char, white background
 * 
 * @return Result of the write operation.
 */
char drv_ssd1306_write_numbers
(drv_ssd1306_type_t *oled, font_type_t font, uint32_t num, drv_ssd1306_state_t state);

/**
 * @brief  Write a float numbers to the display buffer, maximum 2 decimal.
 *
 * @param[in] oled   Pointer to ssd1306_type_t variable
 * @param[in] font   Font to use.
 * @param[in] str    Pointer to the string to write.
 * @param[in] state  Pixel state:
 *                      - 0: white char, black background
 *                      - 1: black char, white background
 *
 * @return Result of the write operation.
 */
char drv_ssd1306_write_float_numbers
(drv_ssd1306_type_t *oled, font_type_t font, float num, drv_ssd1306_state_t state);
#endif /* __SSD1306_H__ */

/* End of file -------------------------------------------------------- */
