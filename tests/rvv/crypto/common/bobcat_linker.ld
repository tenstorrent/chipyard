ENTRY(_start)
MEMORY
{
    ram : ORIGIN = 0x80000000, LENGTH = 0x100000
}

SECTIONS
{
    .text : {
        *(.text.init)
        *(.text .text.*)
    } > ram

    .rodata : ALIGN(16) {
        *(.rodata .rodata.* .srodata .srodata.*)
    } > ram

    .data : ALIGN(64) {
        *(.data .data.* .sdata .sdata.*)
    } > ram

    .bss : ALIGN(16) {
        *(.sbss .sbss.* .bss .bss.* COMMON)
    } > ram
}
