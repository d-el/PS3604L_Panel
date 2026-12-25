/*!****************************************************************************
 * @file		settingTSK.c
 * @author		d_el - Storozhenko Roman
 * @version		V1.1
 * @date		01.01.2016
 * @copyright	The MIT License (MIT). Copyright (c) 2020 Storozhenko Roman
 * @brief		This task create start screen
 */

/*!****************************************************************************
 * Include
 */
#include <FreeRTOS.h>
#include <task.h>
#include <lwip/netif.h>
#include <hal/enco.h>
#include <hal/ledpwm.h>
#include <hal/rtc.h>
#include <regulatorConnTSK.h>
#include <systemTSK.h>
#include "settingTSK.h"
#include "menuSystem.h"

using namespace Menu;

/*!****************************************************************************
 * @brief    set LCD Bright callback
 */
ItemState setBright(const MenuItem* m){
	(void)m;
	setLcdBrightness(Prm::brightness.val * 10);
	return ItemState{ true, "" };
}

/*!****************************************************************************
 * @brief    set LCD Bright callback
 */
ItemState updateDST(const MenuItem* m){
	(void)m;
	timezoneUpdate(Prm::timezone.val);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief    get RTC trim
 */
ItemState getRtcTrim(const MenuItem* m){
	(void)m;
	int16_t trim = 0;
	if(rtc_get_calibration(&trim)){
		Prm::rtctrim.val = trim;
		return ItemState { true, "" };
	}else{
		return ItemState { true, "Get trim error" };
	}
}

/*!****************************************************************************
 * @brief    set RTC trim
 */
ItemState setRtcTrim(const MenuItem* m){
	(void)m;
	if(rtc_set_calibration(Prm::rtctrim.val)){
		return ItemState { true, "" };
	}else{
		return ItemState { true, "Set trim error" };
	}
}

/*!****************************************************************************
 * @brief    Calibrate date select callback
 */
ItemState calibrDateSelect(const MenuItem* m){
	(void)m;
	time_t time = 0;
	reg_calibrationTimeGet(&time);
	Prm::utcTime.val = time;
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief    Calibrate date unselect callback
 */
ItemState calibrDateUnselect(const MenuItem* m){
	(void)m;

	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief    Calibrate date unselect callback
 */
ItemState setAcquisition(const MenuItem* m){
	(void)m;
	bool res = reg_vFilterSizeSet(Prm::vfilter.val);
	res = res & reg_iFilterSizeSet(Prm::ifilter.val);
	res = res & reg_vIntegrationSizeSet(Prm::vintegration.val);
	res = res & reg_iIntegrationSizeSet(Prm::iintegration.val);
	return ItemState { res, "Error setVintegration" };
}

/*!****************************************************************************
 * @brief    RTC select callback
 */
ItemState rtcSelect(const MenuItem* m){
	(void)m;
	Prm::utcTime.val = time(NULL);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief    RTC select callback
 */
ItemState rtcUnselect(const MenuItem* m){
	(void)m;
	rtc_setTimeUnix(Prm::utcTime.val);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief    setup regulator
 */
ItemState PrepareU(const MenuItem* m){
	static uint32_t pointU[4] = { 10'000, 6000'000, 24'000'000, 36'000'000 }; // uV
	Prm::point.val = m->arg;
	Prm::Ureal.val = pointU[Prm::point.val];
	Prm::Udac.val = 0;
	int32_t dacMaxValue = 0;
	bool result = reg_dacMaxValueGet(&dacMaxValue);
	if(result){
		Prm::Idac.val = dacMaxValue / 4;
		reg_dacCurrentSet(Prm::Idac.val);
		reg_dacVoltageSet(Prm::Udac.val);
		reg_modeSet(reg_raw);
		result = reg_enableSet(true); // After the targets
	}
	if(result){
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect" };
	}
}

/*!****************************************************************************
 * @brief    setup regulator
 */
ItemState PrepareMicroI(const MenuItem* m){
	static uint32_t pointI[4] = { 10, 950, 50000 }; // uA
	Prm::point.val = m->arg;
	Prm::Ireal.val = pointI[Prm::point.val];
	int32_t dacMaxValue = 0;
	bool result = reg_dacMaxValueGet(&dacMaxValue);
	if(result){
		Prm::Idac.val = dacMaxValue / 32;
		Prm::Udac.val = 0;
		reg_dacCurrentSet(Prm::Idac.val);
		reg_dacVoltageSet(Prm::Udac.val);
		reg_modeSet(reg_raw);
		result = reg_enableSet(true); // After the targets
	}
	if(result){
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect" };
	}
}

/*!****************************************************************************
 * @brief    setup regulator
 */
ItemState PrepareI(const MenuItem* m){
	static uint32_t pointI[4] = { 1000, 500'000, 2'200'000, 3'000'000 }; // uA
	Prm::point.val = m->arg;
	Prm::Ireal.val = pointI[Prm::point.val];
	int32_t dacMaxValue = 0;
	bool result = reg_dacMaxValueGet(&dacMaxValue);
	if(result){
		Prm::Udac.val = dacMaxValue / 4;
		Prm::Idac.val = 0;
		reg_dacCurrentSet(Prm::Idac.val);
		reg_dacVoltageSet(Prm::Udac.val);
		reg_modeSet(reg_raw);
		result = reg_enableSet(true); // After the targets
	}
	if(result){
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect" };
	}
}

/*!****************************************************************************
 * @brief    setup regulator
 */
ItemState PrepareWireResistance(const MenuItem* m){
	(void)m;
	reg_voltageSet(5000000);
	reg_currentSet(3000000);
	reg_modeSet(reg_limitation);
	bool regstate = reg_enableSet(true); // After the targets
	if(regstate){
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect" };
	}
}

/*!****************************************************************************
 * @brief    setup regulator
 */
ItemState prepareInfo(const MenuItem* m){
	(void)m;
	bool regstate = reg_serialGet(&Prm::reg_serial.val);
	if(regstate){
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect" };
	}
}

/*!****************************************************************************
 * @brief
 */
ItemState updateReg(const MenuItem* m){
	(void)m;
	regState_t regmeas;
	bool regstate = reg_getState(&regmeas);
	if(regstate){
		Prm::Iadc.val = regmeas.iadc;
		Prm::Uadc.val = regmeas.vadc;
		Prm::Umeas.val = regmeas.voltage;
		Prm::Imeas.val = regmeas.current;
		Prm::resistance = regmeas.resistance;
		Prm::input_v1 = regmeas.input_v1;
		Prm::input_v2 = regmeas.input_v2;
		Prm::input_v3 = regmeas.input_v3;
		Prm::input_v4 = regmeas.input_v4;
		Prm::input_vg = regmeas.input_vg;
		Prm::temp_heatsink = regmeas.temp_heatsink;
		Prm::temp_shunt = regmeas.temp_shunt;
		Prm::temp_ref = regmeas.temp_ref;
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect"};
	}
}

/*!****************************************************************************
 * @brief
 */
ItemState saveSettings(const MenuItem* m){
	(void)m;

	Prm::reg_save_settings.val = Prm::save_do;
	if(reg_saveSettingsSet(reg_save_do)){
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect"};
	}
}

/*!****************************************************************************
 * @brief
 */
ItemState updateSaveSettings(const MenuItem* m){
	(void)m;

	regSave_t save;
	if(reg_saveSettingsGet(&save)){
		Prm::reg_save_settings.val = save;
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect"};
	}
}

/*!****************************************************************************
 * @brief
 */
ItemState savePointU(const MenuItem* m){
	(void)m;
	reg_dacVoltageSet(Prm::Udac.val);
	reg_setVoltagePoint(Prm::Ureal.val, Prm::point.val);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief
 */
ItemState savePointMicroI(const MenuItem* m){
	(void)m;
	reg_dacVoltageSet(Prm::Udac.val);
	reg_setMicroCurrentPoint(Prm::Ireal.val, Prm::point.val);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief
 */
ItemState setCrange(const MenuItem* m){
	(void)m;
	reg_crangeSet(Prm::crange_set.val ? reg_crange_auto : reg_crange_hi);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief
 */
ItemState savePointI(const MenuItem* m){
	(void)m;
	reg_dacCurrentSet(Prm::Idac.val);
	reg_setCurrentPoint(Prm::Ireal.val, Prm::point.val);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief
 */
ItemState setWireresistanse(const MenuItem* m){
	(void)m;
	reg_wireResistanceSet(Prm::wirecompensateOnOff.val ? Prm::wireResistance.val : 0);
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief    NET pfUnselect
 */
ItemState netUpdate(const MenuItem* m){
	(void)m;
	netSettingUpdate();
	return ItemState { true, "" };
}

/*!****************************************************************************
 * @brief
 */
ItemState calibrExit(const MenuItem* m){
	(void)m;
	bool regstate = reg_enableSet(false);
	if(regstate){
		return ItemState { true, "" };
	}else{
		return ItemState { false, "error connect"};
	}
}

extern const MenuItem
m1,
	m11,
	m12,
		m120,
		m121,
		m122,
	m13,
		m130,
		m131,
		m132,
		m133,
			m1330,
			m1331,
			m1332,
			m1333,
			m1334,
	m14,
		m140,
		m141,
		m142,
			m1430,
			m1431,
			m1432,
			m1433,
			m1434,
			m1435,
	m15,
		m150,
		m151,
		m152,
		m153,
			m1530,
			m1531,
			m1532,
			m1533,
			m1534,
	m16,
		m160,
		m161,
		m162,
		m163,
		m164,
		m165,
		m166,
		m167,
		m168,
	m17,
		m170,
		m171,
		m172,
		m173,
	m18,
	m19,

m2,
	m20,
	m21,
	m22,
	m23,
		m230,
		m231,
		m232,
		m233,
		m234,
		m235,
	m24,
		m240,
		m241,
		m242,
		m243,
		m244,
		m245,
	m25,
		m250,
m3,
	m30,
	m31,
	m32,
	m33,
	m34,
	m35,
		m350,
		m351,
		m352,
		m353,
		m354,
m4,
m5,
	m50,
	m51,
	m52,
	m53,
	m54,
m6,
	m60,
	m61;

const MenuItem
m1("Regulator", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, &m2, nullptr, &m11),
	m11("cRange", &Prm::crange_set, true, 0, setCrange, nullptr, nullptr, updateReg, &m12, nullptr),
	m12("Wire", nullptr, false, 0, nullptr, PrepareWireResistance, calibrExit, nullptr, &m13, &m11, &m120),
		m120("Compensation", &Prm::wirecompensateOnOff, true, 0, setWireresistanse, nullptr, nullptr, updateReg, &m121, nullptr),
		m121("Wire", &Prm::wireResistance, true, 0, setWireresistanse, nullptr, nullptr, updateReg, &m122, &m120),
		m122("Res", &Prm::resistance, false, 0, nullptr, nullptr, nullptr, updateReg, nullptr, &m121),

	m13("Vmeter", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, &m14, &m12, &m130),
		m130("Point0", nullptr, true, 0, nullptr, PrepareU, calibrExit, nullptr, &m131, nullptr, &m1330),
		m131("Point1", nullptr, true, 1, nullptr, PrepareU, calibrExit, nullptr, &m132, &m130, &m1330),
		m132("Point2", nullptr, true, 2, nullptr, PrepareU, calibrExit, nullptr, &m133, &m131, &m1330),
		m133("Point3", nullptr, true, 3, nullptr, PrepareU, calibrExit, nullptr, nullptr, &m132, &m1330),
			m1330("Ureal", &Prm::Ureal, true, 0, savePointU, nullptr, nullptr, updateReg, &m1331, nullptr),
			m1331("DacU", &Prm::Udac, true, 0, savePointU, nullptr, nullptr, updateReg, &m1332, &m1330),
			m1332("AdcU", &Prm::Uadc, false, 0, savePointU, nullptr, nullptr, updateReg, &m1333, &m1331),
			m1333("AdcI", &Prm::Iadc, false, 0, savePointU, nullptr, nullptr, updateReg, &m1334, &m1332),
			m1334("Umeas", &Prm::Umeas, false, 0, savePointU, nullptr, nullptr, updateReg, nullptr, &m1333),

	m14("MicroAmeter", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, &m15, &m13, &m140),
		m140("Point1", nullptr, true, 0, nullptr, PrepareMicroI, calibrExit, nullptr, &m141, nullptr, &m1430),
		m141("Point2", nullptr, true, 1, nullptr, PrepareMicroI, calibrExit, nullptr, &m142, &m140, &m1430),
		m142("Point3", nullptr, true, 2, nullptr, PrepareMicroI, calibrExit, nullptr, nullptr, &m141, &m1430),
			m1430("Ireal", &Prm::Ireal, true, 0, savePointMicroI, nullptr, nullptr, updateReg, &m1431, nullptr),
			m1431("DacU", &Prm::Udac, true, 0, savePointMicroI, nullptr, nullptr, updateReg, &m1432, &m1430),
			m1432("AdcU", &Prm::Uadc, false, 0, nullptr, nullptr, nullptr, updateReg, &m1433, &m1431),
			m1433("AdcI", &Prm::Iadc, false, 0, nullptr, nullptr, nullptr, updateReg, &m1434, &m1432),
			m1434("Imeas", &Prm::Imeas, false, 0, nullptr, nullptr, nullptr, updateReg, &m1435, &m1433),
			m1435("cRange", &Prm::crange_set, true, 0, setCrange, nullptr, nullptr, updateReg, nullptr, &m1434),

	m15("Ameter", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, &m16, &m14, &m150),
		m150("Point0", nullptr, true, 0, nullptr, PrepareI, calibrExit, nullptr, &m151, nullptr, &m1530),
		m151("Point1", nullptr, true, 1, nullptr, PrepareI, calibrExit, nullptr, &m152, &m150, &m1530),
		m152("Point2", nullptr, true, 2, nullptr, PrepareI, calibrExit, nullptr, &m153, &m151, &m1530),
		m153("Point3", nullptr, true, 3, nullptr, PrepareI, calibrExit, nullptr, nullptr, &m152, &m1530),
			m1530("Ireal", &Prm::Ireal, true, 0, savePointI, nullptr, nullptr, updateReg, &m1531, nullptr),
			m1531("DacI", &Prm::Idac, true, 0, savePointI, nullptr, nullptr, updateReg, &m1532, &m1530),
			m1532("AdcU", &Prm::Uadc, false, 0, savePointI, nullptr, nullptr, updateReg, &m1533, &m1531),
			m1533("AdcI", &Prm::Iadc, false, 0, savePointI, nullptr, nullptr, updateReg, &m1534, &m1532),
			m1534("Imeas", &Prm::Imeas, false, 0, savePointI, nullptr, nullptr, updateReg, nullptr, &m1533),

	m16("Info", nullptr, false, 0, nullptr, prepareInfo, nullptr, nullptr, &m17, &m15, &m160),
		m160("Serial", &Prm::reg_serial, false, 0, nullptr, nullptr, nullptr, updateReg, &m161, nullptr),
		m161("V1", &Prm::input_v1, false, 0, nullptr, nullptr, nullptr, updateReg, &m162, &m160),
		m162("V2", &Prm::input_v2, false, 0, nullptr, nullptr, nullptr, updateReg, &m163, &m161),
		m163("V3", &Prm::input_v3, false, 0, nullptr, nullptr, nullptr, updateReg, &m164, &m162),
		m164("V4", &Prm::input_v4, false, 0, nullptr, nullptr, nullptr, updateReg, &m165, &m163),
		m165("VG", &Prm::input_vg, false, 0, nullptr, nullptr, nullptr, updateReg, &m166, &m164),
		m166("Ths", &Prm::temp_heatsink, false, 0, nullptr, nullptr, nullptr, updateReg, &m167, &m165),
		m167("Tsh", &Prm::temp_shunt, false, 0, nullptr, nullptr, nullptr, updateReg, &m168, &m166),
		m168("Tref", &Prm::temp_ref, false, 0, nullptr, nullptr, nullptr, updateReg, nullptr, &m167),

	m17("CalibrationTime", &Prm::utcTime, false, 0, nullptr, calibrDateSelect, calibrDateUnselect, nullptr, &m18, &m16, nullptr, clockEditor),

	m18("Acquisition", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, &m19, &m17, &m170),
		m170("vIntegration", &Prm::vintegration, true, 0, setAcquisition, nullptr, nullptr, nullptr, &m171, nullptr),
		m171("vFilter", &Prm::vfilter, true, 0, setAcquisition, nullptr, nullptr, nullptr, &m172, &m170),
		m172("iIntegration", &Prm::iintegration, true, 0, setAcquisition, nullptr, nullptr, nullptr, &m173, &m171),
		m173("iFilter", &Prm::ifilter, true, 0, setAcquisition, nullptr, nullptr, nullptr, nullptr, &m172),

	m19("Save", &Prm::reg_save_settings, true, 0, saveSettings, nullptr, nullptr, updateSaveSettings, nullptr, &m17, nullptr),

m2("Date&Time", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, &m3, &m1, &m20),
	m20("DateTime", &Prm::utcTime, true, 0, nullptr, rtcSelect, rtcUnselect, nullptr, &m21, nullptr, nullptr, clockEditor),
	m21("Time Zone", &Prm::timezone, true, 0, nullptr, nullptr, nullptr, nullptr, &m22, &m20),
	m22("DST", &Prm::dstOnOff, true, 0, nullptr, nullptr, nullptr, nullptr, &m23, &m21),
	m23("Start", nullptr, true, 0, nullptr, nullptr, updateDST, nullptr, &m24, &m22, &m230),
		m230("Mon", &Prm::DSTSMon, true, 0, nullptr, nullptr, nullptr, nullptr, &m231, nullptr),
		m231("Week", &Prm::DSTSWeek, true, 0, nullptr, nullptr, nullptr, nullptr, &m232, &m230),
		m232("Day", &Prm::DSTSDay, true, 0, nullptr, nullptr, nullptr, nullptr, &m233, &m231),
		m233("Hour", &Prm::DSTSHour, true, 0, nullptr, nullptr, nullptr, nullptr, &m234, &m232),
		m234("Min", &Prm::DSTSMin, true, 0, nullptr, nullptr, nullptr, nullptr, &m235, &m233),
		m235("Sec", &Prm::DSTSSec, true, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &m234),
	m24("End", nullptr, true, 0, nullptr, nullptr, updateDST, nullptr, &m25, &m23, &m240),
		m240("Mon", &Prm::DSTEMon, true, 0, nullptr, nullptr, nullptr, nullptr, &m241, nullptr),
		m241("Week", &Prm::DSTEWeek, true, 0, nullptr, nullptr, nullptr, nullptr, &m242, &m240),
		m242("Day", &Prm::DSTEDay, true, 0, nullptr, nullptr, nullptr, nullptr, &m243, &m241),
		m243("Hour", &Prm::DSTEHour, true, 0, nullptr, nullptr, nullptr, nullptr, &m244, &m242),
		m244("Min", &Prm::DSTEMin, true, 0, nullptr, nullptr, nullptr, nullptr, &m245, &m243),
		m245("Sec", &Prm::DSTESec, true, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &m244),
	m25("RTC Trim", nullptr, true, 0, nullptr, getRtcTrim, setRtcTrim, nullptr, nullptr, &m24, &m250),
		m250("Trim", &Prm::rtctrim, true, 0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),

m3("LAN", nullptr, true, 0, nullptr, nullptr, netUpdate, nullptr, &m4, &m2, &m30),
	m30("DHCP", &Prm::dhcpOnOff, true, 0, nullptr, nullptr, nullptr, nullptr, &m31, nullptr),
	m31("IP address", &Prm::ipadr, true, 0, nullptr, nullptr, nullptr, nullptr, &m32, &m30, nullptr, ipAddressEditor),
	m32("subnet mask", &Prm::netmask, true, 0, nullptr, nullptr, nullptr, nullptr, &m33, &m31, nullptr, ipAddressEditor),
	m33("gateway", &Prm::gateway, true, 0, nullptr, nullptr, nullptr, nullptr, &m34, &m32, nullptr, ipAddressEditor),
	m34("DNS IP", &Prm::dnsServip, true, 0, nullptr, nullptr, nullptr, nullptr, &m35, &m33, nullptr, ipAddressEditor),
	m35("Info", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &m34, &m350),
		m350("IP address", &Prm::currIpadr, false, 0, nullptr, nullptr, nullptr, nullptr, &m351, nullptr, nullptr, ipAddressEditor),
		m351("subnet mask", &Prm::currNetmask, false, 0, nullptr, nullptr, nullptr, nullptr, &m352, &m350, nullptr, ipAddressEditor),
		m352("gateway", &Prm::currGateway, false, 0, nullptr, nullptr, nullptr, nullptr, &m353, &m351, nullptr, ipAddressEditor),
		m353("DNS IP", &Prm::dnsServip, false, 0, nullptr, nullptr, nullptr, nullptr, &m354, &m352, nullptr, ipAddressEditor),
		m354("MAC address", &Prm::mac0, false, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &m353, nullptr, ipMacEditor),

m4("Bright", &Prm::brightness, true, 0, setBright, nullptr, nullptr, nullptr, &m5, &m3, nullptr),

m5("BeepVol", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, &m6, &m4, &m50),
	m50("Welcome/Shutdown", &Prm::bpWelcomeOnOff, true, 0, nullptr, nullptr, nullptr, nullptr, &m51, nullptr),
	m51("Key", &Prm::bpKeyOnOff, true, 0, nullptr, nullptr, nullptr, nullptr, &m52, &m50),
	m52("CcCv", &Prm::bpCcCvOnOff, true, 0, nullptr, nullptr, nullptr, nullptr, &m53, &m51),
	m53("ChargerFinish", &Prm::bpChFinOnOff, true, 0, nullptr, nullptr, nullptr, nullptr, &m54, &m52),
	m54("Error", &Prm::bpErrOnOff, true, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &m53),

m6("Tracking", nullptr, true, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &m5, &m60),
		m60("Mode", &Prm::trackingMode, true, 0, nullptr, nullptr, nullptr, nullptr, &m61, nullptr),
		m61("Port", &Prm::trackingPort, true, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &m60);

/*!****************************************************************************
 * @brief    Setting system task
 */
void settingTSK(void *pPrm){
	Disp& disp = *(Disp*)pPrm;
	run(disp, &m1);
	Prm::save_syssettings.val = Prm::save_do;
	selWindow(baseWindow);
	vTaskSuspend(NULL);
}

/******************************** END OF FILE ********************************/
