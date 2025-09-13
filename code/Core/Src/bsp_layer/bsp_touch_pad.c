/**
 * @file       bsp_touch_pad.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-8-8
 * @author     Dai Tran
 *
 * @brief      This is source file of bsp layer for touch pad, base on TTP229 driver
 *
 */

/* Includes ----------------------------------------------------------- */
#include "bsp_touch_pad.h"
#include <stdbool.h>
#include "bsp_timer.h"
/* Private defines ---------------------------------------------------- */
#define TP_SCL_PORT   GPIOC       /*!< GPIO port for TTP229 SCL (clock) pin */
#define TP_SCL_PIN    GPIO_PIN_15 /*!< GPIO pin number for TTP229 SCL (clock) */
#define TP_SDO_PORT   GPIOC       /*!< GPIO port for TTP229 SDO (data out) pin */
#define TP_SDO_PIN    GPIO_PIN_14 /*!< GPIO pin number for TTP229 SDO (data out) */
#define MAX_COUNT     (50)        /*!< Threshold count to differentiate between click and hold;
                                       incremented on each scan, if greater than 50 → treat as hold */
/* Private enumerate/structure ---------------------------------------- */
/**
 * @brief Logical state of the touch pad data pin (SDO).
 *
 * @details This enum represents the interpreted logical state of the touch pad
 *          data pin, after applying the configured active logic mode
 *          (active-low or active-high).
 *
 */
typedef enum
{
  BSP_TOUCH_PAD_DATA_PIN_STATE_INACTIVE,  /*!< Pin is in inactive state */
  BSP_TOUCH_PAD_DATA_PIN_STATE_ACTIVE     /*!< Pin is in active state */
}
bsp_touch_pad_pin_state_t;

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */
extern TIM_HandleTypeDef htim4; /**< Global handle for Timer 4 peripheral */
                                /**< Used for timing to determine framing pulse */

bsp_touch_pad_t tp1 =
{
  .tp_status = BSP_TOUCH_PAD_STATUS_DEACTIVE,
};
/* Private variables -------------------------------------------------- */
static bool framing_pulse_flag = 0;  /*!< Flag indicating detection of a framing pulse (start/end) */
static uint16_t tick_1_us = 0;       /*!< Counter for 1 µs tick increments */
static uint32_t tick_ms;             /*!< Counter for millisecond tick increments */
static bsp_timer_t bsp_timer_1us_tick =
{
  .htim = &htim4,                    /*!< Timer handle for 1 µs tick source */
};

/* Private function prototypes ---------------------------------------- */
/**
 * @brief  Get the current state of the touch pad data pin.
 *
 * @param[in] tp  Pointer to the touch pad BSP handle.
 *
 * @return
 *  - BSP_TOUCH_PAD_DATA_PIN_STATE_ACTIVE   : Data pin is in active state
 *  - BSP_TOUCH_PAD_DATA_PIN_STATE_INACTIVE : Data pin is in inactive state
 */
static bsp_touch_pad_pin_state_t bsp_touch_pad_pin_get_state (bsp_touch_pad_t *tp);
/* Function definitions ----------------------------------------------- */

void bsp_touch_pad_init(void)
{
  // Initialize driver structure with port, pin, key mode and logic mode
  drv_ttp229_init(&tp1.tp_info,
                  TP_SCL_PORT,
                  TP_SDO_PORT,
                  TP_SCL_PIN,
                  TP_SDO_PIN,
                  DRV_DS1307_MODE_INPUT_16_KEYS,
                  DRV_DS1307_MODE_ACTIVE_LOW);

  tp1.tp_status = BSP_TOUCH_PAD_STATUS_ACTIVE;      // Mark touch pad as active
  tp1.line_interrupt = EXTI15_10_IRQn;                // Assign EXTI line for interrupt
  tp1.read  = drv_ttp229_read;                      // Set function pointer for reading keys
  tp1.tp_state = BSP_TOUCH_PAD_STATE_SLEEP;         // Start in SLEEP state
}


