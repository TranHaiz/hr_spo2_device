/**
 * @file       system_data_manager.c
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-15
 * @author     Hai Tran
 *
 * @brief      System data manager module.
 *             It handles storing data from process control packets,
 *             retrieving data from memory, scaling it, and sending it
 *             to the control module.
 */

/* Includes ----------------------------------------------------------- */
#include "system_data_manager.h"

/* Private defines ---------------------------------------------------- */

/**
 * @brief   Maximum memory size allocated for patient data storage
 */
#define SYS_DATA_MAX_DATA_MEM        	(BSP_STORAGE_MAX_MEM_SECTOR_2) // 128 KB

/**
 * @brief   Maximum memory size allocated for system setting storage
 */
#define SYS_DATA_MAX_SETTING_MEM      (BSP_STORAGE_MAX_MEM_SECTOR_1) // 128 KB
#define SYS_DATA_MIN_SPO2 						(90.0)
#define SYS_DATA_MAX_SPO2 						(100.0)
#define SYS_DATA_MIN_HR   						(40.0)
#define SYS_DATA_MAX_HR   						(200.0)
#define SYS_DATA_POINT_OX							(BSP_SCREEN_WIDTH - BSP_SCREEN_GRAPH_MARGIN_LEFT)
#define SYS_DATA_POINT_OY							(BSP_SCREEN_HEIGHT - BSP_SCREEN_GRAPH_MARGIN_BOTTOM)
#define SYS_DATA_VALID_DATA_FLAG			(0x25)
#define SYS_DATA_VALID_CFG_DATA_FLAG	(0x64)
#define	SYS_DATA_MAX_DISPLAY_RECORD  	(2) // Max num of rec can be displayed on screen
/* Private enumerate/structure ---------------------------------------- */
/**
 * @brief    Structure for storing a patient record in memory
 * 
 * @details  Contains a flag to indicate if the stored record is valid,
 *           and the actual patient data.
 */
typedef struct __attribute__((packed))
{
	uint8_t valid_data_flag;
	common_patient_record_t saved_data;
}
sys_data_saved_patient_data_t;

/**
 * @brief    Structure for storing system configuration in memory
 * 
 * @details  Contains a flag to indicate if the stored configuration is valid,
 *           and the configuration data itself.
 */
typedef struct __attribute__((packed))
{
	uint8_t valid_cfg_flag;
	common_cfg_t cfg;
}
sys_data_saved_cfg_t;
/* Private macros ----------------------------------------------------- */

/* Private function prototypes ---------------------------------------- */
/**
 * @brief    Get patient record by index
 * @param[in] index  Index of the patient record
 * 
 * @return   Patient record at the specified index
 */
common_patient_record_t sys_data_get_patient_data(uint32_t index);

/**
 * @brief    Get SpO2 value by patient record index
 * @param[in] index  Index of the patient record
 * 
 * @return   SpO2 value of the specified record
 */
float sys_data_get_spo2_data(uint32_t index);

/**
 * @brief    Get heart rate value by patient record index
 * @param[in] index  Index of the patient record
 * @return   Heart rate value of the specified record
 */
float sys_data_get_hr_data(uint32_t index);

/**
 * @brief    Count number of valid configuration data stored
 * 
 * @return   Number of valid configuration entries
 */
uint32_t sys_data_count_valid_cfg_data(void);
/* Public variables --------------------------------------------------- */
/**
 * @brief    Buffer storing patient data points for graph display
 */
uint32_t s_data_buffer_graph[SYS_DATA_MAX_POINT_ON_GRAPH];

/**
 * @brief    Buffer storing patient records for history list
 */
common_patient_record_t s_data_buffer_list[SYS_DATA_MAX_DISPLAY_RECORD];
/* Private variables -------------------------------------------------- */

