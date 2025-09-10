/**
 * @file       bsp_timer.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-8
 * @author     Dai Tran
 *
 * @brief      This is bsp layer for timer, base on HAL timer
 *
 */

/* Includes ----------------------------------------------------------- */
#include "bsp_timer.h"
/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */
extern TIM_HandleTypeDef htim3; /**< Global handle for Timer 4 peripheral */

bsp_timer_t bsp_timer =
{
  .htim = &htim3,       /*!< Pointer to TIM3 handle instance */
  .tim_irq = TIM3_IRQn, /*!< Corresponding IRQ number for TIM3 */
};

/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */

/* Function definitions ----------------------------------------------- */
void bsp_timer_init(bsp_timer_t *bsp_timer, bsp_timer_callback_t tim_cb, uint8_t second)
{
  bsp_timer->tim_cb = tim_cb;           /*!< Assign user callback function */
  bsp_timer->second_threshold = second; /*!< Set threshold (in seconds) before triggering callback function */
}



void bsp_timer_start_it(bsp_timer_t *bsp_timer)
{
  HAL_TIM_Base_Start_IT(bsp_timer->htim);
}

void bsp_timer_stop_it(bsp_timer_t *bsp_timer)
{
  HAL_TIM_Base_Stop_IT(bsp_timer->htim);
}

void bsp_timer_start(bsp_timer_t *bsp_timer)
{
  HAL_TIM_Base_Start(bsp_timer->htim);
}

uint16_t bsp_timer_get_counter(bsp_timer_t *bsp_timer)
{
  return __HAL_TIM_GET_COUNTER(bsp_timer->htim);
}

void bsp_timer_reset(bsp_timer_t *bsp_timer)
{
  __HAL_TIM_SET_COUNTER(bsp_timer->htim, 0);
}

void bsp_timer_stop(bsp_timer_t *bsp_timer)
{
  HAL_TIM_Base_Stop(bsp_timer->htim);
}

void bsp_timer_delay(uint32_t miliseconds)
{
  HAL_Delay(miliseconds);
}

/**
 * @brief  Period elapsed callback for TIM base interrupt.
 *
 * This function is automatically called by the HAL layer whenever
 * the specified timer (linked to bsp_timer) generates an update event.
 * It increments the internal tick counter and triggers the user-defined
 * callback once the configured threshold is reached.
 *
 * @param[in]     htim  Pointer to the timer handle that triggered the interrupt.
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  // Check if the interrupt source is the bsp_timer instance
  if (htim == bsp_timer.htim)
  {
    // Increment software second tick counter
    bsp_timer.second_tick++;

    // If threshold reached, trigger user callback and reset counter
    if (bsp_timer.second_tick >= bsp_timer.second_threshold)
    {
      bsp_timer.tim_cb();        // Call upper-layer callback
      bsp_timer.second_tick = 0; // Reset tick counter
    }
  }
}
/* Private definitions ----------------------------------------------- */

/* End of file ------------------------------------------------------- */
