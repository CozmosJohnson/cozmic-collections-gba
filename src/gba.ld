OUTPUT_FORMAT("elf32-littlearm", "elf32-littlearm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    ROM   (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
    EWRAM (rwx) : ORIGIN = 0x02000000, LENGTH = 256K
    IWRAM (rwx) : ORIGIN = 0x03000000, LENGTH = 32K
}

SECTIONS
{
    .text : {
        KEEP(*(.gba_header))
        KEEP(*(.crt0))
        KEEP(*(.text.start))
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > ROM

    .ewram (NOLOAD) : ALIGN(4) {
        __ewram_start = .;
        *(.ewram)
        *(.ewram.*)
        . = ALIGN(4);
        __ewram_end = .;
    } > EWRAM

    __data_load = LOADADDR(.data);

    .data : ALIGN(4) {
        __data_start = .;
        *(.data*)
        . = ALIGN(4);
        __data_end = .;
    } > IWRAM AT > ROM

    .bss (NOLOAD) : ALIGN(4) {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > IWRAM

    /DISCARD/ : {
        *(.ARM.extab*)
        *(.ARM.exidx*)
    }
}