/* Function definitions ----------------------------------------------- */
void sys_data_init(void)
{
	// Init rtc
	bsp_rtc_init(&rtc1);

	// Delete memory if needed
	if (sys_data_count_patient_data() == 0)
	{
		sys_data_delete_patient_data();
	}

	//sys_data_delete_setting_data(); // Use when add new setting feature
}

uint32_t sys_data_count_patient_data(void)
{
	uint32_t count = 0;

	// Pointer to the first saved patient data in sector 2
	sys_data_saved_patient_data_t *ptr = (sys_data_saved_patient_data_t*) (BSP_STORAGE_ADD_SECTOR_2);
	
	 // Count valid records
	while((ptr + count)->valid_data_flag == SYS_DATA_VALID_DATA_FLAG)
	{
		count++;
	}

	return count;
}

void sys_data_save_new_patient_data(common_patient_data_t data)
{
	// Prepare a temporary buffer
	sys_data_saved_patient_data_t ptr;

	// Copy the measurement data into the buffer
	ptr.saved_data.data = data;

	// Retrieve current time from RTC
	ptr.saved_data.time = bsp_rtc_get(&rtc1);

	// Mark this record as valid
	ptr.valid_data_flag = SYS_DATA_VALID_DATA_FLAG;

	// Determine the index where this record will be stored
	uint32_t index = sys_data_count_patient_data();
	uint32_t size_data = sizeof(sys_data_saved_patient_data_t);

	// Store the record
	bsp_storage_store_byte((uint8_t*)(&ptr), size_data, BSP_STORAGE_SECTOR_2, index*size_data);
}

sys_data_mem_status_t sys_data_check_valid_patient_data_space(void)
{
	// Count current valid patient records
	uint32_t data_count = sys_data_count_patient_data();

	// Check if memory for next record exceeds maximum allocated memory
	if(data_count >= (uint32_t) (SYS_DATA_MAX_DATA_MEM / sizeof(sys_data_saved_patient_data_t)))
	{
		return SYS_DATA_NOT_ENOUGH_SPACE;
	}
	else
	{
		return SYS_DATA_ENOUGH_SPACE;
	}
}

common_patient_record_t *sys_data_get_history_list(uint32_t select)
{
	// Copy up to 2 records from storage into display buffer
	for (int i = 0; i < 2; i++)
	{
		s_data_buffer_list[i] = sys_data_get_patient_data(i + select);
	}

	return s_data_buffer_list;
}

uint32_t *sys_data_get_data_graph_spo2(uint32_t select, uint32_t lenght)
{
	for (int i = 0; i < lenght; i++)
	{
		 // Get SpO2 value from storage
		float buff = sys_data_get_spo2_data(i + select);

		// Clamp to minimum valid value
		buff = (buff < SYS_DATA_MIN_SPO2) ? SYS_DATA_MIN_SPO2 : buff;

		// Scale value to fit OLED graph height
		s_data_buffer_graph[i] = (uint32_t)(((buff - SYS_DATA_MIN_SPO2) * SYS_DATA_POINT_OY) / (SYS_DATA_MAX_SPO2 - SYS_DATA_MIN_SPO2));
	}

	return s_data_buffer_graph;
}

uint32_t *sys_data_get_data_graph_hr(uint32_t select, uint32_t lenght)
{
	for (int i = 0; i < lenght; i++)
	{
		// Get HR value from storage
		uint32_t buff = sys_data_get_hr_data(i + select);

		// Clamp to minimum valid HR
		buff = (buff < SYS_DATA_MIN_HR)? SYS_DATA_MIN_HR : buff;

		// Scale value to fit OLED graph height
		s_data_buffer_graph[i] = (uint32_t)((buff - SYS_DATA_MIN_HR) * SYS_DATA_POINT_OY / (SYS_DATA_MAX_HR - SYS_DATA_MIN_HR));
	}

	return s_data_buffer_graph;
}

