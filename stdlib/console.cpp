/**
 * @brief Implements a high-level console output-system.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note 
 */


#include "include/stdlib/console.hpp"

#include <include/drivers/textout/types.hpp>
#include <include/stdlib/array.hpp>
#include <include/stdlib/string.hpp>


namespace
{
    using namespace stdlib;
    using namespace console;


    uint32_t cursor_x = 0;
    uint32_t cursor_y = 0;
        
    drivers::textout::Text_Cell cursor_cell = {};
    drivers::textout::Text_Output output_driver;


    /** 
     * @brief Casts a unsigned integer to a string.
     * 
     * @note The resulting digits are stored in reverse order.
     * 
     * @warning No bounds checking is performed. 
     *          If the buffer is too small, the output will be truncated.
     * 
     * @param buffer       casted integer
     * @param buffer_count size of `buffer`
     * @param value        integer for casting
     * 
     * @retval `NULL_POINTER`
     *          If the buffer is a `nullptr`
     * 
     * @retval `SUCCESS`
     *          default case
     */
    [[nodiscard]]
    _status_t 
    convert_uint_to_digits(_INOUT_ char_t* buffer,
                           _OUT_   uint32_t& buffer_count,
                           _IN_    uint32_t value) noexcept {
        _status_t status       = stdlib::Status::SUCCESS;
        uint32_t buffer_length = 0;
        const char_t null_char = '0';
        const uint32_t ten     = 10;

        buffer_count = 0;

        status = (_status_t)stdlib::string::get_length(buffer_length, buffer);

        if (status != stdlib::Status::SUCCESS) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
            goto cleanup;
        }

        while (value) [[likely]] {
            if (buffer_count >= buffer_length) {
                break;
            }

            buffer[buffer_count++] = null_char + (value % ten);
            value                 /= ten;
        }

