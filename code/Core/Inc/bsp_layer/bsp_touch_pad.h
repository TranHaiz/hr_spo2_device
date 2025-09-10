/**
 * @file       bsp_touch_pad.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-8
 * @author     Dai Tran
 *
 * @brief      This is header files of bsp layer for touch pad, base on TTP229 driver
 * @note       This bsp provide initialization, read and interrupt enable API
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_TOUCH_PAD_H
#define __BSP_TOUCH_PAD_H

/* Includes ----------------------------------------------------------- */
#include "drv_ttp229.h"

/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */

/**
 * @brief Touch pad interrupt enable/disable status
 * @note  This is the second reference "bsp_touch_pad_interrupt_enable" function
 */
typedef enum
{
  BSP_TOUCH_PAD_INTERRUPT_ENABLE,   /**< Enable external interrupt for touch pad */
  BSP_TOUCH_PAD_INTERRUPT_DISABLE   /**< Disable external interrupt for touch pad */
}
bsp_touch_pad_interrupt_status_t;

/**
 * @brief Logical status of touch pad (active or inactive)
 * @note  BSP_TOUCH_PAD_ACTIVE status is set in "bsp_touch_pad_function" function
 *        This status is checked in "bsp_touch_pad_read" function
 */
typedef enum
{
  BSP_TOUCH_PAD_STATUS_ACTIVE,    /**< Touch pad is active (pressed) */
  BSP_TOUCH_PAD_STATUS_DEACTIVE   /**< Touch pad is inactive (released) */
}
bsp_touch_pad_status_t;

/**
 * @brief Operating states of the touch pad
 */
typedef enum
{
  BSP_TOUCH_PAD_STATE_SLEEP,        /**< Touch pad in sleep mode */
  BSP_TOUCH_PAD_STATE_IDLE,         /**< Touch pad in idle state */
  BSP_TOUCH_PAD_STATE_CLICK,        /**< Touch pad is clicked */
  BSP_TOUCH_PAD_STATE_HOLD_RELEASE  /**< Touch pad is holding and wait for release in this state */
}
bsp_touch_pad_state_t;


/**
 * @brief Touch Pad abstraction in BSP layer.
 *
 * @details This struct represents a BSP-level abstraction of the TTP229 touch pad.
 *          It stores driver-specific information (from drv_ttp229), current status/state,
 *          associated EXTI interrupt line, and provides a function pointer for key reading.
 */
typedef struct
{
  drv_ttp229_info_t tp_info;             /*!< Low-level driver info: GPIO ports, pins, modes (from drv_ttp229.h) */
  bsp_touch_pad_status_t tp_status;      /*!< Current logical status of the touch pad (ACTIVE / DEACTIVE) */
  IRQn_Type line_interrupt;              /*!< Associated EXTI interrupt line for the touch pad */
  bsp_touch_pad_state_t tp_state;        /*!< High-level operating state (SLEEP, IDLE, DATA, HOLD_RELEASE) */
  uint8_t (*read)(drv_ttp229_info_t *);  /*!< Function pointer to driver read function (returns pressed key code) */
}
bsp_touch_pad_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern bsp_touch_pad_t tp1; /**< Global BSP touch pad instance (represents touch pad 1) */
/* Private variables -------------------------------------------------- */


/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize all touch pads in BSP layer.
 *
 * @details This function configures and initializes all touch pad instances
 *          with predefined GPIO ports, pins, and operating modes.
 *
 * @attention Must be called once at system startup before using any touch pad API.
 *
 * @return
 *  - 0: Success
 *  - 1: Error
 */
void bsp_touch_pad_init(void);

/**
 * @brief  Read the current key state of a specific touch pad.
 *
 * @param[in] tp   Pointer to touch pad instance (bsp_touch_pad_t) to read from.
 *
 * @attention The touch pad must be initialized before calling this function.
 *
 * @return
 *  -  0:   No key pressed
 *  - >0:   Key number of pressed key (1..16 depending on configuration)
 *  - 0xFF: the touch pad is not initialized (bsp_touch_pad_init is not called before reading)
 */
uint8_t bsp_touch_pad_read(bsp_touch_pad_t *tp);

/**
 * @brief  Enable or disable interrupt for a touch pad.
 *
 * @param[in] tp               Pointer to touch pad instance (bsp_touch_pad_t).
 * @param[in] interrupt_status Desired interrupt status (ENABLE or DISABLE).
 *
 * @attention Make sure EXTI line and NVIC are properly configured in CubeMX
 *            before enabling interrupts via this API.
 */
void bsp_touch_pad_interrupt_enable(bsp_touch_pad_t *tp,
                                    bsp_touch_pad_interrupt_status_t interrupt_status);

#endif //__BSP_TOUCH_PAD_H

/* End of file ------------------------------------------------------- */
