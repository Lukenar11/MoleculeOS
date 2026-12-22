/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT Licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
    
DESCRIPTION:
    This file implements the kernel panic routine, which is used to
    report fatal system errors and halt execution in a controlled way.

    The panic function associates the char_t pointer it receives as a parameter 
    with an entry in the 'exception_names' table reserved for kernel panics;
    it then triggers an interrupt reserved for this purpose,
    which calls 'isr_handler' via the IDT.

NOTES:
*/

#include "sys/panic.hpp"

#include "idt/utils/isr_helpers.hpp"
#include "sys/interrupts.hpp"

namespace kernel::sys
{
    void_t panic(const char_t* message) noexcept {
        idt::isr::exception_names[CUSTOM_PANIC_INTERRUPT] = const_cast<char_t*>(message);
        trigger_interrupt(CUSTOM_PANIC_INTERRUPT);
    }
} // namespace kernel::sys
