/*!****************************************************************************
 * @file		rtc.h
 * @author		d_el
 * @version		V1.2
 * @date		20.09.2026
 * @copyright	The MIT License (MIT). Copyright (c) 2017 Storozhenko Roman
 * @brief		Driver RTC module
 */
#ifndef rtc_H
#define rtc_H

#ifdef __cplusplus
extern "C" {
#endif

/*!****************************************************************************
 * Include
 */
#include <time.h>
#include <stdint.h>
#include <stdbool.h>

/*!****************************************************************************
 * Typedef
 */
typedef enum {
	trtc_init,			//!< Init ok
	trtc_alreadyinit,	//!< Init already
	trtc_error			//!< Init error
} rtc_init_type;

typedef enum {
	trtc_setcal_ok,
	trtc_setcal_already,
	trtc_setcal_error
} trtc_setcal_type;

/*!****************************************************************************
 * Function declaration
 */
rtc_init_type rtc_init(void);
bool rtc_setTime(const struct tm *t);
bool rtc_setTimeUnix(time_t time);
bool rtc_setTimeUnixLocal(time_t time);
trtc_setcal_type rtc_set_calibration(int16_t ppm);
bool rtc_get_calibration(int16_t* ppm);
bool rtc_backupWrite(const uint32_t* src, uint8_t dstoffset, size_t len);
bool rtc_backupRead(uint8_t srcoffset, uint8_t* dst, size_t len);

#ifdef __cplusplus
}
#endif

#endif //rtc_H
/******************************** END OF FILE ********************************/
