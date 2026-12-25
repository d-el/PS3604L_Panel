/*!****************************************************************************
 * @file		httpServerTSK.c
 * @author		d_el - Storozhenko Roman
 * @version		V1.0
 * @date		06.09.2017
 * @copyright	The MIT License (MIT). Copyright (c) 2017 Storozhenko Roman
 * @brief		HTTP Server
 */

/*!****************************************************************************
 * Include
 */
#include "stdio.h"
#include "stdbool.h"
#include "stddef.h"
#include "string.h"
#include "assert.h"
#include "regulatorConnTSK.h"
#include "regulatorPrivate.h"
#include <plog.h>

#define LOG_LOCAL_LEVEL P_LOG_INFO

/*!****************************************************************************
 * MEMORY
 */
static char *logTag = "reg_tcpModbusRequest";

typedef struct __attribute__((packed)){
	uint16_t transactionIdentifier;
	uint16_t ProtocolIdentifier;
	uint16_t Length;
	uint8_t UnitIdentifier;
}MBAPheader_t;

typedef struct __attribute__((packed)){
	MBAPheader_t MBAPheader;
	uint8_t PDU[253/*PDU*/ + 2/*reserve expansion for CRC*/];
}tcpModbusPacket_t;

tcpModbusPacket_t tcpModbusPacket;

typedef struct __attribute__((packed)){
	MBAPheader_t MBAPheader;
	uint8_t function;
	uint8_t code;
}tcpModbusException_t;

#define MODBUS_GATEWAY_NO_RESPONSE	0x0B // Gateway target device failed to respond

/*!****************************************************************************
 * @brief	Check that the whole request is received and it fits the buffer together with CRC
 */
static bool isRequestValid(const void* data, uint16_t size){
	const size_t headerLen = offsetof(MBAPheader_t, UnitIdentifier);
	const size_t lenMin = 2; // Unit identifier and function code
	const size_t lenMax = sizeof(tcpModbusPacket_t) - headerLen - 2/*CRC*/;
	MBAPheader_t header;

	if(size < sizeof(header)){
		return false;
	}
	memcpy(&header, data, sizeof(header));
	uint16_t len = __builtin_bswap16/*ntoh*/(header.Length);
	return len >= lenMin && len <= lenMax && len <= size - headerLen;
}

bool reg_tcpModbusRequest(void** readdata, uint16_t* buflen){
	if(!isRequestValid(*readdata, *buflen)){
		P_LOGW(logTag, "wrong request (%"PRIu16")", *buflen);
		*buflen = 0; // No response
		return false;
	}
	reg_modbusTunnelEnable(true);
	if(LOG_LOCAL_LEVEL >= P_LOG_DEBUG){
		plog_hexdumpcolumn(*readdata, *buflen, 32);
	}
	memcpy(&tcpModbusPacket.MBAPheader, *readdata, sizeof(MBAPheader_t));
	uint16_t len = __builtin_bswap16/*ntoh*/(tcpModbusPacket.MBAPheader.Length);
	memcpy(&tcpModbusPacket, *readdata, offsetof(MBAPheader_t, UnitIdentifier) + len);

	if(reg_modbusTunnelRequest((uint8_t*)&tcpModbusPacket.MBAPheader.UnitIdentifier, &len)){
		size_t lentowrite = 6 + len;
		tcpModbusPacket.MBAPheader.Length = __builtin_bswap16(len);
		P_LOGD(logTag, "send response to client (%"PRIu16")", lentowrite);
		if(LOG_LOCAL_LEVEL >= P_LOG_DEBUG){
			plog_hexdumpcolumn(&tcpModbusPacket, lentowrite, 32);
		}
		*readdata = (void*)&tcpModbusPacket;
		*buflen = lentowrite;
	}else{
		// Not in tcpModbusPacket, a late answer of the regulator can be written there
		static tcpModbusException_t exception;
		const uint8_t *request = *readdata;
		memcpy(&exception.MBAPheader, request, sizeof(MBAPheader_t));
		exception.MBAPheader.Length = __builtin_bswap16(3/*UnitIdentifier, function, code*/);
		exception.function = request[sizeof(MBAPheader_t)] | 0x80;
		exception.code = MODBUS_GATEWAY_NO_RESPONSE;
		*readdata = (void*)&exception;
		*buflen = sizeof(exception);
	}
	return true;
}

bool reg_tcpModbusClosedConnection(void){
	if(reg_getremote()){
		reg_enableSet(false);
		reg_modbusTunnelEnable(false);
	}
	return true;
}

/******************************** END OF FILE ********************************/
