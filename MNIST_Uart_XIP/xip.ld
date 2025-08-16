ENTRY(_start)

MEMORY
{
  XIP_FLASH (rx) : ORIGIN = 0x10000000, LENGTH = 8M
  SRAM (rwx)     : ORIGIN = 0x20000000, LENGTH = 512K
}

SECTIONS
{
  . = ORIGIN(XIP_FLASH);

  .text : {
    KEEP(*(.vectors))
    *(.text*)
    *(.rodata*)
  } > XIP_FLASH

  .data : {
    *(.data*)
  } > SRAM AT > XIP_FLASH

  .bss : {
    *(.bss*)
    *(COMMON)
  } > SRAM
}
