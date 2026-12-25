/*!****************************************************************************
 * @file		regulatorPrivate.h
 * @author		d_el
 * @version		V1.0
 * @date		25.12.2026
 * @copyright	The MIT License (MIT). Copyright (c) 2026 Storozhenko Roman
 * @brief		Functions, which are used only inside of the module regulator
 */
#ifndef regulatorPrivate_H
#define regulatorPrivate_H

/*!****************************************************************************
 * Include
 */
#include <stdint.h>
#include <stdbool.h>

/******************************************************************************
 * Prototypes for the functions
 */
bool reg_modbusTunnelRequest(uint8_t *req, uint16_t *req_length);
void reg_modbusTunnelEnable(bool enable);

#endif //regulatorPrivate_H
/******************************** END OF FILE ********************************/
