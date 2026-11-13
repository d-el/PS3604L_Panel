/*!****************************************************************************
 * @file		interconnect.h
 * @author		d_el
 * @version		V1.0
 * @date		Oct 24, 2026
 * @copyright	License (MIT). Copyright (c) 2024 Storozhenko Roman
 * @brief
 */

#ifndef interconnect_H
#define interconnect_H

#ifdef __cplusplus
extern "C" {
#endif

/*!****************************************************************************
 * Include
 */
#include <stdint.h>

/*!****************************************************************************
 * Typedef
 */
typedef struct __attribute__ ((packed)){
	uint8_t protocolVersion;
	uint8_t reserved[3];
	int32_t voltage_set;		///< [X_XXXXXX V]
	int32_t current_set;		///< [X_XXXXXX A]
	uint32_t time_set;			///< [ms]
	uint8_t enabled;
	uint8_t crange;				///< 0: reg_crange_hi, 1: reg_crange_auto
} interconnect_t;

/*!****************************************************************************
 * Function declaration
 */
void interconnectTSK(void* pPrm);

#ifdef __cplusplus
}
#endif

#endif //interconnect_H
/******************************** END OF FILE ********************************/
