/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT Licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION:
    This helper function takes an array, an index, and a value, 
    and replaces the array element at the specified index with the passed value; 
    it also returns a bool_tean indicating whether the 
    operation was successful or not.
    
NOTES:
    Since this function is fairly small, 
    it's included in the header so the compiler can inline it.
*/

#pragma once

#include <include/stdlib/types.hpp>
#include <include/stdlib/array.hpp>

namespace shell
{
    template <typename Arr>
    inline constexpr bool_t append_char(Arr& buffer, 
                                        uint32_t& index,
                                        const char_t symbol) noexcept {
        if (index < buffer.size()) [[likely]] {
            buffer[index++] = symbol;
            return true;
        }
        return false;
    }
} // namespace shell
