/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT Licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION: 
    This file defines the 'Command_Entry' structure used by the 
    shell interpreter to associate hashed command strings 
    with their corresponding handler functions. 
        
    Each entry contains a precomputed 32‑bit hash and a 
    function pointer that receives the parsed argument buffer.
     
NOTES: 
    The function pointer signature is designed to accept a 
    fixed-size 'stdlib::Array<char, 64>' 
    containing the parsed argument string, this avoid_ts dynamic memory usage.
*/

#pragma once

#include <include/stdlib/types.hpp>
#include <include/stdlib/array.hpp>

namespace shell
{
    struct Command_Entry final {
        uint32_t hash = 0;
        void_t (*function)(const stdlib::Array<char_t, 64>& args);
    };
} // namespace shell
