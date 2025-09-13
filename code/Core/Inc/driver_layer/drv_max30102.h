/**
 * @file       drv_max30102.h
 * @copyright  Copyright (C) 2025
 * @license    Fiot License
 * @version    1.0.0
 * @date       2025-08-25
 * @author     Han
 *
 * @brief      Driver header for MAX30102 pulse oximeter and heart rate sensor
 * @note       Abstracts I2C access for sensor configuration and data
 * acquisition
 */

#ifndef DRV_MAX30102_H
#define DRV_MAX30102_H

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include <stdint.h>

/* Exported defines ----------------------------------------------------------*/
#define MAX30102_I2C_ADDRESS (0x57 << 1) /**< I2C address of MAX30102 */
#define MAX30102_CONNECT_TIMEOUT 1000    /**< I2C timeout in milliseconds */

/* MAX30102 register map */
#define MAX30102_REG_INTR_STATUS_1 0x00 /**< Interrupt status 1 */
#define MAX30102_REG_INTR_STATUS_2 0x01 /**< Interrupt status 2 */
#define MAX30102_REG_INTR_ENABLE_1 0x02 /**< Interrupt enable 1 */
#define MAX30102_REG_INTR_ENABLE_2 0x03 /**< Interrupt enable 2 */
#define MAX30102_REG_FIFO_WR_PTR 0x04   /**< FIFO write pointer */
#define MAX30102_REG_OVF_COUNTER 0x05   /**< FIFO overflow counter */
#define MAX30102_REG_FIFO_RD_PTR 0x06   /**< FIFO read pointer */
#define MAX30102_REG_FIFO_DATA 0x07     /**< FIFO data register */
#define MAX30102_REG_FIFO_CONFIG 0x08   /**< FIFO configuration */
#define MAX30102_REG_MODE_CONFIG 0x09   /**< Mode configuration */
#define MAX30102_REG_SPO2_CONFIG 0x0A   /**< SpO2 configuration */
#define MAX30102_REG_LED1_PA 0x0C       /**< LED1 (IR) pulse amplitude */
#define MAX30102_REG_LED2_PA 0x0D       /**< LED2 (Red) pulse amplitude */
#define MAX30102_REG_PART_ID 0xFF       /**< Part ID */

/* Exported types ------------------------------------------------------------*/
/**
 * @brief Driver status for MAX30102 operations
 */
typedef enum {
  DRV_MAX30102_OK = 0,     /**< Operation successful */
  DRV_MAX30102_ERROR = 1,  /**< Generic error */
  DRV_MAX30102_BUSY = 2,   /**< Device or bus busy */
  DRV_MAX30102_TIMEOUT = 3 /**< Communication timeout */
} drv_max30102_status_t;

/**
 * @brief MAX30102 raw data structure
 */
typedef struct {
  uint32_t ir;  /**< Infrared ADC value */
  uint32_t red; /**< Red LED ADC value */
} drv_max30102_sample_t;

/* Exported functions --------------------------------------------------------*/
/**
 * @brief Initialize MAX30102 sensor
 * @param hi2c Pointer to I2C handle
 * @return Driver status
 */
drv_max30102_status_t drv_max30102_init(I2C_HandleTypeDef *hi2c);

/**
 * @brief Reset FIFO pointers
 * @param hi2c Pointer to I2C handle
 * @return Driver status
 */
drv_max30102_status_t drv_max30102_reset_fifo(I2C_HandleTypeDef *hi2c);

/**
 * @brief Read one sample (IR + Red) from FIFO
 * @param hi2c   Pointer to I2C handle
 * @param sample Pointer to sample structure for storing results
 * @return Driver status
 */
drv_max30102_status_t drv_max30102_read_sample(I2C_HandleTypeDef *hi2c,
                                               drv_max30102_sample_t *sample);

#endif /* DRV_MAX30102_H */
