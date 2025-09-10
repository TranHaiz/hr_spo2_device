/**
 * @file       bsp_flash.c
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

/* Includes ----------------------------------------------------------- */
#include "bsp_storage.h"

/* Private defines ---------------------------------------------------- */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/* Public variables --------------------------------------------------- */

/* Private variables -------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */

/* Function definitions ----------------------------------------------- */
void bsp_storage_store_byte(uint8_t *data,
														uint32_t length,
														bsp_sector_t sector,
														uint32_t start_pos)
{
	uint32_t base_add = 0;
	uint32_t start_add = 0;

	// Check if input pointer is valid
	if (data == NULL)
	{
		return;
	}

	// Determine base address of the selected sector
	if (sector == BSP_STORAGE_SECTOR_1)
	{
		base_add = BSP_STORAGE_ADD_SECTOR_1;
	}
	else if (sector == BSP_STORAGE_SECTOR_2)
	{
		base_add = BSP_STORAGE_ADD_SECTOR_2;
	}

	// Calculate start address in flash memory
	start_add = base_add + start_pos;

	// Unlock flash memory
	HAL_FLASH_Unlock();

	// Store each byte sequentially
	for (int i = 0; i < length; i++)
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE, start_add + i, data[i]);
	}

	// Lock flash memory
	HAL_FLASH_Lock();
}

void bsp_storage_store_word(uint32_t *data,
														uint32_t length,
														bsp_sector_t sector,
														uint32_t start_pos)
{
	uint32_t base_add = 0;
	uint32_t start_add = 0;

	// Check if input pointer is valid
	if (data == NULL)
	{
		return;
	}

	// Determine base address of the selected sector
	if (sector == BSP_STORAGE_SECTOR_1)
	{
		base_add = BSP_STORAGE_ADD_SECTOR_1;
	}
	else if (sector == BSP_STORAGE_SECTOR_2)
	{
		base_add = BSP_STORAGE_ADD_SECTOR_2;
	}

	start_add = base_add + start_pos;

	// Unlock flash memory
	HAL_FLASH_Unlock();

	// Store each word sequentially
	for (int i = 0; i < length; i++)
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, start_add + i, data[i]);
	}

	// Lock flash memory
	HAL_FLASH_Lock();
}

bsp_storage_op_status_t bsp_storage_delete_sector(bsp_sector_t sector)
{
	HAL_StatusTypeDef status;

	HAL_FLASH_Unlock();

	// Prepare erase configuration
	FLASH_EraseInitTypeDef erase_init;
	uint32_t sector_error;
	erase_init.TypeErase = FLASH_TYPEERASE_SECTORS;

	// Select sector to delete
	if (sector == BSP_STORAGE_SECTOR_1)
	{
		erase_init.Sector = FLASH_SECTOR_6;
	}
	else if (sector == BSP_STORAGE_SECTOR_2)
	{
		erase_init.Sector = FLASH_SECTOR_7;
	}

	erase_init.NbSectors = 1;
	erase_init.VoltageRange = FLASH_VOLTAGE_RANGE_3; // 2.7V - 3.6V

	// Perform sector erase
	status = HAL_FLASHEx_Erase(&erase_init, &sector_error);
	if (status != HAL_OK)
	{
		HAL_FLASH_Lock();
		return BSP_STORAGE_OP_FAIL; // Return fail if erase error
	}

	// Lock flash memory
	HAL_FLASH_Lock();
	return BSP_STORAGE_OP_DONE;
}

/* Private definitions ----------------------------------------------- */

/* End of file -------------------------------------------------------- */
