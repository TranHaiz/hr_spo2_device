
/**
 * @file       bsp_hr_spo2.h
 * @copyright  Copyright (C) 2025
 * @license    Fiot License
 * @version    1.0.0
 * @date       2025-08-25
 * @author     Han
 *
 * @brief      Header file for MAX30102 BSP layer
 * @details    Supports initialization, finger detection, and heart rate/SpO2
 * calculation for the MAX30102 sensor.
 */

#ifndef BSP_HR_SPO2_H
#define BSP_HR_SPO2_H

/* Includes ------------------------------------------------------------------*/
#include "drv_max30102.h"
#include "common.h"
#include <stdint.h>

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    BSP_HR_SPO2_MEASURE_PENDING,  // Measurement not ready yet (still collecting samples)
    BSP_HR_SPO2_MEASURE_SUCCESS   // Measurement complete and valid data available
}
bsp_hr_spo2_measure_state_t;

/**
 * @brief      BSP operation status
 */
typedef enum 
{
  BSP_HR_SPO2_OPERATION_SUCCESS = 0, /**< Operation successful */
  BSP_HR_SPO2_OPERATION_FAILED = 1   /**< Operation failed */
} 
bsp_hr_spo2_operation_status_t;

/**
 * @brief      Finger detection status
 */
typedef enum 
{
  BSP_HR_SPO2_NO_FINGER = 0,      /**< No finger detected */
  BSP_HR_SPO2_FINGER_DETECTED = 1 /**< Finger detected */
} 
bsp_hr_spo2_finger_status_t;

/**
 * @brief      BSP activation state
 */
typedef enum 
{
  BSP_HR_SPO2_DEACTIVE = 0, /**< BSP is inactive */
  BSP_HR_SPO2_ACTIVE = 1    /**< BSP is active */
} 
bsp_hr_spo2_active_state_t;

/**
 * @brief      Sample readiness state
 */
typedef enum 
{
  SAMPLE_NOT_READY = 0, /**< Not enough samples for processing */
  SAMPLE_READY = 1      /**< Sufficient samples for processing */
} 
bsp_hr_spo2_sample_state_t;

/**
 * @brief      Data structure for heart rate and SpO2
 */
typedef struct 
{
  uint16_t hr_val;  /**< Heart rate in BPM */
  uint8_t spo2_val; /**< Blood oxygen saturation in percentage */
} 
bsp_hr_spo2_data_t;

/**
 * @brief      BSP device structure
 */
typedef struct 
{
  I2C_HandleTypeDef *hi2c; /**< I2C handle for MAX30102 communication */
  bsp_hr_spo2_active_state_t active; /**< BSP activation state */
  drv_max30102_sample_t sample;      /**< Latest sensor sample */
  bsp_hr_spo2_data_t data;           /**< Latest HR and SpO2 results */
} 
bsp_hr_spo2_t;

/* Exported variables --------------------------------------------------------*/
extern bsp_hr_spo2_t hr_spo2_sen_1; /**< First sensor instance */

/* Exported functions --------------------------------------------------------*/
bsp_hr_spo2_measure_state_t bsp_hr_spo2_measure(bsp_hr_spo2_t *dev);


/**
 * @brief      Initialize MAX30102 sensor and BSP layer
 * @param dev  BSP device instance
 * @return     Operation status
 */
bsp_hr_spo2_operation_status_t bsp_hr_spo2_init(bsp_hr_spo2_t *dev);

/**
 * @brief      Detect finger presence
 * @param dev  BSP device instance
 * @return     Finger detection status
 */
bsp_hr_spo2_finger_status_t bsp_hr_spo2_detect_finger(bsp_hr_spo2_t *dev);

/**
 * @brief      Calculate heart rate and SpO2
 * @param dev  BSP device instance
 * @return     Operation status
 */
bsp_hr_spo2_operation_status_t bsp_hr_spo2_calculate(bsp_hr_spo2_t *dev);

/**
 * @brief      Get current heart rate and SpO2 values
 * @param dev  BSP device instance
 * @return     Data structure containing HR and SpO2
 */
common_patient_data_t bsp_hr_spo2_get_value(void);
//bsp_hr_spo2_data_t bsp_hr_spo2_get_value(bsp_hr_spo2_t *dev);

/**
 * @brief      Check if enough samples are ready for processing
 * @return     Sample readiness state
 */
bsp_hr_spo2_sample_state_t sample_ready(void);
#endif /* BSP_HR_SPO2_H */
