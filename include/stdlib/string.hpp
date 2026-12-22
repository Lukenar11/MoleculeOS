/**
 * @brief Defines a library for basic string manipulation.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#pragma once

#include <include/stdlib/sal.hpp>
#include <include/stdlib/status.hpp>
#include <include/stdlib/types.hpp>


namespace stdlib::string
{
    /**
     * @brief Copys the content of a string part in another string.
     * 
     * @note The destination buffer must be at least `byte_size` bytes long.
     * 
     * @param destination pointer to destination-string
     * @param source      pointer to source-string
     * @param byte_size   string part char_t size
     * 
     * @retval `NULL_POINTER`
     *          If the destination or source is a `nullptr`.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the destination or source is empty.
     * 
     * @retval `TOO_SMAL`
     *          If the byte-size is too smal.
     * 
     * @retval `OVERFLOW`
     *          If the source-string does not fit into the destination buffer.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_ 
    [[nodiscard]]
    _status_t
    copy_part(_IN_ char_t* const destination_ptr,
              _IN_ const char_t* const source_ptr,
              _IN_ const uint32_t byte_size) noexcept;


    /**
     * @brief Copys the content of a string in another string.
     * 
     * @note The destination buffer must be large enough for the full string.
     * 
     * @param destination pointer to destination-string
     * @param source      pointer to source-string
     * 
     * @retval `NULL_POINTER`
     *          If the destination or source is a `nullptr`.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the destination or source is empty.
     * 
     * @retval `TOO_SMAL`
     *          If the byte-size is too smal.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    copy(_IN_ char_t* const destination_ptr, 
         _IN_ const char_t* const source_ptr) noexcept;


    /**
     * @brief Finds a specific symbol in a string and returns the position.
     * 
     * @param found_char the position of the found symbol
     * @param string     the string to search
     * @param symbol     the symbol to search for
     * 
     * @retval `NULL_POINTER`
     *          If the string is a `nullptr`.
     * 
     * @retval `NOT_FOUND`
     *          If the symbol was not found.
     * 
     * @retval `SUCCESS` 
     *          default case
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    find_char(_OUT_ const char_t*& found_char,
              _IN_  const char_t* const string, 
              _IN_  const int32_t symbol) noexcept;


    /**
     * @brief Gets the length of a string.
     * 
     * @param length the final string length. 
     * @param string the string for the length calculation.
     * 
     * @retval `NULL_POINTER`
     *          If the destination or source is a `nullptr`.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the destination or source is empty.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    get_length(_OUT_ uint32_t& length,
               _IN_  const char_t* const string) noexcept;


    /**
     * @brief Compares 2 different strings.
     * 
     * @param string_a pointer to string-a.
     * @param string_b pointer to string-b.
     * 
     * @retval `NULL_POINTER`
     *          If string-a or string-b is a `nullptr`.
     * 
     * @retval `LESS_THAN` 
     *          If string_a is less then string-b.
     * 
     * @retval `GREATER_THAN` 
     *          If string-a is greater then string-b.
     * 
     * @retval `EQUAL_TO`
     *          If string-a and string-b are identical.
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    compare(_IN_ const char_t* const string_a, 
            _IN_ const char_t* const string_b) noexcept;


    /**
     * @brief Converts a string to an negative or non negative integer.
     * 
     * @param value  converted value.
     * @param string string for converting.
     * 
     * @retval `NULL_POINTER`
     *          If the string is a `nullptr`.
     * 
     * @retval `INVALID_PARAMETER`
     *          If one or more char/chars in the string is not a valid value.
     * 
     * @retval `EMPTY`
     *          If the string is empty.
     * 
     * @retval `OVERFLOW`
     *          If the string triggers an overflow.
     * 
     * @retval `BUFFER_UNDERFLOW`
     *          If the string triggers an underflow.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_
    [[nodiscard]]
    _status_t 
    to_int(_OUT_ int32_t& value,
           _IN_  const char_t* string) noexcept;


    /**
     * @brief Shows if a number is a digit.
     * 
     * @param symbol the symbol to check
     * 
     * @retval `true` if `symbol` is a digit.
     * @retval `false` if `symbol` is not a digit.
     */
    _API_ 
    [[nodiscard]]
    bool_t 
    is_digit(_IN_ const int32_t symbol) noexcept;
} // namespace stdlib::string
