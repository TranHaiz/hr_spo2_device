/**
 * @file       bsp_rfid.c
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-10
 * @author     Thanh Le
 * @author     Dai Tran
 *
 * @brief      C source file of BSP layer for RFID-RC522 module
 *
 */

/* Includes ----------------------------------------------------------- */
#include <bsp_rfid.h>
#include <string.h>
/* Private defines ---------------------------------------------------- */
#define BSP_RFID_CS_PORT       GPIOA
#define BSP_RFID_CS_PIN        GPIO_PIN_4
#define BSP_RFID_RST_PORT      GPIOA
#define BSP_RFID_RST_PIN       GPIO_PIN_3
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

/* Public variables --------------------------------------------------- */
extern SPI_HandleTypeDef hspi1; /**< Global SPI1 handle used for RFID communication */

bsp_rfid_t rfid1 =
{
  .active = BSP_RFID_STATUS_INACTIVE,
};
/* Private variables -------------------------------------------------- */
//static int var_1; /**< Description of private variable var_1 */
//static int var_2; /**< Description of private variable var_2 */
//static uart_handle *uart_bus = NULL; /*Placeholder pointer for UART handle*/

/* Private function prototypes ---------------------------------------- */
/**
* @name   delay_in_ms
* @brief  Create a time delay
*
* @param[in]     delay   Value of time delay
*
* @attention    Certain RFID action requires small delay to work as expected
*
* @return
*  - None
*/
void delay_in_ms(uint32_t delay);
/* Function definitions ----------------------------------------------- */
void bsp_rfid_init(void)
{
  // Initialize RC522 driver with SPI handle and control pins
  drv_rc522_init(&rfid1.rfid_info,
                 &hspi1,
                 BSP_RFID_CS_PORT,
                 BSP_RFID_RST_PORT,
                 BSP_RFID_CS_PIN,
                 BSP_RFID_RST_PIN);

  // Allow RC522 time to stabilize after reset
  delay_in_ms(200);

  // Mark RFID as active
  rfid1.active = BSP_RFID_STATUS_ACTIVE;
}


bsp_rfid_opeation_status_t bsp_rfid_read(bsp_rfid_t *rfid)
{
  if (rfid->active == BSP_RFID_STATUS_ACTIVE)
  {
    uint8_t status, uid[5];

    // Step 1: Request card in IDLE state
    status = drv_rc522_request(&rfid->rfid_info, RC522_COMMAND_PICC_REQIDL, uid);
    if (status != RC522_STATUS_OK)
    {
      memset(rfid->uid, 0, BSP_RFID_UID_LENGTH);   // Clear UID buffer
      return BSP_RFID_OPERATION_STATUS_FAILED;
    }

    // Step 2: Perform anti-collision to get UID
    status = drv_rc522_anticoll(&rfid->rfid_info, uid);
    if (status != RC522_STATUS_OK)
    {
      memset(rfid->uid, 0, BSP_RFID_UID_LENGTH);   // Clear UID buffer
      return BSP_RFID_OPERATION_STATUS_FAILED;
    }

    // Step 3: Store UID as hex string (e.g., "A1B2C3D4E5")
    sprintf(rfid->uid, "%02X%02X%02X%02X%02X", uid[0], uid[1], uid[2], uid[3], uid[4]);

    return BSP_RFID_OPERATION_STATUS_SUCCESS;
  }
  else
  {
    return BSP_RFID_OPERATION_STATUS_FAILED;
  }
}

void bsp_rfid_reset(bsp_rfid_t *rfid)
{
  // Send reset command to RC522
  drv_rc522_reset(&rfid->rfid_info);
}


/* Private definitions ----------------------------------------------- */
void delay_in_ms(uint32_t delay)
{
  HAL_Delay(delay);
}
/* End of file -------------------------------------------------------- */
