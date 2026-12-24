/*!****************************************************************************
 * @file		prmSystemCallback.c
 * @author		d_el
 * @version		V1.0
 * @date		Dec 11, 2019
 * @brief
 */

/*!****************************************************************************
 * Include
 */
#include <string.h>
#include <stddef.h>
#include <version.h>
#include <imageheader.h>
#include "prmSystemCallback.h"

void getFwVer(Prm::Val<uint16_t>& prm, bool read, void *arg){
	(void)read;
	(void)arg;

	const imageHeader_t* bootheader = getBootImageHeader();
	switch(reinterpret_cast<uint32_t>(prm.getarg())){
		case 0:
			prm.val = bootheader->versionMajor;
			break;
		case 1:
			prm.val = bootheader->versionMinor;
			break;
		case 2:
			prm.val = bootheader->versionPach;
			break;
		case 3:
			prm.val = getVersionMajor();
			break;
		case 4:
			prm.val = getVersionMinor();
			break;
		case 5:
			prm.val = getVersionPatch();
			break;
	}
}

/******************************** END OF FILE ********************************/
