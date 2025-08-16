/* Define an output section for .extflash data */
SECTIONS
{
    .extflash :
    {
        KEEP(*(.extflash))
    } > QSPI
}
