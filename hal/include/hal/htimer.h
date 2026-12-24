/*!****************************************************************************
 * @file		htimer.h
 * @author		d_el
 * @version		V1.0
 * @date		Jul 16, 2025
 * @copyright	License (MIT). Copyright (c) 2025 Storozhenko Roman
 * @brief
 */

#ifndef htimer_H
#define htimer_H

#ifdef __cplusplus
extern "C" {
#endif

/*!****************************************************************************
 * Include
 */
#include <stdint.h>

/*!****************************************************************************
 * Function declaration
 */
void htimer_init(void);
void htimer_delay(uint16_t us);

#ifdef __cplusplus
}
#endif

#endif //htimer_H
/******************************** END OF FILE ********************************/
