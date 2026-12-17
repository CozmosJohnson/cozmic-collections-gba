OUTPUT_FORMAT("elf32-littlearm", "elf32-littlearm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    ROM   (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
    IWRAM (rwx) : ORIGIN = 0x03000000, LENGTH = 32K
}

SECTIONS
{
    .text 0x08000000 : {
        KEEP(*(.gba_header))
        . = 0xC0;
        KEEP(*(.text.start))
        *(.text*)
        *(.rodata*)
    } > ROM

    .data : {
        *(.data*)
    } > IWRAM AT > ROM

    .bss (NOLOAD) : {
        *(.bss*)
        *(COMMON)
    } > IWRAM
}

