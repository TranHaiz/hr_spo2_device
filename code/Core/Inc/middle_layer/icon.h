/**
 * @file       icon.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-01
 * @author     Hai Tran
 *
 * @brief      Icon bitmap definitions used for rendering graphical
 *             symbols on the SSD1306 OLED display.
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __ICON_H
#define __ICON_H

/* Includes ----------------------------------------------------------- */
#include <stdint.h>

/* Public defines ----------------------------------------------------- */
#define ICON_SIZE             (128)
#define ICON_IMG_SZIE         (1040)
#define ICON_IMG_HALF_SZIE    (512)
/* SSD1306 Include Icon */
#define ICON


/* Public enumerate/structure ----------------------------------------- */

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
/* SSD1306 Icon Variable */
#ifdef  ICON
/**
 * @brief   Options in measurement result screen
 * 
 * @details Includes three options:
 *            - Save and quit
 *            - Don't save and try again
 *            - Save and try again
 */
extern const uint8_t icon_in_result_display[3][ICON_SIZE];

/**
 * @brief   Prompt user to place finger on sensor
 */
extern const uint8_t icon_please_put_on[ICON_IMG_HALF_SZIE];

/**
 * @brief   Indicate waiting for measurement result
 */
extern const uint8_t icon_wait[ICON_IMG_SZIE];

/**
 * @brief   Indicate action completed successfully
 */
extern const uint8_t icon_action_done[ICON_IMG_SZIE];

/**
 * @brief   Indicate action failed
 */
extern const uint8_t icon_action_fail[ICON_IMG_SZIE];

/**
 * @brief   Prompt verification using RFID
 */
extern const uint8_t icon_rfid_please[ICON_IMG_SZIE];

/**
 * @brief   Status ON
 */
extern const uint8_t icon_on[ICON_IMG_SZIE];

/**
 * @brief   Status ON
 */
extern const uint8_t icon_off[ICON_IMG_SZIE];

/**
 * @brief   UTE logo
 */
extern const uint8_t icon_ute[ICON_IMG_SZIE];
#endif
/* Public function prototypes ----------------------------------------- */

#endif /* __ICON_H */

/* End of file -------------------------------------------------------- */
