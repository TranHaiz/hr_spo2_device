/**
 * @file       drv_buzzer.c
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-10
 * @author     Hai Tran
 * @author     Dai Tran
 * @author     Thanh Le
 * @author     Han Pham
 *
 *
 * @brief      C source file of driver layer for MH-FMD passive buzzer
 *
 * @note       None
 * @example    example_file_1.c
 *             Example_1 descriptionn
 */

/* Includes ----------------------------------------------------------- */
#include "drv_buzzer.h"

/* Private defines ---------------------------------------------------- */
//#define PRIVATE_DEFINE_1  (0) /*!< Description of PRIVATE_DEFINE_1 */
//#define PRIVATE_DEFINE_2  (0) /*!< Description of PRIVATE_DEFINE_2 */

/* Private enumerate/structure ---------------------------------------- */
/**
 * @brief <enum descriptiton>
 */


/**
 * @brief <structure descriptiton>
 */

/* Private macros ----------------------------------------------------- */
/**
 * @brief  <macro description>
 *
 * @param[in]     <param_name>  <param_despcription>
 * @param[out]    <param_name>  <param_despcription>
 * @param[inout]  <param_name>  <param_despcription>
 *
 * @attention  <API attention note>
 *
 * @return
 *  - 0: Success
 *  - 1: Error
 */
//#define PRIVATE_MACRO(a)  do_something_with(a)

/* Public variables --------------------------------------------------- */
//int g_var_1;
//int g_var_2;

/* Private variables -------------------------------------------------- */
//static int var_1; /**< Description of private variable var_1 */
//static int var_2; /**< Description of private variable var_2 */
/* Private function prototypes ---------------------------------------- */
/**
 * @brief  <function description>
 *
 * @param[in]     <param_name>  <param_despcription>
 * @param[out]    <param_name>  <param_despcription>
 * @param[inout]  <param_name>  <param_despcription>
 *
 * @attention  <API attention note>
 *
 * @return
 *  - 0: Success
 *  - 1: Error
 */
//static void private_function(void);
/* Function definitions ----------------------------------------------- */
//void drv_buzzer_init(void)
//{
//    __HAL_TIM_SET_PRESCALER(&htim2, 83);
//    __HAL_TIM_SET_AUTORELOAD(&htim2, 999);
//    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
//    current_volume = 0;
//}
//
//void drv_buzzer_on(uint8_t volume)
//{
//		current_volume = volume;
//    uint32_t arr = __HAL_TIM_GET_AUTORELOAD(&htim2);
//    uint32_t compare = (arr * volume) / 100;
//    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, compare);
//    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
//}
//
//void drv_buzzer_off(void)
//{
//    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
//    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
//}
//
//void drv_buzzer_set_frequency(uint32_t freq_hz)
//{
//    uint32_t timer_clk = HAL_RCC_GetPCLK1Freq();
//    uint32_t prescaler = 83 + 1;
//    uint32_t arr = (timer_clk / (prescaler * freq_hz)) - 1;
//    __HAL_TIM_SET_AUTORELOAD(&htim2, arr);
//}
//
//void drv_buzzer_set_volume(uint8_t volume)
//{
//    current_volume = volume;
//
//    // If buzzer is currently ON, apply immediately
//    if (__HAL_TIM_IS_TIM_COUNTING_DOWN(&htim2))
//    {
//        uint32_t arr = __HAL_TIM_GET_AUTORELOAD(&htim2);
//        uint32_t compare = (arr * current_volume) / 100;
//        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, compare);
//    }
//}

void drv_buzzer_init(tim_handle *htim, uint32_t channel, uint32_t frequency)
{
	if (htim == NULL || frequency == 0)
	{
		return;
	}

	uint32_t timer_clock = HAL_RCC_GetPCLK1Freq();  // Assumes APB1 clock for TIM2..7
	uint32_t prescaler = htim->Init.Prescaler + 1;
	uint32_t tim_clk = timer_clock / prescaler;

	uint32_t period = tim_clk / frequency;   // ARR = period
	__HAL_TIM_SET_AUTORELOAD(htim, period - 1);

	// Start PWM with 0% duty cycle (silent)
	__HAL_TIM_SET_COMPARE(htim, channel, 0);
	HAL_TIM_PWM_Start(htim, channel);
}

/**
 * @brief Turn buzzer ON with given volume
 * @param htim      Timer handle
 * @param channel   PWM channel
 * @param volume    Duty cycle percentage (0–100)
 */
void drv_buzzer_on(tim_handle *htim, uint32_t channel, uint8_t volume)
{
  if (htim == NULL || volume > 100)
  {
    return;
  }

  uint32_t arr = __HAL_TIM_GET_AUTORELOAD(htim);
  uint32_t compare = (arr * volume) / 100;

  __HAL_TIM_SET_COMPARE(htim, channel, compare);
  HAL_TIM_PWM_Start(htim, channel);
}

/**
 * @brief Turn buzzer OFF (0% duty cycle)
 * @param htim      Timer handle
 * @param channel   PWM channel
 */
void drv_buzzer_off(tim_handle *htim, uint32_t channel)
{
  if (htim == NULL)
  {
    return;
  }
  __HAL_TIM_SET_COMPARE(htim, channel, 0);
  //HAL_TIM_PWM_Stop(htim, channel);
}
/* Private definitions ----------------------------------------------- */

/* End of file -------------------------------------------------------- */