    cleanup:
        return status;
    }


    /** 
     * @brief Casts a integer with 
     *        a specific base to a string (eg. base 10 -> Decimal).
     * 
     * @note The resulting digits are stored in reverse order.
     * 
     * @warning No bounds checking is performed. 
     *          If the buffer is too small, the output will be truncated.
     * 
     * @param buffer        casted integer
     * @param chars_written size of `buffer`
     * @param value         integer for casting
     * @param base          integer base
     * 
     * @retval `NULL_POINTER`
     *          If the buffer is a `nullptr` or the 
     *          base is not between 2 and 16.
     * 
     * @retval `INTERNAL_ERROR` 
     *          unknown internal error
     * 
     * @retval `SUCCESS`
     *          default case
     */
    [[nodiscard]]
    _status_t 
    convert_base_to_digits(_INOUT_ char_t* buffer,
                           _OUT_   uint32_t& chars_written,
                           _IN_    uint32_t value,
                           _IN_    const uint32_t base) noexcept {
        _status_t status         = stdlib::Status::SUCCESS;
        uint8_t converted_number = 0;
        uint32_t buffer_length   = 0;
        const char_t null_char   = '0';
        const char_t a           = 'A';
        const uint32_t ten       = 10;

        chars_written = 0;

        if (!buffer) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (value != 0) [[unlikely]] {
            status = (_status_t)stdlib::string::get_length(buffer_length, 
                                                           buffer);
            
            if (status != stdlib::Status::SUCCESS) [[unlikely]] {
                status = stdlib::Status::INTERNAL_ERROR;
                goto cleanup;
            }

            while (value) [[likely]] {
                if (chars_written >= buffer_length) {
                    break;
                }

                converted_number = value % base;

                if (converted_number < ten) {
                    buffer[chars_written++] = null_char + converted_number;
                }
                else {
                    buffer[chars_written++] = a + converted_number - ten;
                }

                value /= base;
            }
        }

    cleanup:
        return status;
    }


    /** 
     * @brief Outputs a integer to the terminal with 
     *        a specific number base (eg. base 10 -> Decimal). 
     * 
     * @warning Bases outside the range [2...16] are ignored.
     * 
     * @param value integer output
     * @param base  integer base
     * 
     * @retval `INVALID_PARAMETER`
     *          If the base is not between 2 and 16.
     * 
     * @retval `INTERNAL_ERROR`
     *          unknown internal error
     * 
     * @retval `SUCCESS`
     *          default case
     */
    [[nodiscard]]
    _status_t 
    put_base(_IN_ const uint32_t value, 
             _IN_ const uint32_t base) noexcept {
        _status_t status      = stdlib::Status::SUCCESS;
        uint32_t buffer_count = 0;
        stdlib::Array<char, 32> buffer;

        if (base < 2 || base > 16) [[unlikely]] {
            status = stdlib::Status::INVALID_PARAMETER;
            goto cleanup;
        }

        if (value == 0) [[unlikely]] {
            status = put_char('0');
            goto cleanup;
        }

        status = convert_base_to_digits(buffer.data(), 
                                        buffer_count, 
                                        value, 
                                        base);

        if (status == stdlib::Status::SUCCESS) [[unlikely]] {
            while (buffer_count--) [[likely]] {
                status = put_char(buffer[buffer_count]);

                if (status != stdlib::Status::SUCCESS) [[unlikely]] {
                    break;
                }
            }
        }

    cleanup:
        return status;
    }


    /** 
     * @brief Outputs a number with a specific base and prefix the terminal.
     * 
     * @param value number output
     *
     * @retval `INTERNAL_ERROR` 
     *          unknown internal error
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    [[nodiscard]]
    _status_t
    put_base_with_prefix(_IN_ const char_t* const prefix, 
                         _IN_ const uint32_t value,
                         _IN_ const uint32_t base) noexcept {
        _status_t status = put_string(prefix);

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            status = put_base(value, base);

            if (status == stdlib::Status::INVALID_PARAMETER) [[unlikely]] {
                status = stdlib::Status::INTERNAL_ERROR;
            }
        }

        if (status == stdlib::Status::INVALID_PARAMETER ||
            status == stdlib::Status::NULL_POINTER) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
        }

        return status;
    }


    /**
     * @brief Outputs `DELETE` at a specific position and 
     *        a new line if the screen width is reached.
     * 
     * @param symbol character output
     * 
     * @retval `INTERNAL_ERROR`
     *          If the char handling fails.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default Case.
     */
    [[nodiscard]]
    _status_t 
    handle_backspace() noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        if (cursor_x > 0) [[likely]] {
            cursor_x -= 1;

            cursor_cell.symbol = ' ';

            status = output_driver.set_symbol_at(cursor_x, 
                                                 cursor_y, 
                                                 cursor_cell);

            if (status != stdlib::Status::SUCCESS &&
                status != stdlib::Status::IO_ERROR) [[unlikely]] {
                status = stdlib::Status::INTERNAL_ERROR;
            }
        }

        return status;
    }


    /** 
     * Makes a cursor Jump to the next line.
     */
    void_t 
    new_line() noexcept {
        cursor_x =  0;
        cursor_y += 1;

        if (cursor_y >= output_driver.screen_height()) [[unlikely]] {
            reset();
        }
    }


    /**
     * @brief Outputs `TAB` at a specific position and 
     *        a new line if the screen width is reached.
     * 
     * @param symbol character output
     * 
     * @retval `INTERNAL_ERROR`
     *          If the char handling fails.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    [[nodiscard]]
    _status_t 
    handle_tab() noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        cursor_cell.symbol = ' ';

        for (size_t space = 0; space < 4 - (cursor_x % 4); space++) 
             [[likely]] {
            status = output_driver.set_symbol_at(cursor_x, 
                                                 cursor_y, 
                                                 cursor_cell);

            if (status != stdlib::Status::SUCCESS &&
                status != stdlib::Status::IO_ERROR) [[unlikely]] {
                status = stdlib::Status::INTERNAL_ERROR;
                break;
            }

            cursor_x += 1;

            if (cursor_x >= output_driver.screen_width()) [[unlikely]] {
                new_line();
            }
        }

        return status;
    }


    /**
     * @brief Outputs normal characters at a specific position and 
     *        a new line if the screen width is reached.
     * 
     * @param symbol character output
     * 
     * @retval `INTERNAL_ERROR`
     *          If the char handling fails.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    [[nodiscard]]
    _status_t 
    handle_normal_char(_IN_ const char_t symbol) noexcept {
        cursor_cell.symbol = symbol;

        _status_t status = output_driver.set_symbol_at(cursor_x, 
                                                       cursor_y, 
                                                       cursor_cell);

        if (status != stdlib::Status::SUCCESS &&
            status != stdlib::Status::IO_ERROR) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
        }

        cursor_x += 1;

        if (cursor_x >= output_driver.screen_width()) [[unlikely]] {
            new_line();
        }

        return status;
    }


    /** 
     * @brief Calculates all needed lines for a text output.
     * 
     * @param needed_lines count of needed lines
     * @param text         text for the line calculation
     */
    void_t 
    calculate_needed_lines(_OUT_ uint32_t& needed_lines, 
                           _IN_  const char_t* const text) noexcept {
        uint32_t x            = cursor_x;
        char_t symbol         = '\0';
        const char_t new_line = '\n';

        needed_lines = 1;

        for (size_t text_symbol = 0; text[text_symbol] != '\0'; text_symbol++) 
             [[likely]] {
            symbol = text[text_symbol];

            if (symbol == new_line) [[unlikely]] {
                needed_lines += 1;
                x             = 0;

                continue;
            }

            x += 1;

            if (x >= output_driver.screen_width()) [[unlikely]] {
                needed_lines += 1;
                x             = 0;
            }
        }
    }
} // namespace


