/**
 * @file       bsp_rfid.h
 * @copyright  Copyright (C) 2025 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    1.0.0
 * @date       2025-08-10
 * @author     Thanh Le
 * @author     Dai Tran
 *
 * @brief      C header file of BSP layer for RFID-RC522 module
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_RFID_H
#define __BSP_RFID_H

/* Includes ----------------------------------------------------------- */
#include "drv_rc522.h"

/* Public defines ----------------------------------------------------- */
#define BSP_RFID_UID_LENGTH 11 /*!< Maximum UID string length
                                    (10 hex chars + null terminator)*/

/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Status flag indicating whether the RFID module is active or inactive
 */
typedef enum
{
  BSP_RFID_STATUS_INACTIVE,   /**< RFID module not initialized or disabled */
  BSP_RFID_STATUS_ACTIVE      /**< RFID module initialized and active */
}
bsp_rfid_status_t;

/**
 * @brief RFID device structure for BSP layer
 */
typedef struct
{
  drv_rc522_info_t rfid_info;           /**< Low-level RC522 driver configuration */
  bsp_rfid_status_t active;             /**< RFID module status (active/inactive) */
  uint8_t uid[BSP_RFID_UID_LENGTH];     /**< Buffer to store card UID (as string) */
}
bsp_rfid_t;

/**
 * @brief Result status of an RFID operation
 */
typedef enum
{
  BSP_RFID_OPERATION_STATUS_SUCCESS,    /**< Operation executed successfully */
  BSP_RFID_OPERATION_STATUS_FAILED      /**< Operation failed */
}
bsp_rfid_opeation_status_t;
/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */
extern bsp_rfid_t rfid1;

/* Public function prototypes ----------------------------------------- */
/**
 * @brief Initialize the RFID module and set its status to active
 *
 * This function configures the RC522 driver with SPI handle and GPIO pins,
 * resets the module, waits for stabilization, and marks the RFID as active.
 *
 * @attention Must be called once before using any RFID functions.
 */
void bsp_rfid_init(void);

/**
 * @brief Read UID from a card if present
 *
 * This function performs a card request and anti-collision sequence.
 * If a card is detected, its 5-byte UID is read and formatted into a
 * null-terminated hexadecimal string stored in @ref bsp_rfid_t::uid.
 *
 * @param[in,out] rfid  Pointer to RFID device structure
 *
 * @return
 *  - BSP_RFID_OPERATION_STATUS_SUCCESS : Card detected and UID read
 *  - BSP_RFID_OPERATION_STATUS_FAILED  : No card detected or read failed
 */
bsp_rfid_opeation_status_t bsp_rfid_read(bsp_rfid_t *rfid);

/**
 * @brief Reset the RFID module
 *
 * Issues a reset command to the RC522 chip associated with the given device.
 *
 * @param[in,out] rfid  Pointer to RFID device structure
 */
void bsp_rfid_reset(bsp_rfid_t *rfid);

#endif // __BSP_RFID_H

/* End of file -------------------------------------------------------- */
