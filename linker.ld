ENTRY(_entry)

SECTIONS {
    . = 0x80100010;

    .init : {
        *(.init)
    }

    .text : {
        *(.text)
    }

    .data : {
        *(.data)
    }

    .bss : {
        __bss_start__ = .;
        *(.bss)
        *(COMMON)
        __bss_end__ = .;
    }

    . = ALIGN(4);
    _stack_top = 0x80900000;
}