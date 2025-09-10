/**
 * @file       bsp_timer.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-8
 * @author     Dai Tran
 *
 * @brief      This is bsp layer for timer, base on HAL timer
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_TIMER_H
#define __BSP_TIMER_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include <stdbool.h>
/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Alias for STM32 HAL Timer handle
 */
typedef TIM_HandleTypeDef timer_handle;

/**
 * @brief Function pointer used to callback
 */
typedef void (*bsp_timer_callback_t)(void);

/**
 * @brief Timer abstraction for BSP layer
 *
 * This structure defines a timer instance managed by the BSP.
 *
 */
typedef struct
{
  timer_handle *htim;          /*!< Struct used to choose which timer is used*/
  IRQn_Type tim_irq;           /*!< Timer interrupt number */
  bsp_timer_callback_t tim_cb; /*!< system service callback for timer event */
  uint8_t second_tick;         /*!< Current second counter */
  uint8_t second_threshold;    /*!< Threshold to generate timeout event */
}
bsp_timer_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern bsp_timer_t bsp_timer; /*!< Public structure of timer used in system service*/
/* Private variables -------------------------------------------------- */


/* Public function prototypes ----------------------------------------- */

/**
 * @brief  Initialize the BSP timer with callback and threshold
 *
 * @param[in]     bsp_timer   Pointer to BSP timer instance
 * @param[in]     tim_cb      Callback function to be called on timeout
 * @param[in]     second      Threshold in seconds before timeout
 *
 * @attention  Must be called before starting the timer. NVIC priority is also set here.
 */
void bsp_timer_init(bsp_timer_t *bsp_timer, bsp_timer_callback_t tim_cb, uint8_t second);

/**
 * @brief  Start the BSP timer in interrupt mode
 *
 * @param[in]     bsp_timer   Pointer to BSP timer instance
 *
 * @attention  Timer interrupt must be properly configured in CubeMX/HAL.
 *
 */
void bsp_timer_start_it(bsp_timer_t *bsp_timer);

/**
 * @brief  Stop the BSP timer in interrupt mode
 *
 * @param[in]     bsp_timer   Pointer to BSP timer instance
 *
 * @attention  This disables timer interrupts but does not reset the counter.
 *
 */
void bsp_timer_stop_it(bsp_timer_t *bsp_timer);

/**
 * @brief  Start the BSP timer in polling mode
 *
 * @param[in]     bsp_timer   Pointer to BSP timer instance
 *
 * @attention  Use this when interrupts are not required.
 *
 */
void bsp_timer_start(bsp_timer_t *bsp_timer);

/**
 * @brief  Get the current counter value of the BSP timer
 *
 * @param[in]     bsp_timer   Pointer to BSP timer instance
 *
 * @return
 *  - Current timer counter value
 */
uint16_t bsp_timer_get_counter(bsp_timer_t *bsp_timer);

/**
 * @brief  Reset the BSP timer counter to 0
 *
 * @param[inout]  bsp_timer   Pointer to BSP timer instance
 *
 * @attention  Only resets counter, does not stop timer operation.
 *
 */
void bsp_timer_reset(bsp_timer_t *bsp_timer);

/**
 * @brief  Stop the BSP timer in polling mode
 *
 * @param[in]     bsp_timer   Pointer to BSP timer instance
 *
 * @attention  This stops the timer without affecting counter value.
 *
 */
void bsp_timer_stop(bsp_timer_t *bsp_timer);


/**
 * @brief Delay function for BSP layer.
 *
 * @param miliseconds Number of milliseconds to delay.
 */
void bsp_timer_delay(uint32_t miliseconds);

#endif //__BSP_TIMER_H

/* End of file ------------------------------------------------------- */
