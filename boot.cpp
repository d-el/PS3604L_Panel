/******************************************************************************
 * @file		boot.cpp                                                      *
 * @author		Storozhenko Roman - D_EL                                      *
 * @version		V1.1                                                          *
 * @date		13.02.2025                                                    *
 * @brief		Bootloader                                                    *
 * @copyright	The MIT License (MIT). Copyright (c) 2025 Storozhenko Roman   *
******************************************************************************/

/*!****************************************************************************
* Include
*/
#include <string.h>
#include <stdio.h>
#include <hal/clock.h>
#include <hal/flash.h>
#include <hal/crc32.h>
#include <hal/cm4.h>
#include <imageheader.h>
#include <version.h>

static bool checkProgram(const uint8_t* addr);

__attribute__((section(".image_header_string"), used))
const char __header_string[32] = "PS3604LPboot" " " VERSION_STR;

/*!****************************************************************************
* @brief    main function
*/
int main(void){
	clock_init();
	crc32_init();

	const uint8_t* main_flash_start = getImageStartAddress();
	const uint8_t* fwstorage_flash_start = getStorageStartAddress();
	size_t fwstorage_flash_size = getStorageSize();

	const imageHeader_t* imageMainHeader = (imageHeader_t*)main_flash_start;
	const imageHeader_t* storageImageHeader = (imageHeader_t*)fwstorage_flash_start;

	bool upgrade = false;

	if(checkProgram(fwstorage_flash_start)){
		const imageHeader_t* h = (storageImageHeader->lma == getBootImageHeader()->lma) ? imageMainHeader : getBootImageHeader();
		if(checkProgram((uint8_t*)h)){
			if(h->versionMajor != storageImageHeader->versionMajor ||
				h->versionMinor != storageImageHeader->versionMinor ||
				h->versionPach != storageImageHeader->versionPach ||
				h->valueCRC != storageImageHeader->valueCRC){
				upgrade = true;
			}
		}else{
			upgrade = true;
		}
	}

	if(upgrade){
		flash_unlock();

		// Erase flash
		uint8_t* eraseEnd = (uint8_t*)storageImageHeader->lma + (storageImageHeader->lma == getBootImageHeader()->lma ? getBootSize() : getImageSize());
		flash_erase((uint8_t*)storageImageHeader->lma, eraseEnd);

		// Write Flash
		flash_write(storageImageHeader->lma, (void*)fwstorage_flash_start, storageImageHeader->size);

		// Check
		if(checkProgram(main_flash_start)){ // Verify main firmware
			// Erase storage
			flash_erase((uint8_t*)fwstorage_flash_start, (uint8_t*)fwstorage_flash_start + fwstorage_flash_size);
		}

		flash_lock();
	}

	if(checkProgram(main_flash_start)){
		cm4_executeprogram((uint32_t*)main_flash_start);
	}
	while(1);
	return 0;
}

/*!****************************************************************************
 * @brief
 */
static bool checkProgram(const uint8_t* addr){
	const imageHeader_t* imageHeader = (imageHeader_t*)addr;
	if(imageHeader->magic != getHeaderMagic()){
		return false;
	}
	if(imageHeader->size == 0){
		return false;
	}

	imageHeader_t header = *imageHeader;
	header.valueCRC = 0;
	header.size = 0;
	uint32_t crc = crc32_posix(&header, sizeof(header), true);
	crc = crc32_posix(addr + sizeof(header), imageHeader->size - sizeof(header), false);
	return imageHeader->valueCRC == crc;
}

/******************************** END OF FILE ********************************/
