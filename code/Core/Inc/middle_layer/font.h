/**
 * @file       font.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-01
 * @author     Hai Tran
 *
 * @brief      Font data definitions used for rendering text
 *             on the SSD1306 OLED display.
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __FONT_H
#define __FONT_H

/* Includes ----------------------------------------------------------- */
#include <stdint.h>

/* Public defines ----------------------------------------------------- */

/* SSD1306 Include Font */
#define INCLUDE_FONT_6X8
#define INCLUDE_FONT_7X10
#define INCLUDE_FONT_11X18
#define INCLUDE_FONT_16X26

/* Public enumerate/structure ----------------------------------------- */
/* SSD1306 Font Structure */
typedef struct 
{
    uint8_t width;
    uint8_t height;
    uint16_t *data;

} 
font_type_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
/* SSD1306 Font Variable */

/**
 * @brief   Width: 6 pixels, Height: 8 pixels
*/
#ifdef INCLUDE_FONT_6X8
extern font_type_t font6x8;
#endif

/**
 * @brief   Width: 7 pixels, Height: 10 pixels
*/
#ifdef INCLUDE_FONT_7X10
extern font_type_t font7x10;
#endif

/**
 * @brief   Width: 11 pixels, Height: 18 pixels
*/
#ifdef INCLUDE_FONT_11X18
extern font_type_t font11x18;
#endif

/**
 * @brief   Width: 16 pixels, Height: 26 pixels
*/
#ifdef INCLUDE_FONT_16X26
extern font_type_t font16x26;
#endif

/* Public function prototypes ----------------------------------------- */

#endif /* __FONT_H */

/* End of file -------------------------------------------------------- */
