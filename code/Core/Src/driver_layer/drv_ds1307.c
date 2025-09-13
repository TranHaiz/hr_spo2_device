/**
 * @file       drv_ds1307.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-19
 * @author     Dai Tran
 *
 * @brief      Source file for RTC DS1307 driver.
 */

/* Includes ------------------------------------------------------------------*/
#include "drv_ds1307.h"

/* Private enumerate/structure -----------------------------------------------*/

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
/**
 * @brief  Convert BCD to decimal
 *
 * @param[in] val  BCD value
 * @return Decimal value
 */
static uint8_t bcd_to_dec(uint8_t val);

/**
 * @brief  Convert decimal to BCD
 *
 * @param[in] val  Decimal value
 * @return BCD value
 */
static uint8_t dec_to_bcd(uint8_t val);

/**
 * @brief  Write data to DS1307 via I2C
 *
 * @param[in] hi2c   Pointer to I2C handle
 * @param[in] reg    Register address
 * @param[in] data   Pointer to data buffer
 * @param[in] len    Number of data bytes to write
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DS1307_BUSY
 */
static drv_ds1307_status_t ds1307_i2c_write(i2c_handle *hi2c,
                                            uint8_t reg,
                                            uint8_t *data,
                                            uint8_t len);

/**
 * @brief  Read data from DS1307 via I2C
 *
 * @param[in]  hi2c   Pointer to I2C handle
 * @param[in]  reg    Register address
 * @param[out] data   Pointer to buffer to store data
 * @param[in]  len    Number of data bytes to read
 *
 * @return
 *  - DS1307_OK: Success
 *  - DS1307_ERROR: Error
 *  - DS1307_BUSY
 */
static drv_ds1307_status_t ds1307_i2c_read(i2c_handle *hi2c,
                                           uint8_t reg,
                                           uint8_t *data,
                                           uint8_t len);

/* Function definitions ------------------------------------------------------*/
drv_ds1307_status_t drv_ds1307_init(i2c_handle *hi2c)
{
  drv_ds1307_status_t drv_ds1307_status;
  uint8_t sec, hour;

  // Read seconds register
  drv_ds1307_status = ds1307_i2c_read(hi2c, DS1307_REG_SECONDS, &sec, 1);
  if (drv_ds1307_status != DRV_DS1307_OK)
  {
    return drv_ds1307_status;
  }
  sec &= 0x7F; // Clear CH bit (bit7) to enable oscillator

  // Read hours register
  ds1307_i2c_read(hi2c, DS1307_REG_HOURS, &hour, 1);
  if (drv_ds1307_status != DRV_DS1307_OK)
  {
    return drv_ds1307_status;
  }
  hour &= 0x3F; // Force 24-hour mode (clear bit6)

  // Write back seconds register (with CH cleared)
  ds1307_i2c_write(hi2c, DS1307_REG_SECONDS, &sec, 1);
  if (drv_ds1307_status != DRV_DS1307_OK)
  {
    return drv_ds1307_status;
  }

  // Write back hours register (with 24h mode)
  ds1307_i2c_write(hi2c, DS1307_REG_HOURS, &hour, 1);
  if (drv_ds1307_status != DRV_DS1307_OK)
  {
    return drv_ds1307_status;
  }

  // Initialization successful
  return DRV_DS1307_OK;
}

drv_ds1307_status_t drv_ds1307_set_year(i2c_handle *hi2c, uint32_t year)
{
  uint8_t data = year % 100;

  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_YEAR,
                                                           &data,
                                                           1);

  return drv_ds1307_status;
}
drv_ds1307_status_t drv_ds1307_set_month(i2c_handle *hi2c, uint8_t month)
{
  uint8_t data = month;
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_MONTH,
                                                           &data,
                                                           1);

  return drv_ds1307_status;
}
drv_ds1307_status_t drv_ds1307_set_date(i2c_handle *hi2c, uint8_t date)
{
  uint8_t data = date;
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_DATE,
                                                           &data,
                                                           1);

  return drv_ds1307_status;
}
drv_ds1307_status_t drv_ds1307_set_day(i2c_handle *hi2c, uint8_t day)
{
  uint8_t data = day;
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_DAY,
                                                           &data,
                                                           1);

  return drv_ds1307_status;
}
drv_ds1307_status_t drv_ds1307_set_hour(i2c_handle *hi2c, uint32_t hour)
{
  uint8_t data = hour;
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_HOURS,
                                                           &data,
                                                           1);

  return drv_ds1307_status;
}

