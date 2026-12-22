/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT Licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION:
    C++ interface for the common 'IRQ handler', 
    which is called by 'isr_stub'.

    This function receives a complete 'Registers' structure and
    performs uniform exception processing, including diagnostic output
    and system halt.

NOTES:
    Some functions are placed in the header 
    because they are so small that the compiler can inline them.
*/

#pragma once

#include "idt/utils/isr_helpers.hpp"
#include "utils/regs.hpp"
#include "sys/halt.hpp"
#include "sys/panic.hpp"
#include <include/stdlib/console.hpp>

namespace
{
    inline constexpr void_t print_reg_dump(const char_t* label, 
                                         const uint32_t value) noexcept {
        stdlib::console::put_string(label);
        stdlib::console::put_hex(value);
    }
}

namespace kernel::idt::isr
{
    extern "C"
    void_t isr_handler(const Registers* reg_dump);
} // namespace kernel::isr
