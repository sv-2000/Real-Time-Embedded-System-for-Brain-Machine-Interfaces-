/* xip_model.ld */
MEMORY
{
  XIP_FLASH (rx) : ORIGIN = 0x10000000, LENGTH = 8M
}

SECTIONS
{
    .model_data (NOLOAD) :
    {
        . = ALIGN(16);
        KEEP(*(.model_data))
    } > XIP_FLASH
}

/* xip_model.ld */
