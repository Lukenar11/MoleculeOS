/**
 * @brief Implements a library for basic string manipulation.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#include "include/stdlib/string.hpp"


namespace
{
    using namespace stdlib;
    using namespace string;


    /**
     * @brief Validates the parameters for the most class methods.
     * 
     * @param destination pointer to validate
     * @param source      pointer to validate
     * 
     * @retval `NULL_POINTER`
     *          If the destination or source is a `nullptr` is empty.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the destination or source is a `nullptr` is empty.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    [[nodiscard]]
    _status_t
    validate_destination_and_source(_IN_ const char_t* const destination,
                                    _IN_ const char_t* const source) noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        if (!destination) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (!source) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }
        
        if (source[0] == '\0') [[unlikely]] {
            status = stdlib::Status::INVALID_PARAMETER;
        }

    cleanup:
        return status;
    } 
} // namespace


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
    copy_part(_IN_ char_t* const destination,
              _IN_ const char_t* const source,
              _IN_ const uint32_t byte_size) noexcept {
        _status_t status = stdlib::Status::SUCCESS;
        uint32_t byte   = 0;

        status = validate_destination_and_source(destination, source);

        if (status == stdlib::Status::SUCCESS) [[unlikely]] {
            if (destination == source) [[unlikely]] {
                status = stdlib::Status::SUCCESS;
                goto cleanup;
            }

            if (byte_size <= 1) [[unlikely]] {
                status = stdlib::Status::TOO_SMALL;
                goto cleanup;
            }

            while (byte + 1 < byte_size && source[byte] != '\0') [[likely]] {
                destination[byte] = source[byte];
                byte             += 1;
            }

            if (source[byte] == '\0') [[unlikely]] {
                status = stdlib::Status::OVERFLOW;
            }
            else [[likely]] {
                destination[byte] = '\0';
            }
        }

    cleanup:
        return status;
    }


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
    copy(_IN_ char_t* const destination, 
         _IN_ const char_t* const source) noexcept {
        _status_t status = validate_destination_and_source(destination, 
                                                           source);

        if (status == stdlib::Status::SUCCESS) [[unlikely]] {
            if (destination == source) [[unlikely]] {
                status = stdlib::Status::SUCCESS;
            }
            else [[likely]] {
                size_t index = 0;

                while (source[index] != '\0') [[likely]] {
                    destination[index] = source[index];
                    index             += 1;
                }

                destination[index] = '\0';
            }
        }

        return status;
    }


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
              _IN_  const int32_t symbol) noexcept {
        _status_t status = stdlib::Status::NOT_FOUND;

        found_char = nullptr;

        if (!string) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
        }
        else [[likely]] {
            for (size_t index = 0; string[index] != '\0'; index++) [[likely]] {
                if (string[index] == static_cast<char>(symbol)) {
                    found_char = &string[index];
                    status     = stdlib::Status::SUCCESS;

                    break;
                }
            }
        }

        return status;
    }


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
               _IN_  const char_t* const string) noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        length = 0;

        if (!string) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (string[0] == '\0') [[unlikely]] {
            status = stdlib::Status::INVALID_PARAMETER;
            goto cleanup;
        }

        while (string[length] != '\0') [[likely]] {
            length += 1;
        }

    cleanup:
        return status;
    }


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
            _IN_ const char_t* const string_b) noexcept {
        _status_t status      = stdlib::Status::EQUAL_TO;
        uint32_t symbol_index = 0;

        if (!string_a) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (!string_b) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (string_a == string_b) [[unlikely]] {
            status = stdlib::Status::EQUAL_TO;
        }
        else [[likely]] {
            while (string_a[symbol_index] != '\0' && 
                   string_a[symbol_index] == string_b[symbol_index]) 
                   [[likely]] {
                symbol_index += 1;
            }

            if (string_a[symbol_index] < string_b[symbol_index]) {
                status = stdlib::Status::LESS_THAN;
            } 
            else if (string_a[symbol_index] > string_b[symbol_index]) {
                status = stdlib::Status::GREATER_THAN;
            }
            else {
                status = stdlib::Status::EQUAL_TO;
            }
        }

    cleanup:
        return status;
    }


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
           _IN_  const char_t* string) noexcept {
        _status_t status             = stdlib::Status::SUCCESS;
        uint32_t string_length       = 0;
        bool_t is_negative           = false;
        uint32_t limit               = 0;
        uint32_t digit               = 0;
        uint32_t magnitude           = 0;
        const uint32_t ten           = 10;
        const uint32_t ascii_0       = '0';
        const uint32_t int32_min_abs = stdlib::INT32_MAX + 1u;

        value = 0;

        if (!string) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        status = get_length(string_length, string);

        if (status != stdlib::Status::SUCCESS) [[unlikely]] {
            goto cleanup;
        }

        if (string_length == 0) [[unlikely]] {
            status = stdlib::Status::EMPTY;
            goto cleanup;
        }

        if (string[0] == '-') {
            is_negative = true;
            string     += 1;

            if (string_length <= 1) [[unlikely]] {
                status = stdlib::Status::EMPTY;
                goto cleanup;
            }

            limit = int32_min_abs;
        }
        else {
            is_negative = false;
            limit       = stdlib::INT32_MAX;
        }

        for (size_t symbol = 0; string[symbol] != '\0'; symbol++) [[likely]] {
            if (!is_digit(string[symbol])) [[unlikely]] {
                status = stdlib::Status::INVALID_PARAMETER;
                goto cleanup;
            }

            digit = static_cast<uint32_t>(string[symbol] - ascii_0);

            if (magnitude > limit / ten ||
                (magnitude == limit / ten && digit > limit % ten)) 
                [[unlikely]] {
                if (is_negative) {
                    status = stdlib::Status::UNDERFLOW;
                }
                else {
                    status = stdlib::Status::OVERFLOW;
                }

                goto cleanup;
            }

            magnitude = magnitude * ten + digit;
        }

        if (is_negative) {
            if (magnitude == int32_min_abs) {
                value = INT32_MIN;
            }
            else {
                value = -static_cast<int32_t>(magnitude);
            }
        }
        else {
            value = static_cast<int32_t>(magnitude);
        }

    cleanup:
        return status;
    }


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
    is_digit(_IN_ const int32_t symbol) noexcept {
        return symbol >= '0' && symbol <= '9';
    }
} // namespace stdlib::string
