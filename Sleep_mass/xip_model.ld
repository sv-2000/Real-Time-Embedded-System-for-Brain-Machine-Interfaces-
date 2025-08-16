/* xip_model.ld */
SECTIONS
{
    .model_data (NOLOAD) :
    {
        KEEP(*(.model_data))
    } > XIP
}
