/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
    
DESCRIPTION:
    This class is the main terminal class, 
    which delivers a high-level UI for the user and uses the shell internally.

    The terminal draws ans updates the user cursor and 
    gives the shell char_t per char_t user inputs.
        
NOTES:
    Some methods are placed in the header 
    because they are so small that the compiler can inline them.
*/

#pragma once

#include <include/shell/interpreter.hpp>
#include <include/stdlib/types.hpp>
#include <include/stdlib/console.hpp>

namespace terminal
{
    class Terminal final {
    private:
        shell::Shell shell;

        void draw_cursor() noexcept;

    public:
        void init() noexcept;
        void step() noexcept;

        Terminal() noexcept = default;
        ~Terminal() noexcept = default;
    };
} // namespace terminal
