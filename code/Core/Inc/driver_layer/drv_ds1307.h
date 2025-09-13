/**
 * @file       drv_ds1307.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-19
 * @author     Dai Tran
 *
 * @brief      DS1307 RTC driver for abstracting I2C control.
 *
 * @note       This driver allows pin connection initialization and data write, read with DS1307.
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __DRV_DS1307_H
#define __DRV_DS1307_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include "common.h"
/* Public defines ----------------------------------------------------- */
#define DS1307_ADDRESS                 (0x68 << 1) /*!< I2C address of DS1307 */
#define DS1307_REG_SECONDS             0x00        /*!< Seconds register */
#define DS1307_REG_MINUTES             0x01        /*!< Minutes register */
#define DS1307_REG_HOURS               0x02        /*!< Hours register */
#define DS1307_REG_DAY                 0x03        /*!< Day-of-week register */
#define DS1307_REG_DATE                0x04        /*!< Date register */
#define DS1307_REG_MONTH               0x05        /*!< Month register */
#define DS1307_REG_YEAR                0x06        /*!< Year register */
#define DS1307_CONNECT_TIMEOUT         1000        /*!< I2C timeout (ms) */
#define DS1307_BASE_YEAR               2000        /*!< Base year offset */

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Alias for STM32 HAL I2C handle
 */
typedef I2C_HandleTypeDef i2c_handle;

/**
 * @brief I2C operation with DS1307 status codes used in BSP layer.
 */
typedef enum
{
  DRV_DS1307_OK,        /**< Operation with DS1307 completed successfully */
  DRV_DS1307_ERROR,     /**< Operation with DS1307 failed due to an error */
  DRV_DS1307_BUSY,      /**< DS1307 is currently busy */
  DRV_DS1307_TIMEOUT,   /**< Operation with DS1307 timed out */
}
drv_ds1307_status_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern I2C_HandleTypeDef hi2c1; /**< Global I2C1 handle used for DS1307 communication */

/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize DS1307 RTC device
 *
 * @param[in] hi2c   Pointer to I2C handle used for DS1307 communication
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_init(i2c_handle *hi2c);

/**
 * @brief  Set year in DS1307
 *
 * @param[in] hi2c   Pointer to I2C handle
 * @param[in] year   Full year (e.g., 2025)
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_year(i2c_handle *hi2c, uint32_t year);

/**
 * @brief  Set month in DS1307
 *
 * @param[in] hi2c   Pointer to I2C handle
 * @param[in] month  Month value [1-12]
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_month(i2c_handle *hi2c, uint8_t month);

/**
 * @brief  Set date in DS1307
 *
 * @param[in] hi2c   Pointer to I2C handle
 * @param[in] date   Day of month [1-31]
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_date(i2c_handle *hi2c, uint8_t date);

/**
 * @brief  Set day of week in DS1307
 *
 * @param[in] hi2c   Pointer to I2C handle
 * @param[in] day    Day of week [1-7]
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_day(i2c_handle *hi2c, uint8_t day);

/**
 * @brief  Set hour in DS1307
 *
 * @param[in] hi2c   Pointer to I2C handle
 * @param[in] hour   Hour value (0-23 in 24h mode, 1-12 in 12h mode)
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_hour(i2c_handle *hi2c, uint32_t hour);

/**
 * @brief  Set minute in DS1307
 *
 * @param[in] hi2c    Pointer to I2C handle
 * @param[in] minute  Minute value [0-59]
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_minute(i2c_handle *hi2c, uint8_t minute);

/**
 * @brief  Set second in DS1307
 *
 * @param[in] hi2c    Pointer to I2C handle
 * @param[in] second  Second value [0-59]
 *
 * @attention  Bit7 (CH) will be cleared to enable oscillator
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_second(i2c_handle *hi2c, uint8_t second);

/**
 * @brief  Set full time and date in DS1307
 *
 * @param[in] hi2c   Pointer to I2C handle
 * @param[in] time   Pointer to time structure storing the time data
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_set_time(i2c_handle *hi2c, common_timeline_t *time);

/**
 * @brief  Get full time and date from DS1307
 *
 * @param[in]  hi2c   Pointer to I2C handle
 * @param[out] time   Pointer to time structure storing the time data
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DRV_DS1307_BUSY
 */
drv_ds1307_status_t drv_ds1307_get_time(i2c_handle *hi2c, common_timeline_t *time);


#endif // __DRV_DS1307_H

/* End of file -------------------------------------------------------- */
