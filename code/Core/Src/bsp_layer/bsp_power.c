/**
 * @file       bsp_power.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-28
 * @author     Dai Tran
 *
 * @brief      This is bsp layer for power of MCU, base on HAL_PWR
 *
 */

/* Includes ----------------------------------------------------------- */
#include "bsp_power.h"
/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */

/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */

/* Function definitions ----------------------------------------------- */
void bsp_power_sleep_mode(void)
{
  HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, /*!< Keep main regulator ON during Sleep mode */
                         PWR_SLEEPENTRY_WFI);  /*Enter sleep mode and wait for interrupt (WFI) */
}

/* Private definitions ----------------------------------------------- */

/* End of file ------------------------------------------------------- */
