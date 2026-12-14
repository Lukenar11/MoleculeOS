/**
 * copyright: Copyright (c) 2026 Lukenar11 (Luke Matthes)              
 * license:   https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * author:    Lukenar11 (Luke Matthes)                                 
 */


ENTRY(_start)


SECTIONS 
{
    . = 1024 * 1024;

    .multiboot : {
        KEEP(*(.multiboot))
    }

    .text : { 
        *(.text*) 
    }

    .rodata : { 
        *(.rodata*) 
    }

    .data : { 
        *(.data*) 
    }

    .gdt : {
        *(.gdt*)
    }
    
    .bss : { 
        *(.bss*) 
        *(COMMON) 

        . = ALIGN(16);
        _stack_bottom_ = .;
        . += 16 * 1024;
        _stack_top_ = .;

        . = ALIGN(16);
        _heap_start_ = .;
        . += 2048 * 1024;
        _heap_end_ = .;
    }
}
