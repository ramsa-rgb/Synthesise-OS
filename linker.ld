ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x00008000, LENGTH = 64M
}

SECTIONS
{
    . = 0x00008000;

    .text : {
        *(.text._start)
        *(.text*)
    } > RAM

    .rodata : {
        *(.rodata*)
    } > RAM

    .data : {
        *(.data*)
    } > RAM

    _end = .;
    _stack = 0x02800000;
}