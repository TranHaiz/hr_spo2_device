/**
 * @file       bsp_flash.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-21
 * @author     Hai Tran
 *
 * @brief      Board support packet flash provide api to write and read
 * 			   flash memory.
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BSP_STORAGE_H
#define __BSP_STORAGE_H

/* Includes ----------------------------------------------------------- */
#include "common.h"
#include <stm32f4xx_hal.h>

/* Public defines ----------------------------------------------------- */
/**
 * @brief     Start address of user memory sector 1
 *
 * @details   This is the starting point of user memory sector 1.
 *
 */
#define BSP_STORAGE_ADD_SECTOR_1 (0x08040000)

/**
 * @brief		A maximum of 128 KB can be used from sector 1.
 */
#define BSP_STORAGE_MAX_MEM_SECTOR_1 (128000)

/**
 * @brief     Start address of user memory sector 2
 *
 * @details   This is the starting point of user memory sector 2.
 *
 */
#define BSP_STORAGE_ADD_SECTOR_2 (0x08060000)

/**
 * @brief		A maximum of 128 KB can be used from sector 2.
 */
#define BSP_STORAGE_MAX_MEM_SECTOR_2 (128000)
/* Public enumerate/structure ----------------------------------------- */
/**
 * @brief Operation status of storage module.
 */
typedef enum
{
	BSP_STORAGE_OP_FAIL,
	BSP_STORAGE_OP_DONE
} bsp_storage_op_status_t;

/**
 * @brief Available storage sectors in flash memory.
 */
typedef enum
{
	BSP_STORAGE_SECTOR_1,
	BSP_STORAGE_SECTOR_2
} bsp_sector_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Store an array of bytes into a storage sector.
 *
 * @param[in]  data       Pointer to the byte array to store.
 * @param[in]  length     Number of bytes to store.
 * @param[in]  sector     Target storage sector.
 * @param[in]  start_pos  Start position (offset) within the sector.
 *
 * @return None
 */
void bsp_storage_store_byte(uint8_t *data,
														uint32_t length,
														bsp_sector_t sector,
														uint32_t start_pos);

/**
 * @brief  Store an array of 32-bit words into a storage sector.
 *
 * @param[in]  data       Pointer to the word array to store.
 * @param[in]  length     Number of 32-bit words to store.
 * @param[in]  sector     Target storage sector.
 * @param[in]  start_pos  Start position (offset) within the sector.
 *
 * @return None
 */
void bsp_storage_store_word(uint32_t *data,
														uint32_t length,
														bsp_sector_t sector,
														uint32_t start_pos);

/**
 * @brief  Erase all data in the specified storage sector.
 *
 * @param[in]  sector  Target storage sector to delete.
 *
 * @return
 *  - BSP_STORAGE_OP_DONE : Operation completed successfully
 *  - BSP_STORAGE_OP_FAIL : Operation failed
 */
bsp_storage_op_status_t bsp_storage_delete_sector(bsp_sector_t sector);

#endif // __BSP_STORAGE_H

/* End of file -------------------------------------------------------- */