drv_ds1307_status_t drv_ds1307_set_minute(i2c_handle *hi2c, uint8_t minute)
{
  uint8_t data = minute;
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_MINUTES,
                                                           &data,
                                                           1);

  return drv_ds1307_status;
}

drv_ds1307_status_t drv_ds1307_set_second(i2c_handle *hi2c, uint8_t second)
{
  uint8_t data = second;
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_SECONDS,
                                                           &data,
                                                           1);

  return drv_ds1307_status;
}

drv_ds1307_status_t drv_ds1307_set_time(i2c_handle *hi2c, common_timeline_t *time)
{
  uint8_t data[7];

  // Pack time data into buffer (DS1307 register order)
  data[0] = time->second & 0x7F; // Seconds, clear CH bit
  data[1] = time->minute;        // Minutes
  data[2] = time->hour;          // Hours (24h mode assumed)
  data[3] = time->day;           // Day of week (1=Sunday)
  data[4] = time->date;          // Date
  data[5] = time->month;         // Month
  data[6] = time->year % 100;    // Year (last two digits)

  // Write all time registers in one I2C transaction
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_write(hi2c,
                                                           DS1307_REG_SECONDS,
                                                           data,
                                                           7);

  // Return status from low-level I2C write
  return drv_ds1307_status;
}

drv_ds1307_status_t drv_ds1307_get_time(i2c_handle *hi2c, common_timeline_t *time)
{
  uint8_t data[7];

  // Read all time registers (7 bytes)
  drv_ds1307_status_t drv_ds1307_status = ds1307_i2c_read(hi2c,
                                                          DS1307_REG_SECONDS,
                                                          data,
                                                          7);

  if (drv_ds1307_status == DRV_DS1307_OK)
  {
    // Unpack raw register data into time struct
    time->second = data[0] & 0x7F; // Mask CH bit
    time->minute = data[1];
    time->hour   = data[2];
    time->day    = data[3];
    time->date   = data[4];
    time->month  = data[5];
    time->year   = data[6] + DS1307_BASE_YEAR; // Add century base (e.g. 2000)

    return DRV_DS1307_OK; // Read success
  }
  else
  {
    return drv_ds1307_status; // Propagate error
  }
}

/* Private definitions ------------------------------------------------------ */
static uint8_t bcd_to_dec(uint8_t val)
{
  // Convert BCD value to decimal
  return ((val >> 4) * 10) + (val & 0x0F);
}

static uint8_t dec_to_bcd(uint8_t val)
{
  // Convert decimal value to BCD
  return ((val / 10) << 4) | (val % 10);
}

static drv_ds1307_status_t ds1307_i2c_write(i2c_handle *hi2c,
                                            uint8_t reg,
                                            uint8_t *data,
                                            uint8_t len)
{
  uint8_t buf[len + 1];

  buf[0] = reg; // First byte = register address
  for (uint8_t i = 0; i < len; i++)
  {
    buf[i + 1] = dec_to_bcd(data[i]); // Convert each value to BCD and store
  }

  // Transmit register + data over I2C
  HAL_StatusTypeDef ds1307_status = HAL_I2C_Master_Transmit(hi2c,
                                                            DS1307_ADDRESS,
                                                            buf,
                                                            len + 1,
                                                            DS1307_CONNECT_TIMEOUT);

  // Map HAL status to driver status
  switch (ds1307_status)
  {
  case HAL_OK:
    return DRV_DS1307_OK;
  case HAL_ERROR:
    return DRV_DS1307_ERROR;
  case HAL_BUSY:
    return DRV_DS1307_BUSY;
  default:
    return DRV_DS1307_ERROR;
  }
}

static drv_ds1307_status_t ds1307_i2c_read(i2c_handle *hi2c,
                                           uint8_t reg,
                                           uint8_t *data,
                                           uint8_t len)
{
  // Read bytes starting at register address
  HAL_StatusTypeDef ds1307_status = HAL_I2C_Mem_Read(hi2c, DS1307_ADDRESS,
                                                     reg,
                                                     I2C_MEMADD_SIZE_8BIT,
                                                     data,
                                                     len,
                                                     DS1307_CONNECT_TIMEOUT);

  switch (ds1307_status)
  {
  case HAL_OK:
    // Convert each BCD value to decimal after read
    for (uint8_t i = 0; i < len; i++)
    {
      data[i] = bcd_to_dec(data[i]);
    }
    return DRV_DS1307_OK;
  case HAL_ERROR:
    return DRV_DS1307_ERROR;
  case HAL_BUSY:
    return DRV_DS1307_BUSY;
  default:
    return DRV_DS1307_ERROR;
  }
}
/* End of file ---------------------------------------------------------------*/
