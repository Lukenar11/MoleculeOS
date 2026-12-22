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
    fixed-size 'stdlib::Array<char_t, 64>' 
    containing the parsed argument string, this avoid_ts dynamic memory usage.
*/

#include "utils/shell_helpers.hpp"
