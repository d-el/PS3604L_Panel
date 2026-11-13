/*!****************************************************************************
 * @file		cm4.h
 * @author		d_el
 * @version		V1.0
 * @date		Feb 15, 2025
 * @copyright	License (MIT). Copyright (c) 2024 Storozhenko Roman
 * @brief
 */

#ifndef cm4_H
#define cm4_H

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
void cm4_executeprogram(uint32_t* exe);
void cm4_enableccm(void);

#ifdef __cplusplus
}
#endif

#endif //cm4_H
/******************************** END OF FILE ********************************/
