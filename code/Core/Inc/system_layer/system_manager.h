/**
 * @file       system_manager.h
 * @copyright  Copyright (C) 2019 ITRVN. All rights reserved.
 * @license    This project is released under the Fiot License.
 * @version    major.minor.patch
 * @date       2025-08-28
 * @author     Hai Tran
 *
 * @brief      System manager module.
 *             It controls the overall work flow and manages data flow
 *             between system services and modules, including input manager,
 *             process control, UI updates, system time and data management.
 *
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __SYS_MANAGER_H
#define __SYS_MANAGER_H

/* Includes ----------------------------------------------------------- */
#include "system_process_control.h"
#include "system_ui.h"
#include "system_input_manager.h"
#include "system_data_manager.h"
#include "sys_time.h"
/* Public defines ----------------------------------------------------- */

/* Public enumerate/structure ----------------------------------------- */

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */
/**
 * @brief Initialize the system manager module.
 *
 * @note  This function initializes all submodules, system states,
 *        and prepares the system for normal operation.
 */
void sys_manager_init(void);

/**
 * @brief Run the main system manager loop.
 *
 * @note  This function handles system workflow, including input processing,
 *        process control, UI updates, timeout control and data management.
 *        It should be called repeatedly in the main loop.
 */
void sys_manager_running(void);
#endif // __SYS_MANAGER_H

/* End of file -------------------------------------------------------- */