namespace stdlib::console
{
    /** 
     * @brief Gets the X-coordinate of the cursor
     * 
     * @return cursor X-coordinate
     */        
    _API_ 
    [[nodiscard]]  
    uint32_t 
    get_cursor_x() noexcept {
        return cursor_x;
    }


    /** 
     * @brief Gets the Y-coordinate of the cursor
     * 
     * @return cursor Y-coordinate
     */   
    _API_ 
    [[nodiscard]]  
    uint32_t 
    get_cursor_y() noexcept {
        return cursor_y;
    }


    /**
     * @brief Gets the screen width.
     * 
     * @return width of the screen
     */
    _API_
    [[nodiscard]] 
    uint32_t
    screen_width() noexcept {
        return output_driver.screen_width();
    }


    /**
     * @brief Gets the screen height.
     * 
     * @return height of the screen
     */
    _API_
    [[nodiscard]] 
    uint32_t
    screen_height() noexcept {
        return output_driver.screen_height();
    }


    /** 
     * @brief Sets a new color for any other Terminal outputs.
     * 
     * @param background_color text background color (default black)
     * @param foreground_color text color(default light gray)
     */
    _API_ 
    void_t 
    set_text_color(_IN_ const Text_Color background_color,
                   _IN_ const Text_Color foreground_color)
                   noexcept {
        cursor_cell.background_color = background_color;
        cursor_cell.foreground_color = foreground_color;
    }


    /** 
     * @brief Sets a new cursor position.
     * 
     * @param x X-coordinate
     * @param y Y-coordinate
     * 
     * @retval `OUT_OF_BOUNCE`
     *          If the X or Y - coordinate value is out of range.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_ 
    _status_t
    set_cursor(_IN_ const uint32_t x, 
               _IN_ const uint32_t y) noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        if (x < output_driver.screen_width() &&
            y < output_driver.screen_height()) [[likely]] {
            cursor_x = x;
            cursor_y = y;
        }
        else [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
        }

        return status;
    }


    /**
     * @brief Clears the screen and resets the cursor.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `INTERNAL_ERROR`
     *          unknown internal error
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_
    _status_t 
    reset() noexcept {
        cursor_x = 0;
        cursor_y = 0;

        _status_t status = output_driver.fill_screen({});

        if (status == stdlib::Status::INVALID_PARAMETER) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
        }

        return status;
    }


    /** 
     * @brief Puts a signed integer.
     * 
     * @param value integer output
     *  
     * @retval `INTERNAL_ERROR`
     *          If the char handling fails.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default Case.
     */
    _API_ 
    _status_t 
    put_int(_IN_ int32_t value) noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        if (value < 0) {
            status = put_char('-');

            if (status == stdlib::Status::SUCCESS) [[likely]] {
                value  = static_cast<uint32_t>(-(value + 1)) + 1;
                status = put_uint(value);
            }
        }
        else {
            status = put_uint(value);
        }

