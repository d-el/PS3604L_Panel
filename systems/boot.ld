INCLUDE memory.ld

MEMORY
{
    FLASH (rx)      : ORIGIN = _boot_flash_start, LENGTH = _boot_flash_size
    RAM (xrw)       : ORIGIN = _ram_start, LENGTH = _ram_size
    CCMRAM (rw)     : ORIGIN = _ccmram_start, LENGTH = _ccmram_size
}

REGION_ALIAS("CODEMEM", RAM);
INCLUDE infosection.ld
INCLUDE common_cortexm.ld
