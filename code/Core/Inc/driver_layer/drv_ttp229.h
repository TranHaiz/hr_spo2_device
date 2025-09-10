/**
 * @file       drv_ttp229.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-18
 * @author     Dai Tran
 *
 * @brief      TTP229 touch pad driver for abstracting GPIO control.
 *
 * @note       This driver allows setting read mode and determine the key pressed.
 * @attention  This driver allows to read keys of TT229 with 2-wire serial interface
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __DRV_TTP229_H
#define __DRV_TTP229_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Enumerate for two mode of 8 or 16 input keys
 */
typedef enum
{
  DRV_DS1307_MODE_INPUT_8_KEYS  = 8,  /**< 8  input keys mode */
  DRV_DS1307_MODE_INPUT_16_KEYS = 16 /**< 16 input keys mode */
}
drv_input_keys_mode_t;

/**
 * @brief Enumerate for two mode of logic when being active
 */
typedef enum
{
  DRV_DS1307_MODE_ACTIVE_LOW,  /**< active low mode */
  DRV_DS1307_MODE_ACTIVE_HIGH  /**< active high mode */
}
drv_active_logic_mode_t;

/**
 * @brief Structure for I/O pins connected and mode use with TTP229 touch pad.
 */
typedef struct
{
  GPIO_TypeDef *port_scl;                    /**< GPIO port for SCL of TTP229 */
  GPIO_TypeDef *port_sdo;                    /**< GPIO port for SDO of TTP229 */
  uint16_t pin_scl;                          /**< GPIO pin for SCL of TTP229 */
  uint16_t pin_sdo;                          /**< GPIO pin for SDO of TTP229 */
  drv_input_keys_mode_t mode_input_key;      /**< Input key mode of TTP229 */
  drv_active_logic_mode_t mode_active_logic; /**< Active logic mode of TTP229 */
}
drv_ttp229_info_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */
/**
 * @brief Initialize an TTP229 touch pad configuration.
 *
 * @param[inout] ttp                Pointer to the TTP229 struct to be initialized.
 * @param[in]    port_scl           GPIO port for SCL of TTP229.
 * @param[in]    port_sdo           GPIO port for SDO of TTP229.
 * @param[in]    pin                GPIO pin  for SCL of TTP229.
 * @param[in]    pin                GPIO pin  for SDO of TTP229.
 * @param[in]    mode_input_key     Input key mode of TTP229    .
 * @param[in]    mode_active_logic  Active logic mode of TTP229.
 */
void drv_ttp229_init(drv_ttp229_info_t *ttp,
                     GPIO_TypeDef *port_scl,
                     GPIO_TypeDef *port_sdo,
                     uint16_t pin_scl,
                     uint16_t pin_sdo,
                     drv_input_keys_mode_t mode_input_key,
                     drv_active_logic_mode_t mode_active_logic);

/**
 * @brief Read the TTP229 key pressed.
 *
 * @param[inout] ttp Pointer to TTP229 configuration.
 *
 * @return
 *  - 1:  Key 1 is pressed
 *  - 2:  Key 2 is pressed
 *  - ...
 *  - 16: Key 16 is pressed
 */
uint8_t drv_ttp229_read(drv_ttp229_info_t *ttp);

#endif // __DRV_TTP229_H

/* End of file -------------------------------------------------------- */