uint8_t bsp_touch_pad_read(bsp_touch_pad_t *tp)
{
  static uint8_t val, last_val, count;

  if (tp->tp_status == BSP_TOUCH_PAD_STATUS_ACTIVE)  // Only read when active
  {
    switch (tp->tp_state)
    {
    case BSP_TOUCH_PAD_STATE_SLEEP:
    {
      val = 0;                                       // Reset value
      if (framing_pulse_flag == 1)                   // Wait for framing pulse
      {
        tp->tp_state = BSP_TOUCH_PAD_STATE_IDLE;     // Move to IDLE
      }
      break;
    }
    case BSP_TOUCH_PAD_STATE_IDLE:
    {
      val = tp->read(&tp->tp_info);                  // Read key
      if (val)                                       // If key pressed
      {
        last_val = val;                              // Store key
        framing_pulse_flag = 0;                      // Clear framing flag
        tick_ms = HAL_GetTick();                     // Save current time
        tp->tp_state = BSP_TOUCH_PAD_STATE_CLICK;    // Move to CLICK state
      }
      else
      {
        tp->tp_state = BSP_TOUCH_PAD_STATE_SLEEP;    // No key → back to SLEEP
        framing_pulse_flag = 0;
      }
      break;
    }
    case BSP_TOUCH_PAD_STATE_CLICK:
    {
      if (framing_pulse_flag == 0)                   // Still within same pulse
      {
        if (count < MAX_COUNT)                       // Check hold threshold
        {
          if ((HAL_GetTick() - tick_ms) >= 10)       // Poll every 10 ms
          {
            val = tp->read(&tp->tp_info);            // Read again
            if (val == last_val)                     // Same key still pressed
            {
              count++;                               // Increment counter
            }
            else                                     // Key released/changed
            {
              tp->tp_state = BSP_TOUCH_PAD_STATE_SLEEP;
              count = 0;
              framing_pulse_flag = 0;
              return last_val;                       // Return released key
            }
            tick_ms = HAL_GetTick();                 // Update tick
          }
        }
        else
        {
          tp->tp_state = BSP_TOUCH_PAD_STATE_HOLD_RELEASE; // Hold state detected
          count = 0;
          tick_ms = HAL_GetTick();
          return val;                                // Return held key
        }
      }
      else                                           // Framing pulse again → reset
      {
        tp->tp_state = BSP_TOUCH_PAD_STATE_SLEEP;
        count = 0;
        framing_pulse_flag = 0;
        return val;
      }
      break;
    }
    case BSP_TOUCH_PAD_STATE_HOLD_RELEASE:
    {
      if (framing_pulse_flag == 1)                   // Pulse detected → reset
      {
        tp->tp_state = BSP_TOUCH_PAD_STATE_SLEEP;
        count = 0;
        framing_pulse_flag = 0;
      }
      else
      {
        if ((HAL_GetTick() - tick_ms) >= 100)        // Send repeat every 100 ms
        {
          tick_ms = HAL_GetTick();
          return val;                                // Return held key periodically
        }
      }
      break;
    }
    default:
    {
      break;
    }
    }
  }
  else
  {
    return 0xFF;                                     // Inactive → error
  }
  return 0;                                          // Default: no key
}


void bsp_touch_pad_interrupt_enable(bsp_touch_pad_t *tp,
                                    bsp_touch_pad_interrupt_status_t interrupt_status)
{
  switch (interrupt_status)
  {
  case BSP_TOUCH_PAD_INTERRUPT_ENABLE:
  {
    __HAL_GPIO_EXTI_CLEAR_IT(TP_SDO_PIN);            // Clear any pending EXTI
    HAL_NVIC_SetPriority(tp->line_interrupt, 1, 0);  // Set priority
    HAL_NVIC_EnableIRQ(tp->line_interrupt);          // Enable interrupt
    break;
  }
  case BSP_TOUCH_PAD_INTERRUPT_DISABLE:
  {
    HAL_NVIC_DisableIRQ(tp->line_interrupt);         // Disable interrupt
    break;
  }
  }
}


/**
 * @brief  External interrupt callback for GPIO pins.
 *
 * @param[in] GPIO_Pin  Pin number that triggered the interrupt.
 *
 * @details
 * This function handles interrupts from the touch pad data pin (TP_SDO_PIN).
 * - When the pin state becomes ACTIVE and no framing pulse is detected yet,
 *   it resets and starts the 1 µs timer, then stores the current tick.
 * - When the pin state becomes INACTIVE, it checks if the pulse width is
 *   greater than or equal to 60 µs. If true, it marks the framing pulse as
 *   detected and stops the timer.
 *
 * @attention This callback only processes TP_SDO_PIN events. Other pins are ignored.
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  switch (GPIO_Pin)
  {
    case TP_SDO_PIN:
    {
      switch (bsp_touch_pad_pin_get_state(&tp1))
            {
            case BSP_TOUCH_PAD_DATA_PIN_STATE_ACTIVE:
            {
              if (framing_pulse_flag == 0)
              {
                bsp_timer_reset(&bsp_timer_1us_tick);
                bsp_timer_start(&bsp_timer_1us_tick);
                tick_1_us = bsp_timer_get_counter(&bsp_timer_1us_tick);
              }
              break;
            }
            case BSP_TOUCH_PAD_DATA_PIN_STATE_INACTIVE:
            {
              if (bsp_timer_get_counter(&bsp_timer_1us_tick) - tick_1_us >= 60)
              {
                framing_pulse_flag = 1;
                bsp_timer_stop(&bsp_timer_1us_tick);
              }
              break;
            }
            default:
            {
              break;
            }
            }
    }

  }
}
/* Private definitions ----------------------------------------------- */
static bsp_touch_pad_pin_state_t bsp_touch_pad_pin_get_state(bsp_touch_pad_t *tp)
{
  GPIO_PinState pin_state = HAL_GPIO_ReadPin(tp->tp_info.port_sdo,
                                             tp->tp_info.pin_sdo);
  if (tp->tp_info.mode_active_logic ==  DRV_DS1307_MODE_ACTIVE_LOW)
  {
    return (pin_state == GPIO_PIN_RESET) ? BSP_TOUCH_PAD_DATA_PIN_STATE_ACTIVE
                                         : BSP_TOUCH_PAD_DATA_PIN_STATE_INACTIVE;
  }
  else
  {
    return (pin_state == GPIO_PIN_SET) ? BSP_TOUCH_PAD_DATA_PIN_STATE_ACTIVE
                                       : BSP_TOUCH_PAD_DATA_PIN_STATE_INACTIVE;
  }
}
/* End of file ------------------------------------------------------- */
