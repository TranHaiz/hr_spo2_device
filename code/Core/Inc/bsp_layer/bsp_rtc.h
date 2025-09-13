/**
 * @file       bsp_rtc.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-19
 * @author     Dai Tran
 *
 * @brief      Header file for RTC BSP layer.
 *
 * @note       This BSP allows RTC initialization, set and read RTC all time data .
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_RTC_H
#define __BSP_RTC_H

/* Includes ----------------------------------------------------------- */
#include "drv_ds1307.h"
/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */


/**
 * @brief Enumeration used to determine if the RTC is initialized with bsp_rtc_init
 */
typedef enum
{
  BSP_RTC_STATUS_ACTIVE,   /**< RTC is active and initialized */
  BSP_RTC_STATUS_DEACTIVE  /**< RTC is inactive or not initialized */
}
bsp_rtc_status_t;

/**
 * @brief Enumeration used to determine if the connection (init, get, set) to RTC is success
 */
typedef enum
{
  BSP_RTC_OPERATION_STATUS_SUCCESS, /**< RTC operation success */
  BSP_RTC_OPERATION_STATUS_FAILED   /**< RTC operation failed */
}
bsp_rtc_operation_status_t;

/**
 * @brief Structure used to identified the RTC used in the project
 * @note This structure stores the information of which I2C is used, timeline information and bsp_rtc_status_t of RTC
 */
typedef struct
{
  i2c_handle          *hi2c;   /**< Pointer to I2C handle used for RTC */
  common_timeline_t   time;    /**< Timeline data structure for RTC time */
  bsp_rtc_status_t    active;  /**< Status of RTC: active or deactive */
}
bsp_rtc_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern bsp_rtc_t rtc1;/**< This variable is used in upper layer */
/* Public function prototypes ----------------------------------------- */
/**
 * @brief Initialize the RTC.
 * @param[inout]   rtc   Pointer to structure store information of RTC used in the project
 *
 * @return
 *  - RTC_OPERATION_SUCCESS
 *  - RTC_OPERATION_FAILED
 */
bsp_rtc_operation_status_t bsp_rtc_init(bsp_rtc_t *rtc);

/**
 * @brief Set time to RTC.
 *
 * @param[inout]   rtc   Pointer to structure store information of RTC used in the project
 * @return
 *  - RTC_OPERATION_SUCCESS
 *  - RTC_OPERATION_FAILED
 */
bsp_rtc_operation_status_t bsp_rtc_set(bsp_rtc_t *rtc);

/**
 * @brief Get time from RTC.
 *
 * @param[inout]   rtc   Pointer to structure store information of RTC used in the project
 *
 * @return
 *    struct with updated time data
 */
common_timeline_t bsp_rtc_get(bsp_rtc_t *rtc);

#endif // __BSP_RTC_H

/* End of file -------------------------------------------------------- */
