/**
 * @file       system_data_manager.h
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

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYSTEM_DATA_MANAGER_H
#define __SYSTEM_DATA_MANAGER_H

/* Includes ----------------------------------------------------------- */
#include "bsp_storage.h"
#include "bsp_rtc.h"
#include "bsp_screen.h"

/* Public defines ----------------------------------------------------- */
/**
 * @brief   Maximum point can be displayed on graph
*/
#define SYS_DATA_MAX_POINT_ON_GRAPH     (BSP_SCREEN_GRAPH_WIDTH)
/* Public enumerate/structure ----------------------------------------- */

/**
 * @brief  Memory space status
 */
typedef enum
{
	SYS_DATA_NOT_ENOUGH_SPACE,
	SYS_DATA_ENOUGH_SPACE
}
sys_data_mem_status_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */


/* Public function prototypes ----------------------------------------- */
/**
 * @brief  Initialize the system data manager module.
 *
 * @return None
 */
void sys_data_init(void);

/**
 * @brief  Save a new patient data record to storage.
 *
 * @param[in]  data  Patient data to be stored.
 *
 * @return None
 */
void sys_data_save_new_patient_data(common_patient_data_t data);

/**
 * @brief  Count the total number of stored patient data records.
 *
 * @return Number of patient records currently stored.
 */
uint32_t sys_data_count_patient_data(void);

/**
 * @brief  Check if there is enough memory space to store new patient data.
 *
 * @return  
 *  - SYS_DATA_NOT_ENOUGH_SPACE : Not enough memory available.  
 *  - SYS_DATA_ENOUGH_SPACE     : Sufficient memory available.  
 */
sys_data_mem_status_t sys_data_check_valid_patient_data_space(void);

/**
 * @brief  Delete all stored patient data.
 *
 * @return None
 */
void sys_data_delete_patient_data(void);

/**
 * @brief  Save a new system configuration setting to storage.
 *
 * @param[in]  new_cfg  New configuration data to be saved.
 *
 * @return None
 */
void sys_data_save_new_setting(common_cfg_t new_cfg);

/**
 * @brief  Retrieve the most recently saved system configuration setting.
 *
 * @return Latest configuration data.
 */
common_cfg_t sys_data_get_lastest_setting(void);

/**
 * @brief  Retrieve a pointer to a specific patient record from history.
 *
 * @param[in]  select  Index of the patient record to retrieve.
 *
 * @return Pointer to the selected patient record.
 */
common_patient_record_t* sys_data_get_history_list(uint32_t select);

/**
 * @brief  Retrieve a SPO2 data graph from a patient record.
 *
 * @param[in]  select   Index of the patient record to retrieve from.
 * @param[in]  length   Number of data points to retrieve.
 *
 * @return Pointer to the array of SPO2 data points.
 */
uint32_t* sys_data_get_data_graph_spo2(uint32_t select, uint32_t lenght);

/**
 * @brief  Retrieve a heart rate (HR) data graph from a patient record.
 *
 * @param[in]  select   Index of the patient record to retrieve from.
 * @param[in]  length   Number of data points to retrieve.
 *
 * @return Pointer to the array of HR data points.
 */
uint32_t* sys_data_get_data_graph_hr(uint32_t select, uint32_t lenght);
#endif // __SYSTEM_DATA_MANAGER_H

/* End of file -------------------------------------------------------- */
