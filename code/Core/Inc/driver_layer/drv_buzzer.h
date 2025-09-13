/**
 * @file       drv_buzzer.h
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-10
 * @author     Hai Tran
 * @author     Dai Tran
 * @author     Thanh Le
 * @author     Han Pham
 *
 *
 * @brief      C header file of driver layer for MH-FMD passive buzzer
 *
 * @note       None
 * @example    example_file_1.c
 *             Example_1 description
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __DRV_BUZZER_H
#define __DRV_BUZZER_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include <stdint.h>

/* Public defines ----------------------------------------------------- */


/* Public enumerate/structure ----------------------------------------- */
typedef TIM_HandleTypeDef tim_handle;
/**
 * @brief <enum descriptiton>
 */

/**
 * @brief <structure descriptiton>
 */
/* Public macros ------------------------------------------------------ */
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
// #define PUBLIC_MACRO(a)  do_something_with(a)

/* Public variables --------------------------------------------------- */
extern TIM_HandleTypeDef htim2;

/* Public function prototypes ----------------------------------------- */
///**
// * @name    drv_buzzer_init
// * @brief   Initialize buzzer
// *
// * @param[in]     None
// *
// * @attention  Must be called before anything else
// * 						 The initial frequency is set to 1 kHz by calling buzzer_init
// *
// * @return
// *  - None
// */
//void drv_buzzer_init(void);
//
///**
// * @name   drv_buzzer_on
// * @brief  Turn on buzzer with desired volume
// *
// * @param[in]     volume   The amplitude value of the wave
// * @attention  None
// *
// * @return
// *  - None
// */
//void drv_buzzer_on(uint8_t volume);
//
// /**
//  * @name   drv_buzzer_off
//  * @brief  Turn off buzzer
//  *
//  * @param[in]     None
//  *
//  * @attention  None
//  *
//  * @return
//  *  - None
//  */
//void drv_buzzer_off(void);
//
// /**
//  * @name   drv_buzzer_set_frequency
//  * @brief  Set the desired frequency of buzzer
//  *
//  * @param[in]     frequency_hz   The pitch value of the wave
//  *
//  * @attention  The frequency is calculated in Hertz (Hz)
//  *
//  * @return
//  *  - None
//  */
//void drv_buzzer_set_frequency(uint32_t frequency_hz);
//
// /**
//  * @name   drv_buzzer_set_volume
//  * @brief  Set the desired volume of buzzer
//  *
//  * @param[in]     volume   The volume value of the buzzer
//  *
//  * @attention  None
//  *
//  * @return
//  *  - None
//  */
//void drv_buzzer_set_volume(uint8_t volume);

void drv_buzzer_init(tim_handle *htim, uint32_t channel, uint32_t frequency);
void drv_buzzer_on(tim_handle *htim, uint32_t channel, uint8_t volume);
void drv_buzzer_off(tim_handle *htim, uint32_t channel);

#endif // __DRV_BUZZER_H

/* End of file -------------------------------------------------------- */
