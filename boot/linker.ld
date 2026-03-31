/* Demonware-OS Linker Script */
ENTRY(_start)

SECTIONS
{
    . = 1M;  /* Start at 1MB */
    
    .multiboot :
    {
        *(.multiboot_header)
    }
    
    .text :
    {
        *(.text)
        *(.rodata*)
    }
    
    .data :
    {
        *(.data)
    }
    
    .bss :
    {
        *(.bss)
        *(COMMON)
    }
    
    /DISCARD/ :
    {
        *(.eh_frame)
        *(.comment)
    }
}
