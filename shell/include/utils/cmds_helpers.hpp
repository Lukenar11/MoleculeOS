/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION:
    This file contains a few helper functions 
    that are used by the shell command implementations.

NOTES:
    Since some functions are quite small, they are intentionally placed in the
    header so that the compiler can inline them more easily.
*/

#pragma once

#include "utils.hpp"
#include <include/stdlib/console.hpp>
#include <include/stdlib/types.hpp>
#include <include/stdlib/array.hpp>
#include <include/stdlib/string.hpp>
#include <include/kernel/filesys.hpp>

namespace shell::commands
{
    struct Parsed_File_Name final {
        stdlib::Array<char_t, kernel::filesys::max_name_length() + 1> name;
        stdlib::Array<char_t, kernel::filesys::max_format_length() + 1> format;
        stdlib::Array<char_t, 32> error;
    };

    inline void_t print_command_error(const char_t* error_message) noexcept {
        stdlib::console::set_text_color(stdlib::console::Text_Color::BLACK,
                                        stdlib::console::Text_Color::YELLOW);

        stdlib::console::put_string(error_message);

        stdlib::console::set_text_color(stdlib::console::Text_Color::BLACK,
                                        stdlib::console::Text_Color::LIGHT_GREY);
    }

    inline void_t command_end() noexcept {
        stdlib::console::put_char('\n');
        stdlib::console::put_char('\n');
    }

    Parsed_File_Name& parse_filename(const stdlib::Array<char_t, 64>& args) noexcept;
} // namespace shell::commands
