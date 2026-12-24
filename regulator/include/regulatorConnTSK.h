/*!****************************************************************************
 * @file		regulatorConnTSK.h
 * @author		d_el
 * @version		V2.1
 * @date		27.11.2021
 * @copyright	The MIT License (MIT). Copyright (c) 2025 Storozhenko Roman
 * @brief		connect interface with regulator
 */
#ifndef uartTSK_H
#define uartTSK_H

#ifdef __cplusplus
extern "C" {
#endif

/*!****************************************************************************
 * Include
 */
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

/*!****************************************************************************
 * Define
 */

/******************************************************************************
 * Typedef
 */
typedef struct __attribute__ ((packed)){
	uint16_t boot_major;
	uint16_t boot_minor;
	uint16_t boot_patch;
	uint16_t major;
	uint16_t minor;
	uint16_t patch;
} regVersion_t;

typedef struct __attribute__ ((packed)){
	int32_t voltage_set;
	int32_t current_set;
	int32_t vdac;
	int32_t idac;
	uint16_t mode;
	uint32_t time_set;	///< [ms]
} regTarget_t;

typedef enum {
	reg_overcurrentShutdown,
	reg_limitation,
	reg_lowCurrentShutdown,
	reg_raw
} regMode_t;

typedef enum {
	reg_save_nop,
	reg_save_do,
	reg_save_ok,
	reg_save_nothing,
	reg_save_error
} regSave_t;

typedef enum {
	reg_crange_hi,
	reg_crange_auto
} regCrange_t;

typedef union __attribute__ ((packed)){
	struct{
	uint16_t s_limitation :1;
	uint16_t s_cRangeLoOverflow :1;
	uint16_t s_overheated :1;
	uint16_t s_calibrationEmpty :1;
	};
	uint16_t all;
} regStatus_t;

typedef union __attribute__ ((packed)){
	struct{
	uint16_t e_temperatureSensor :1;
	uint16_t e_temperatureSensorRef :1;
	uint16_t e_temperatureSensorShunt :1;
	uint16_t e_lowInputV1 :1;
	uint16_t e_lowInputV2 :1;
	uint16_t e_lowInputV3 :1;
	uint16_t e_lowInputV4 :1;
	uint16_t e_lowInputVg :1;
	uint16_t e_fan :1;
	uint16_t e_fanOvercurrent :1;
	};
	uint16_t all;
} regError_t;

typedef enum {
	v_none = 0,
	v_errorTemperatureSensor = 1,
	v_overheated = 2,
	v_lowInputVoltage = 3,
	v_reverseVoltage = 4,
	v_overCurrent = 5,
	v_timeShutdown = 6,
	v_lowCurrentShutdown = 7,
	v_request = 8
} disablecause_t;

typedef struct __attribute__ ((packed)){
	int32_t voltage;		///< [X_XXXXXX V]
	int32_t current;		///< [X_XXXXXX A]
	uint32_t power;			///< [X_XXXXXX Wt]
	int32_t resistance;		///< [X_XXXX Ohm]
	uint32_t time;			///< [X_XXX s]
	uint32_t capacity;		///< [X_XXX Ah]
	int16_t iFan;			///< [X_XXX A]
	int16_t input_v1;		///< [X_XXX V]
	int16_t input_v2;		///< [X_XXX V]
	int16_t input_v3;		///< [X_XXX V]
	int16_t input_v4;		///< [X_XXX V]
	int16_t input_vg;		///< [X_XXX V]
	int16_t temp_heatsink;	///< [X_X °С]
	int16_t temp_shunt;		///< [X_X °С]
	int16_t temp_ref;		///< [X_X °С]
	regStatus_t status;
	regError_t error;
	uint16_t disablecause;
	int32_t vadc;			///< [LSB]
	int32_t iadc;			///< [LSB]
} regState_t;

/******************************************************************************
 * Prototypes for the functions
 */
void regulatorConnTSK(void *pPrm);

bool reg_versionGet(regVersion_t *v);
bool reg_serialGet(uint32_t* sn);
bool reg_calibrationTimeGet(time_t* time);
bool reg_dacMaxValueGet(int32_t *val);

bool reg_getTarget(regTarget_t *target);
bool reg_voltageSet(int32_t uV);
bool reg_currentSet(int32_t uA);
bool reg_dacVoltageSet(int32_t lsb);
bool reg_dacCurrentSet(int32_t lsb);
bool reg_modeSet(regMode_t mode);
bool reg_timeSet(uint32_t ms);
bool reg_enableSet(bool state);
bool reg_enableGet(bool *state);
bool reg_wireResistanceSet(uint32_t r);					// X_XXXX Ohm
bool reg_saveSettingsSet(regSave_t save);
bool reg_saveSettingsGet(regSave_t *save);
bool reg_crangeSet(regCrange_t crange);
bool reg_crangeGet(regCrange_t* crange);
bool reg_vFilterSizeSet(uint16_t size);
bool reg_iFilterSizeSet(uint16_t size);
bool reg_vIntegrationSizeSet(uint16_t size);
bool reg_iIntegrationSizeSet(uint16_t size);

bool reg_getState(regState_t *state);

bool reg_setVoltagePoint(int32_t uV, uint8_t number);
bool reg_setMicroCurrentPoint(int32_t uA, uint8_t number);
bool reg_setCurrentPoint(int32_t uA, uint8_t number);

bool reg_modbusTunnelRequest(uint8_t* req, uint16_t* req_length);
bool reg_tcpModbusRequest(void** readdata, uint16_t* buflen);
bool reg_tcpModbusClosedConnection(void);
void reg_modbusTunnelEnable(bool enable);
bool reg_getremote(void);

#ifdef __cplusplus
}
#endif

#endif //uartTSK_H
/******************************** END OF FILE ********************************/
