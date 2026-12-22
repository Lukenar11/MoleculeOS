/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT Licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION:
    Each function corresponds to a specific hardware interrupt line 
    of the Programmable Interrupt Controller (PIC).

NOTES:
    Each function corresponds to a specific hardware interrupt line 
    of the 'Programmable Interrupt Controller' (PIC).

    The internal implementation is located in 'isr.asm'.
*/

#pragma once

namespace kernel::idt::isr
{
    extern "C" {
        void_t isr_0();   // Divide Error
        void_t isr_1();   // Debug
        void_t isr_2();   // NMI
        void_t isr_3();   // Breakpoint
        void_t isr_4();   // Overflow
        void_t isr_5();   // Bound Range Exceeded
        void_t isr_6();   // Invalid Opcode
        void_t isr_7();   // Device Not Available
        void_t isr_8();   // Double Fault (dangerous)
        void_t isr_9();   // Coprocessor Segment Overrun
        void_t isr_10();  // Invalid TSS (error code)
        void_t isr_11();  // Segment Not Present (error code)
        void_t isr_12();  // Stack Fault (dangerous)
        void_t isr_13();  // General Protection Fault (error code)
        void_t isr_14();  // Page Fault (dangerous without paging)
        void_t isr_15();  // Reserved (custom panic)
        void_t isr_16();  // x87 FP Exception
        void_t isr_17();  // Alignment Check (error code, often unsupported)
        void_t isr_18();  // Machine Check
        void_t isr_19();  // SIMD FP Exception
        void_t isr_20();  // Virtualization Exception
        void_t isr_21();  // Control Protection Exception
        void_t isr_22();  // Reserved (unused)
        void_t isr_23();  // Reserved (unused)
        void_t isr_24();  // Reserved (unused)
        void_t isr_25();  // Reserved (unused)
        void_t isr_26();  // Reserved (unused)
        void_t isr_27();  // Reserved (unused)
        void_t isr_28();  // Reserved (unused)
        void_t isr_29();  // Reserved (unused)
        void_t isr_30();  // Reserved (unused)
        void_t isr_31();  // Reserved (unused)
    }
} // namespace kernel::isr
