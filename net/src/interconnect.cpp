/*!****************************************************************************
 * @file		interconnect.c
 * @author		d_el
 * @version		V1.0
 * @date		Oct 24, 2026
 * @copyright	License (MIT). Copyright (c) 2024 Storozhenko Roman
 * @brief
 */

/*!****************************************************************************
 * Include
 */
#include <stdbool.h>
#include "interconnect.h"
#include "lwipopts.h"
#include "lwip/timeouts.h"
#include "lwip/udp.h"
#include "lwip/dns.h"
#include "lwip/ip_addr.h"
#include "lwip/pbuf.h"
#include <prmSystem.h>
#include <plog.h>
#include "regulatorConnTSK.h"

#define LOG_LOCAL_LEVEL			P_LOG_WARN
#define INTR_SEND_PERIOD		50
#define INTR_RECV_TIMEOUT		70
#define INTR_LOOP_CLEARANCE		40

/*!****************************************************************************
 * MEMORY
 */
static const char *logTag = "INTR";
static struct udp_pcb* intr_pcb;
bool trackingEnabled;
bool readed;

/*!****************************************************************************
 *
 */
static void interconnect_timeout(void* arg){
	(void)arg;
	P_LOGD(logTag, "interconnect_timeout_timeout: Timeout, pbuf %p", arg);
	pbuf_free((struct pbuf*)arg);
	readed = false;
}

/*!****************************************************************************
 *
 */
static void interconnect_recv(void *arg, struct udp_pcb* pcb, struct pbuf *p, const ip_addr_t *addr, u16_t port){
	(void)arg;
	(void)pcb;
	(void)addr;
	if(	p != NULL && port == Prm::trackingPort.val
		&& p->len >= sizeof(interconnect_t)
		&& Prm::trackingMode.val == Prm::mask_trackingMode::slave)
	{
		interconnect_t* trk = (interconnect_t*)p->payload;
		Prm::trackingStatus.val = 1;
		bool regenable = false;
		reg_enableGet(&regenable);
		// Switch off before the change of the targets, switch on after it
		bool ready = true;
		if(regenable && !trk->enabled){
			ready = reg_enableSet(false);
		}
		if(ready){
			reg_currentSet(trk->current_set);
			reg_voltageSet(trk->voltage_set);
			reg_crangeSet((regCrange_t)trk->crange);
			if(!regenable && trk->enabled){
				reg_enableSet(true);
			}
		}
	}
	pbuf_free(p);
	readed = false;
}

/*!****************************************************************************
 *
 */
void interconnectTSK(void* pPrm){
	(void)pPrm;
	vTaskDelay(pdMS_TO_TICKS(3000));	// Initial delay

	intr_pcb = udp_new();
	if(intr_pcb == NULL){
		P_LOGE(logTag, "Error create intr_pcb");
	}
	err_t err = udp_bind(intr_pcb, IP_ADDR_ANY, Prm::trackingPort.val);
	if(err != ERR_OK){
		P_LOGE(logTag, "Error udp_bind bind");
		vTaskDelete(NULL);
	}

	while(1){
		TickType_t delay = INTR_LOOP_CLEARANCE;

		if(Prm::trackingMode.val == Prm::mask_trackingMode::master && readed == false){
			struct pbuf* p = pbuf_alloc(PBUF_TRANSPORT, sizeof(interconnect_t), PBUF_RAM);
			interconnect_t* trk = (interconnect_t*)p->payload;
			trk->protocolVersion = 0x01;
			regTarget_t target = {};
			bool result = reg_getTarget(&target);
			regCrange_t regCrange = reg_crange_hi;
			result &= reg_crangeGet(&regCrange);
			bool regenable = false;
			result &= reg_enableGet(&regenable);
			if(result){
				trk->voltage_set = target.voltage_set;
				trk->current_set = target.current_set;
				trk->time_set = target.time_set;
				trk->enabled = regenable;
				trk->crange = regCrange;
				udp_sendto(intr_pcb, p, IP_ADDR_BROADCAST, Prm::trackingPort.val);
				pbuf_free(p);
			}
			delay = INTR_SEND_PERIOD;
		}

		if(Prm::trackingMode.val == Prm::mask_trackingMode::slave && readed == false){
			struct pbuf* p = pbuf_alloc(PBUF_TRANSPORT, sizeof(interconnect_t), PBUF_RAM);
			sys_timeout((u32_t) INTR_RECV_TIMEOUT, interconnect_timeout, p);
			udp_recv(intr_pcb, interconnect_recv, p);
			readed = true;
			delay = INTR_RECV_TIMEOUT + 1;
		}

		if(Prm::trackingMode.val == Prm::mask_trackingMode::disable){
			Prm::trackingStatus.val = 0;
		}

		vTaskDelay(pdMS_TO_TICKS(delay));
	}
}

/******************************** END OF FILE ********************************/
