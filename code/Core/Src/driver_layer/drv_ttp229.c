/**
 * @file       drv_ttp229.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-18
 * @author     Dai Tran
 *
 * @brief      Source file for TTP229 driver.
 */

/* Includes ------------------------------------------------------------------*/
#include "drv_ttp229.h"

/* Private enumerate/structure ----------------------------------------------*/

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private variables --------------------------------------------------------*/

/* Private function prototypes ----------------------------------------------*/

/* Function definitions -----------------------------------------------------*/
void drv_ttp229_init(drv_ttp229_info_t *ttp,
                     GPIO_TypeDef *port_scl,
                     GPIO_TypeDef *port_sdo,
                     uint16_t pin_scl,
                     uint16_t pin_sdo,
                     drv_input_keys_mode_t mode_input_key,
                     drv_active_logic_mode_t mode_active_logic)
{
  //Initialize TTP229 driver with GPIO pins
  ttp->port_scl          = port_scl;
  ttp->port_sdo          = port_sdo;
  ttp->pin_scl           = pin_scl;
  ttp->pin_sdo           = pin_sdo;
  //Initialize TTP229 driver with mode
  ttp->mode_input_key    = mode_input_key;
  ttp->mode_active_logic = mode_active_logic;
}


uint8_t drv_ttp229_read(drv_ttp229_info_t *ttp)
{
  uint8_t count;
  uint8_t key_state = 0;
  switch (ttp->mode_active_logic)
  {
  // Mode active low
  case DRV_DS1307_MODE_ACTIVE_LOW:
    HAL_GPIO_WritePin(ttp->port_scl, ttp->pin_scl, GPIO_PIN_SET);

    // Scan keys by generating SCL pulses
    for (count = 1; count <= ttp->mode_input_key; count++)
    {
      HAL_GPIO_WritePin(ttp->port_scl, ttp->pin_scl, GPIO_PIN_RESET);

      if (HAL_GPIO_ReadPin(ttp->port_sdo, ttp->pin_sdo) == GPIO_PIN_RESET)
      {
          key_state = count;
      }

      HAL_GPIO_WritePin(ttp->port_scl, ttp->pin_scl, GPIO_PIN_SET);
    }
    break;

  // Mode active high
  case DRV_DS1307_MODE_ACTIVE_HIGH:
    HAL_GPIO_WritePin(ttp->port_scl, ttp->pin_scl, GPIO_PIN_RESET);

    /// Scan keys by generating SCL pulses
    for (count = 1; count <= ttp->mode_input_key; count++)
    {
      HAL_GPIO_WritePin(ttp->port_scl, ttp->pin_scl, GPIO_PIN_SET);

      if (HAL_GPIO_ReadPin(ttp->port_sdo, ttp->pin_sdo) == GPIO_PIN_SET)
      {
          key_state = count;
      }

      HAL_GPIO_WritePin(ttp->port_scl, ttp->pin_scl, GPIO_PIN_RESET);
    }
    break;
  default:
    break;
  }
  return key_state;
}


/* Private definitions ----------------------------------------------- */

/* End of file ---------------------------------------------------------------*/
