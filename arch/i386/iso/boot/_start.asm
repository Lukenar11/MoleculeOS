;
; LICENSE:
;    Copyright (c) 2026 Lukenar11 (Luke Matthes)
;    MIT Licensed
;    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
;
; DESCRIPTION:
;    This file defines the entry point (_start) 
;    that is called by an external boot loader (GRUB).
;
;    This entry point initializes the GDT, the stack
;    and starts the kernel by calling 'kernel::platform_bootstrap'.
;
; NOTES:
;    The entry point must be named '_start', as GRUB expects it to be.
;

extern platform_bootstrap
extern _stack_bottom_
extern _stack_top_
global _start

%define DATA_SEGMENT_SELECTOR 0x10

section .multiboot
align 4

MB_MAGIC    equ 0x1BADB002
MB_FLAGS    equ 0x00000003
MB_CHECKSUM equ -(MB_MAGIC + MB_FLAGS)

dd MB_MAGIC
dd MB_FLAGS
dd MB_CHECKSUM

section .gdt
align 8

gdt_start:
    ; Null Descriptor
    dw 0x0000   ; Limit (bits 0..15)
    dw 0x0000   ; Base (bits 0..15)
    db 0x00     ; Base (bits 16..23)
    db 0x00     ; Access
    db 0x00     ; Flags + Limit (bits 16..19)
    db 0x00     ; Base (bits 24..31)

    ; Kernel Code Segment
    dw 0xFFFF   ; Limit (bits 0..15)
    dw 0x0000   ; Base (bits 0..15)
    db 0x00     ; Base (bits 16..23)
    db 0x9A     ; Access
    db 0xCF     ; Flags + Limit (bits 16..19)
    db 0x00     ; Base (bits 24..31)

    ; Kernel Data Segment
    dw 0xFFFF   ; Limit (bits 0..15)
    dw 0x0000   ; Base (bits 0..15)
    db 0x00     ; Base (bits 16..23)
    db 0x92     ; Access
    db 0xCF     ; Flags + Limit (bits 16..19)
    db 0x00     ; Base (bits 24..31)
gdt_end:

gdt_descriptor:
    dw gdt_end-gdt_start-1
    dd gdt_start

section .text

_start:
    cli

    lgdt [gdt_descriptor]

    mov ax, DATA_SEGMENT_SELECTOR
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    jmp 0x08:.flush

.flush:
    mov esp, _stack_top_
    jmp platform_bootstrap
    