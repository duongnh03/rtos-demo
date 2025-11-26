/* * Linker Script cho LM3S6965 (QEMU Default)
 * Flash: 256KB bắt đầu tại 0x00000000
 * RAM:   64KB  bắt đầu tại 0x20000000
 */

MEMORY
{
    FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 256K
    RAM (rwx)  : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
    /* Vector Table và Code đặt trong Flash */
    .text :
    {
        _text = .;
        KEEP(*(.isr_vector))
        *(.text*)
        *(.rodata*)
        
        /* Gom các section khởi tạo của compiler vào đây để tránh overlap */
        *(.init)
        *(.fini)
        
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* Dữ liệu khởi tạo (initialized data) copy từ Flash sang RAM */
    .data : AT(_etext)
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM

    /* Dữ liệu chưa khởi tạo (BSS) đặt trong RAM */
    .bss :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Định nghĩa biến 'end' cho hàm _sbrk của thư viện C */
    .heap :
    {
        . = ALIGN(8);
        PROVIDE(end = .);
        PROVIDE(_end = .);
    } > RAM

    /* Stack Pointer trỏ tới cuối RAM */
    _estack = ORIGIN(RAM) + LENGTH(RAM);
}