/**
 * @file       bsp_buzzer.h
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-10
 * @author     Hai Tran
 * @author     Dai Tran
 * @author     Thanh Le
 *
 * @brief      Board support pasckage for buzzer include:
 *             init, turn on or off, single beep
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_BUZZER_H
#define __BSP_BUZZER_H

/* Includes ----------------------------------------------------------- */
#include "drv_buzzer.h"
/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief The status config of buzzer
 */
typedef enum
{
  BSP_BUZZER_STATUS_ERROR,
  BSP_BUZZER_STATUS_OK,
}
bsp_buzzer_status_t;

/**
 * @brief Buzzer state definition
 */
typedef enum
{
  BSP_BUZZER_STATE_ON,
  BSP_BUZZER_STATE_OFF
}
bsp_buzzer_state_t;

/**
 * @brief Configuration of buzzer
 */
typedef struct 
{
    TIM_HandleTypeDef *htim; // Timer used
    uint32_t channel; // Timer channel
    bsp_buzzer_state_t state; // Current state
    uint8_t volume; // Current volume
}
bsp_buzzer_config_t;


/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern bsp_buzzer_config_t buzzer_1;

/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize the buzzer hardware.
 *
 * This function configures the buzzer according to the provided
 * configuration structure.
 *
 * @param[in]  buzzer  Pointer to buzzer configuration.
 *
 * @return BSP_BUZZER_OK if initialization is successful,
 *         BSP_BUZZER_ERROR otherwise.
 */
bsp_buzzer_status_t bsp_buzzer_init(bsp_buzzer_config_t *buzzer);

/**
 * @brief  Turn on the buzzer with a specific volume.
 *
 * @param[in]  buzzer  Pointer to buzzer configuration.
 * @param[in]  volume  Volume level (0–100).
 *
 * @return BSP_BUZZER_OK if the buzzer is turned on successfully,
 *         BSP_BUZZER_ERROR otherwise.
 */
bsp_buzzer_status_t bsp_buzzer_on(bsp_buzzer_config_t *buzzer, uint8_t volume);

/**
 * @brief  Turn off the buzzer.
 *
 * @param[in]  buzzer  Pointer to buzzer configuration.
 *
 * @return BSP_BUZZER_OK if the buzzer is turned off successfully,
 *         BSP_BUZZER_ERROR otherwise.
 */
bsp_buzzer_status_t bsp_buzzer_off(bsp_buzzer_config_t *buzzer);

/**
 * @brief  Set the buzzer volume.
 *
 * @param[in]  buzzer  Pointer to buzzer configuration.
 * @param[in]  volume  Volume level (0–100).
 *
 * @return BSP_BUZZER_OK if the volume is set successfully,
 *         BSP_BUZZER_ERROR otherwise.
 */
bsp_buzzer_status_t bsp_buzzer_set_volume(bsp_buzzer_config_t *buzzer, uint8_t volume);

/**
 * @brief  Generate a single short beep sound.
 *
 * @param[in]  buzzer  Pointer to buzzer configuration.
 * @param[in]  volume  Volume level (0–100).
 *
 * @return None
 */
void bsp_buzzer_one_beep(bsp_buzzer_config_t *buzzer, uint8_t volume);

/**
 * @brief  Generate a single 4 beep sound.
 *
 * @param[in]  buzzer  Pointer to buzzer configuration.
 * @param[in]  volume  Volume level (0–100).
 *
 * @return None
 */
void bsp_buzzer_four_beep(bsp_buzzer_config_t *buzzer, uint8_t volume);
#endif // __BSP_BUZZER_H
/* End of file -------------------------------------------------------- */
