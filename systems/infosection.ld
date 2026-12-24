_header_magic = 0x38272585;

SECTIONS
{
  .imageheader (READONLY):
  {
    . = ALIGN(4);
    _imageheader_start = .;
    KEEP(*(.minimal_isr_vector))
    LONG(CALC_CRC);
    LONG(IMAGE_SIZE);
    LONG(ADDR(.imageheader)); /* Writes the exact start address of .imageheader */
    LONG(_header_magic);
    LONG(V_MAJOR);
    LONG(V_MINOR);
    LONG(V_PATCH);
    KEEP(*(.image_header_string))

    . = ALIGN(_exe_offset);
  } >FLASH =0xFF
}