void sys_data_save_new_setting(common_cfg_t new_cfg)
{
	sys_data_saved_cfg_t buff;

	// Prepare data structure with valid flag
	buff.valid_cfg_flag = SYS_DATA_VALID_CFG_DATA_FLAG;
	buff.cfg = new_cfg;

	// Determine current number of saved configurations
	uint32_t index = sys_data_count_valid_cfg_data();
	uint32_t size_data = sizeof(sys_data_saved_cfg_t);

	// Calculate maximum slots available in flash sector
	uint32_t slot_save = SYS_DATA_MAX_SETTING_MEM / size_data;
	if(index < slot_save)
	{
		// Save data at next available slot
		bsp_storage_store_byte((uint8_t*)(&buff), size_data, BSP_STORAGE_SECTOR_1, index*size_data);
	}
	else
	{
		// Erase sector and start saving from beginning
		bsp_storage_delete_sector(BSP_STORAGE_SECTOR_1);
		bsp_storage_store_byte((uint8_t*)(&buff), size_data, BSP_STORAGE_SECTOR_1, 0); //Start new sector again
	}
}

common_cfg_t sys_data_get_lastest_setting(void)
{
	// Count how many valid configuration records are saved
	uint32_t index = sys_data_count_valid_cfg_data();

	// Pointer to the start of configuration storage in flash
	sys_data_saved_cfg_t *ptr = (sys_data_saved_cfg_t*) (BSP_STORAGE_ADD_SECTOR_1);
	
	
	if(index != 0)
	{
		// Return the last saved configuration
		return (ptr + (index - 1))->cfg;
	}
	else
	{
		// Return default configuration if none saved
		return ((common_cfg_t){0});
	}
}

void sys_data_delete_setting_data(void)
{
	bsp_storage_delete_sector(BSP_STORAGE_SECTOR_1);
}

void sys_data_delete_patient_data(void)
{
	bsp_storage_delete_sector(BSP_STORAGE_SECTOR_2);
}

/* Private definitions ----------------------------------------------- */
float sys_data_get_spo2_data(uint32_t index)
{
	 // Pointer to the start of patient data in flash
	sys_data_saved_patient_data_t *ptr = (sys_data_saved_patient_data_t*)(BSP_STORAGE_ADD_SECTOR_2);

	// Check if record at index is valid
	if((ptr + index)->valid_data_flag != SYS_DATA_VALID_DATA_FLAG)
	{
		return 0.0;
	}
	else
	{
		return (ptr + index)->saved_data.data.spo2;
	}
}

float sys_data_get_hr_data(uint32_t index)
{
	// Pointer to the start of patient data in flash
	sys_data_saved_patient_data_t *ptr = (sys_data_saved_patient_data_t*)(BSP_STORAGE_ADD_SECTOR_2);

	// Check if record at index is valid
	if((ptr + index)->valid_data_flag != SYS_DATA_VALID_DATA_FLAG)
	{
		return 0.0;
	}
	else
	{
		return (ptr + index)->saved_data.data.hr;
	}
}

common_patient_record_t sys_data_get_patient_data(uint32_t index)
{
	// Pointer to the start of patient data in flash
	sys_data_saved_patient_data_t *ptr = (sys_data_saved_patient_data_t*)(BSP_STORAGE_ADD_SECTOR_2);

	// Check if record at index is valid
	if((ptr + index)->valid_data_flag != SYS_DATA_VALID_DATA_FLAG)
	{
		return (common_patient_record_t){0};
	}
	else
	{
		return (ptr + index)->saved_data;
	}
}

uint32_t sys_data_count_valid_cfg_data(void)
{
	uint32_t count = 0;
	// Pointer to start of configuration sector
	sys_data_saved_cfg_t *ptr = (sys_data_saved_cfg_t*) (BSP_STORAGE_ADD_SECTOR_1);

	// Count consecutive valid configuration entries
	while((ptr + count)->valid_cfg_flag == SYS_DATA_VALID_CFG_DATA_FLAG)
	{
		count++;
	}
	return count;
}
/* End of file -------------------------------------------------------- */
