/**
 * @file       drv_max30102.c
 * @copyright  Copyright (C) 2025
 * @license    Fiot License
 * @version    1.0.0
 * @date       2025-08-25
 * @author     Han
 *
 * @brief      Low-level driver for MAX30102 pulse oximeter and heart rate
 * sensor
 * @note       Provides I2C-based register access and data acquisition
 */

/* Includes ------------------------------------------------------------------*/
#include "drv_max30102.h"
#include <string.h>

/* Private function prototypes -----------------------------------------------*/
static drv_max30102_status_t max30102_i2c_write(I2C_HandleTypeDef *hi2c,
                                                uint8_t reg, uint8_t *data,
                                                uint8_t len);
static drv_max30102_status_t max30102_i2c_read(I2C_HandleTypeDef *hi2c,
                                               uint8_t reg, uint8_t *data,
                                               uint8_t len);

/* Public functions ----------------------------------------------------------*/
drv_max30102_status_t drv_max30102_init(I2C_HandleTypeDef *hi2c) {
  if (!hi2c)
    return DRV_MAX30102_ERROR;

  uint8_t data;

  /* Reset device */
  data = 0x40; /* Mode config: Reset */
  if (max30102_i2c_write(hi2c, MAX30102_REG_MODE_CONFIG, &data, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }
  HAL_Delay(100); /* Wait for reset completion */

  /* Enable interrupt for new FIFO data ready */
  data = 0x40; /* A_FULL_EN */
  if (max30102_i2c_write(hi2c, MAX30102_REG_INTR_ENABLE_1, &data, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }

  /* FIFO configuration: sample avg = 4, rollover enabled */
  data = 0x0F; /* SMP_AVE = 4, FIFO_ROLLOVER_EN */
  if (max30102_i2c_write(hi2c, MAX30102_REG_FIFO_CONFIG, &data, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }

  /* SpO2 configuration: ADC range=4096nA, 100Hz, pulse width=411us */
  data = 0x27; /* ADC_RGE=3, SR=100Hz, PW=411us */
  if (max30102_i2c_write(hi2c, MAX30102_REG_SPO2_CONFIG, &data, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }

  /* LED current: ~25mA for IR and Red */
  data = 0x3F; /* PA=~25mA */
  if (max30102_i2c_write(hi2c, MAX30102_REG_LED1_PA, &data, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }
  if (max30102_i2c_write(hi2c, MAX30102_REG_LED2_PA, &data, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }

  /* Set mode: SpO2 (IR + Red) */
  data = 0x03; /* MODE=SpO2 */
  if (max30102_i2c_write(hi2c, MAX30102_REG_MODE_CONFIG, &data, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }

  /* Reset FIFO */
  return drv_max30102_reset_fifo(hi2c);
}

drv_max30102_status_t drv_max30102_reset_fifo(I2C_HandleTypeDef *hi2c) {
  if (!hi2c)
    return DRV_MAX30102_ERROR;

  uint8_t zero = 0x00;
  if (max30102_i2c_write(hi2c, MAX30102_REG_FIFO_WR_PTR, &zero, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }
  if (max30102_i2c_write(hi2c, MAX30102_REG_OVF_COUNTER, &zero, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }
  if (max30102_i2c_write(hi2c, MAX30102_REG_FIFO_RD_PTR, &zero, 1) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }
  return DRV_MAX30102_OK;
}

drv_max30102_status_t drv_max30102_read_sample(I2C_HandleTypeDef *hi2c,
                                               drv_max30102_sample_t *sample) {
  if (!hi2c || !sample)
    return DRV_MAX30102_ERROR;

  uint8_t raw[6];
  if (max30102_i2c_read(hi2c, MAX30102_REG_FIFO_DATA, raw, 6) !=
      DRV_MAX30102_OK) {
    return DRV_MAX30102_ERROR;
  }

  /* Extract 18-bit IR and Red samples */
  sample->ir =
      ((uint32_t)(raw[0] & 0x03) << 16) | ((uint32_t)raw[1] << 8) | raw[2];
  sample->red =
      ((uint32_t)(raw[3] & 0x03) << 16) | ((uint32_t)raw[4] << 8) | raw[5];

  return DRV_MAX30102_OK;
}

/* Private functions ---------------------------------------------------------*/
static drv_max30102_status_t max30102_i2c_write(I2C_HandleTypeDef *hi2c,
                                                uint8_t reg, uint8_t *data,
                                                uint8_t len) {
  if (!hi2c || !data || len == 0)
    return DRV_MAX30102_ERROR;

  uint8_t buf[8]; /* Max len is small, so stack allocation is safe */
  buf[0] = reg;
  for (uint8_t i = 0; i < len; i++) {
    buf[i + 1] = data[i];
  }

  HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(
      hi2c, MAX30102_I2C_ADDRESS, buf, len + 1, MAX30102_CONNECT_TIMEOUT);

  switch (status) {
  case HAL_OK:
    return DRV_MAX30102_OK;
  case HAL_BUSY:
    return DRV_MAX30102_BUSY;
  case HAL_TIMEOUT:
    return DRV_MAX30102_TIMEOUT;
  default:
    return DRV_MAX30102_ERROR;
  }
}

static drv_max30102_status_t max30102_i2c_read(I2C_HandleTypeDef *hi2c,
                                               uint8_t reg, uint8_t *data,
                                               uint8_t len) {
  if (!hi2c || !data || len == 0)
    return DRV_MAX30102_ERROR;

  HAL_StatusTypeDef status =
      HAL_I2C_Mem_Read(hi2c, MAX30102_I2C_ADDRESS, reg, I2C_MEMADD_SIZE_8BIT,
                       data, len, MAX30102_CONNECT_TIMEOUT);

  switch (status) {
  case HAL_OK:
    return DRV_MAX30102_OK;
  case HAL_BUSY:
    return DRV_MAX30102_BUSY;
  case HAL_TIMEOUT:
    return DRV_MAX30102_TIMEOUT;
  default:
    return DRV_MAX30102_ERROR;
  }
}

/* End of file ---------------------------------------------------------------*/