        return status;
    }


    /** 
     * @brief Outputs a unsigned integer to the terminal.
     * 
     * @param value integer output
     * 
     * @retval `INTERNAL_ERROR`
     *          If the char handling fails.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default Case.
     */
    _API_
    _status_t 
    put_uint(_IN_ const uint32_t value) noexcept {
        _status_t status    = stdlib::Status::SUCCESS;
        uint32_t char_count = 0;
        stdlib::Array<char, 12> buffer;
        
        if (value == 0) [[unlikely]] {
            status = put_char('0');
            goto cleanup;
        }

        status = convert_uint_to_digits(buffer.data(), char_count, value);

        if (status != stdlib::Status::SUCCESS) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
        }
        else [[likely]] {
            while (char_count--) [[likely]] {
                status = put_char(buffer[char_count]);

                if (status != stdlib::Status::SUCCESS) [[unlikely]] {
                    break;
                }
            }
        }

    cleanup:
        return status;
    }


    /** 
     * @brief Outputs a hexadecimal number to the terminal.
     * 
     * @param value number output
     *
     * @retval `INTERNAL_ERROR` 
     *          unknown internal error
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_  
    _status_t
    put_hex(_IN_ const uint32_t value) noexcept {
        return put_base_with_prefix("0x", value, 16);
    }


    /** 
     * @brief Outputs a binary number to the terminal.
     * 
     * @param value number output
     *
     * @retval `INTERNAL_ERROR` 
     *          unknown internal error
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_   
    _status_t 
    put_bin(_IN_ const uint32_t value) noexcept {
        return put_base_with_prefix("0b", value, 2);
    }


    /** 
     * @brief Outputs the address of pointer to the 
     *        terminal in hexadecimal.
     * 
     * @param value address output
     *
     * @retval `INTERNAL_ERROR` 
     *          unknown internal error
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_  
    _status_t 
    put_ptr(_IN_ const uint32_t value) noexcept {
        return put_base_with_prefix("0x", value, 16);
    }


    /** 
     * @brief Outputs a character to the terminal.
     * 
     * @param symbol character output
     * 
     * @note Allows the special characters:
     * @note - `\r` -> Cursor jump to the line begin.
     * @note - `\b` -> Delete the last character.
     * @note - `\t` -> Outputs a TAB.
     * @note - `\n` -> Cursor jump to the next line.
     * @note - `\\"` -> Allows `"` as character output.
     * 
     * @retval `INTERNAL_ERROR`
     *          If the char handling fails.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default Case.
     */
    _API_ 
    _status_t 
    put_char(_IN_ const char_t symbol) noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        switch (symbol) {
        case '\r':
            cursor_x = 0;
            break;
        
        case '\b':
            status = handle_backspace();
            break;
        
        case '\t':
            status = handle_tab();
            break;
        
        case '\n':
            new_line();
            break;

        case '\0':
            break;
        
        default:
            status = handle_normal_char(symbol);
            break;
        }

        return status;
    }


    /** 
     * @brief Outputs a string to the terminal.
     * 
     * @param message string output
     * 
     * @note Allows the special characters:
     * @note - `\r` -> Cursor jump to the line begin.
     * @note - `\b` -> Delete the last character.
     * @note - `\t` -> Outputs a TAB.
     * @note - `\n` -> Cursor jump to the next line.
     * @note - `\\"` -> allows `"` in the string output
     * 
     * @retval `NULL_POINTER` 
     *          If the message is a `nullptr`.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the message is empty.
     *
     * @retval `INTERNAL_ERROR` 
     *          unknown error
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_ 
    _status_t
    put_string(_IN_ const char_t* const message) noexcept {
        _status_t status      = stdlib::Status::SUCCESS;
        uint32_t needed_lines = 0;

        if (!message) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (message[0] == '\0') [[unlikely]] {
            status = stdlib::Status::INVALID_PARAMETER;
            goto cleanup;
        }

        calculate_needed_lines(needed_lines, message);
        
        if (needed_lines > output_driver.screen_height() - cursor_y) 
            [[unlikely]] {
            reset();
        }

        for (size_t symbol = 0; message[symbol] != '\0'; symbol++) [[likely]] {
            status = put_char(message[symbol]);

            if (status != stdlib::Status::SUCCESS) {
                break;
            }
        }

    cleanup:
        return status;
    }
} // namespace stdlib::console
