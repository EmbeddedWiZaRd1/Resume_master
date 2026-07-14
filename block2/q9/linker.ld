SECTIONS
{
    . = 0x10000;

    .text :
    {
        *(.text*)
    }

    .rodata :
    {
        *(.rodata*)
    }

    .data :
    {
        *(.data*)
    }

    .shared_mem 0x5000 :
    {
        *(.shared_mem)
    }

    .bss :
    {
        *(.bss*)
    }
}