MEMORY
{
    FLASH(rx): ORIGIN = 0X00000000, LENGTH = 64K /* page 23 EFM322_datasheet */
    SRAM(rwx): ORIGIN = 0X20000000, LENGTH = 8K  /* page 23 EFM322_datasheet */
}
SECTIONS
{
    .text :
    {
        *(.isr_vector)
        *(.text)
        *(.rodata)
        . = ALIGN(4);
        _endOfText = .;
    }>FLASH AT>FLASH

    .data :
    {
        _startOfData = .;
        *(.data)
        . = ALIGN(4);
        _endOfData = .;
    }>SRAM AT>FLASH
    
    data_load_start = LOADADDR(.data);
    .bss :
    {
        _startOfBss = .;
        *(.bss)
        . = ALIGN(4);
        _endOfBss = .;
    }>SRAM

    stackptr = . + 0x1000;
}