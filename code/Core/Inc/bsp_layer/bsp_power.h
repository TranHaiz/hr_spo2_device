/**
 * @file       bsp_power.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-28
 * @author     Dai Tran
 *
 * @brief      This is bsp layer for power of MCU, base on HAL_PWR
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_POWER_H
#define __BSP_POWER_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */

/* Private variables -------------------------------------------------- */


/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Put MCU into sleep mode and wait for interrupt event to wake up
 *
 */
void bsp_power_sleep_mode(void);

#endif //__BSP_POWER_H

/* End of file ------------------------------------------------------- */
