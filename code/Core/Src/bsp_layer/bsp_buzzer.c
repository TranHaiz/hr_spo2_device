/**
 * @file       bsp_buzzer.c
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

/* Includes ----------------------------------------------------------- */
#include "bsp_buzzer.h"

/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */
bsp_buzzer_config_t buzzer_1 =
{
  .htim = &htim2,
  .channel = TIM_CHANNEL_1,
};
/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */
/**
 * @name    delay_in_ms
 * @brief   Generate a time delay
 *
 * @param[in]     time   Delay value in milliseconds
 *
 * @attention  None
 *
 * @return
 *  - None
 */
void bsp_delay_in_ms(uint32_t time);
/* Function definitions ----------------------------------------------- */
bsp_buzzer_status_t bsp_buzzer_init(bsp_buzzer_config_t *buzzer)
{
  if (buzzer == NULL)
  {
    return BSP_BUZZER_STATUS_ERROR;
  }

  // Set frequency by default is 2000Hz
  drv_buzzer_init(buzzer->htim, buzzer->channel, 2000);

  buzzer->state = BSP_BUZZER_STATE_OFF;
  buzzer->volume = 0;

  return BSP_BUZZER_STATUS_OK;
}

bsp_buzzer_status_t bsp_buzzer_on(bsp_buzzer_config_t *buzzer, uint8_t volume)
{
  if (buzzer == NULL)
  {
    return BSP_BUZZER_STATUS_ERROR;
  }

  drv_buzzer_on(buzzer->htim, buzzer->channel, volume);

  buzzer->state = BSP_BUZZER_STATE_ON;
  buzzer->volume = volume;

  return BSP_BUZZER_STATUS_OK;
}

bsp_buzzer_status_t bsp_buzzer_off(bsp_buzzer_config_t *buzzer)
{
  if (buzzer == NULL)
  {
    return BSP_BUZZER_STATUS_ERROR;
  }

  drv_buzzer_off(buzzer->htim, buzzer->channel);

  buzzer->state = BSP_BUZZER_STATE_OFF;
  buzzer->volume = 0;

  return BSP_BUZZER_STATUS_OK;
}

bsp_buzzer_status_t bsp_buzzer_set_volume(bsp_buzzer_config_t *buzzer, uint8_t volume)
{
  if (buzzer == NULL || volume > 100)
  {
    return BSP_BUZZER_STATUS_ERROR;
  }

  buzzer->volume = volume;

  if (buzzer->state == BSP_BUZZER_STATE_ON)
  {
    drv_buzzer_on(buzzer->htim, buzzer->channel, volume);
  }

  return BSP_BUZZER_STATUS_OK;
}

void bsp_buzzer_one_beep(bsp_buzzer_config_t *buzzer, uint8_t volume)
{
  drv_buzzer_on(buzzer->htim, buzzer->channel, volume);
  bsp_delay_in_ms(100);
  drv_buzzer_off(buzzer->htim, buzzer->channel);
}

void bsp_buzzer_four_beep(bsp_buzzer_config_t *buzzer, uint8_t volume)
{
  // 1 beep
  drv_buzzer_on(buzzer->htim, buzzer->channel, volume);
  bsp_delay_in_ms(100);
  drv_buzzer_off(buzzer->htim, buzzer->channel);

  bsp_delay_in_ms(100);

  // 2 beep
  drv_buzzer_on(buzzer->htim, buzzer->channel, volume);
  bsp_delay_in_ms(100);
  drv_buzzer_off(buzzer->htim, buzzer->channel);

  bsp_delay_in_ms(100);

  // 3 beep
  drv_buzzer_on(buzzer->htim, buzzer->channel, volume);
  bsp_delay_in_ms(100);
  drv_buzzer_off(buzzer->htim, buzzer->channel);

    bsp_delay_in_ms(100);

  // 4 beep
  drv_buzzer_on(buzzer->htim, buzzer->channel, volume);
  bsp_delay_in_ms(100);
  drv_buzzer_off(buzzer->htim, buzzer->channel);
}
/* Private definitions ----------------------------------------------- */
void bsp_delay_in_ms(uint32_t time)
{
  HAL_Delay(time);
}
/* End of file -------------------------------------------------------- */
