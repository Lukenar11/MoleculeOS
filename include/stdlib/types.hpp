/**
 * @brief Defines fixed width integer types and type limits constants.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note Don't use standard data types, always use the types from this library.
 */


#pragma once


using int8_t  = signed char;
using int16_t = signed short;
using int32_t = signed int;

using uint8_t  = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;

using char_t   = char;
using bool_t   = bool;
using anyptr_t = void;

#ifdef _ARCHITECTURE_I386_
using diff_t = int32_t;
using size_t = uint32_t;
#else
#   error Architecture is not supported!
#endif

using address_t = size_t;
using void_t    = anyptr_t;


static_assert(sizeof(int8_t)  == 1, "'int8_t' is not 1 Byte long!");
static_assert(sizeof(int16_t) == 2, "'int16_t' is not 2 Bytes long!");
static_assert(sizeof(int32_t) == 4, "'int32_t' is not 4 Bytes long!");

static_assert(sizeof(uint8_t)  == 1, "'uint8_t' is not 1 Byte long!");
static_assert(sizeof(uint16_t) == 2, "'uint16_t' is not 2 Bytes long!");
static_assert(sizeof(uint32_t) == 4, "'uint32_t' is not 4 Bytes long!");

#ifdef _ARCHITECTURE_I386_
static_assert(sizeof(diff_t) == 4, "'diff_t' is not 2 Bytes long!");
static_assert(sizeof(size_t) == 4, "'size_t' is not 4 Bytes long!");
#endif


namespace stdlib
{
    constexpr int8_t INT8_MIN   = 0x80;
    constexpr int16_t INT16_MIN = 0x8000;
    constexpr int32_t INT32_MIN = 0x8000'0000;

    constexpr uint8_t UINT8_MIN   = 0x00;
    constexpr uint16_t UINT16_MIN = 0x0000;
    constexpr uint32_t UINT32_MIN = 0x0000'0000;

    constexpr int8_t INT8_MAX   = 0x7F;
    constexpr int16_t INT16_MAX = 0x7FFF;
    constexpr int32_t INT32_MAX = 0x7FFF'FFFF;

    constexpr uint8_t UINT8_MAX   = 0xFF;
    constexpr uint16_t UINT16_MAX = 0xFFFF;
    constexpr uint32_t UINT32_MAX = 0xFFFF'FFFF;

    constexpr char_t CHAR_MAX = static_cast<char_t>(INT8_MAX);
    constexpr char_t CHAR_MIN = static_cast<char_t>(INT8_MIN);

#ifdef _ARCHITECTURE_I386_
    constexpr diff_t DIFF_MIN = static_cast<diff_t>(INT32_MIN);
    constexpr size_t SIZE_MIN = static_cast<size_t>(UINT32_MIN);

    constexpr diff_t DIFF_MAX = static_cast<diff_t>(INT32_MAX);
    constexpr size_t SIZE_MAX = static_cast<size_t>(UINT32_MAX);
#endif

    constexpr size_t ADDRESS_MAX = static_cast<size_t>(SIZE_MAX);
    constexpr size_t ADDRESS_MIN = static_cast<size_t>(SIZE_MIN);
} // namespace stdlib
