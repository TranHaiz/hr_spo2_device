/**
 * @file       bsp_rtc.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-19
 * @author     Dai Tran
 *
 * @brief      Source file for RTC BSP layer.
 */

/* Includes ------------------------------------------------------------------*/
#include "bsp_rtc.h"

/* Private enumerate/structure -----------------------------------------------*/

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Public variables --------------------------------------------------------- */
bsp_rtc_t rtc1 =
{
  .hi2c   = &hi2c1,                  /**< I2C handle used for RTC */
  .active = BSP_RTC_STATUS_DEACTIVE  /**< Initial RTC status set to deactive */
};
/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Function definitions ------------------------------------------------------*/
bsp_rtc_operation_status_t bsp_rtc_init(bsp_rtc_t *rtc)
{
  // Mark RTC as active
  rtc->active = BSP_RTC_STATUS_ACTIVE;
  // Initialize DS1307 via driver
  if (drv_ds1307_init(rtc->hi2c) == DRV_DS1307_OK)
  {
    return BSP_RTC_OPERATION_STATUS_SUCCESS;  // Init successful
  }
  else
  {
    return BSP_RTC_OPERATION_STATUS_FAILED;  // Init failed
  }
}


bsp_rtc_operation_status_t bsp_rtc_set(bsp_rtc_t *rtc)
{
  // Check if RTC is active
  if (rtc->active == BSP_RTC_STATUS_ACTIVE)
  {
    // Write time to DS1307
    if (drv_ds1307_set_time(rtc->hi2c, &rtc->time) == DRV_DS1307_OK)
    {
      return BSP_RTC_OPERATION_STATUS_SUCCESS; // Set successful
    }
    else
    {
      return BSP_RTC_OPERATION_STATUS_FAILED; // Set failed
    }
  }
  else
  {
    return BSP_RTC_OPERATION_STATUS_FAILED;  // RTC not active
  }
}

common_timeline_t bsp_rtc_get(bsp_rtc_t *rtc)
{
  // Check if RTC is active
  if (rtc->active == BSP_RTC_STATUS_ACTIVE)
  {
    drv_ds1307_get_time(rtc->hi2c, &rtc->time);
  }
  return (rtc->time);
}


/* Private definitions ------------------------------------------------------ */

/* End of file ---------------------------------------------------------------*/
