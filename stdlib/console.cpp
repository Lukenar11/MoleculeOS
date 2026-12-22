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
     * Makes a cursor Jump to the next line.
     */
    void_t 
    new_line() noexcept {
        cursor_x = 0;
        cursor_y++;

        if (cursor_y >= output_driver.screen_height()) [[unlikely]] {
            reset();
        }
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
     * @retval `status::NULL_POINTER | status::flags::PARAM_A`
     *          If `buffer` is a `nullptr`
     *
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_D`
     *          If `base is not` between 2 and 16.
     * 
     * @retval `status::FAIL` 
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    [[nodiscard]]
    status_t 
    convert_base_to_digits(_INOUT_ char_t* buffer,
                           _OUT_   uint32_t& chars_written,
                           _IN_    uint32_t value,
                           _IN_    const uint32_t base) noexcept {
        status_t status          = status::SUCCESS;
        uint8_t converted_number = 0;
        uint32_t buffer_length   = 0;
        const char_t null_char   = '0';
        const char_t a           = 'A';
        const uint32_t ten       = 10;

        chars_written = 0;

        if (!buffer) [[unlikely]] {
            status = status::NULL_POINTER | status::flags::PARAM_A;
            goto cleanup;
        }

        if (base < 2 || base > 16) [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_D;
            goto cleanup;
        }

        if (value == 0) [[unlikely]] {
            status = status::SUCCESS;
            goto cleanup;
        }

        status = stdlib::string::get_length(buffer_length, buffer);
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;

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
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_B`
     *          If `base is not` between 2 and 16.
     * 
     * @retval `status::FAIL`
     *          Unknown Error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    [[nodiscard]]
    status_t 
    put_base(_IN_ const uint32_t value, 
             _IN_ const uint32_t base) noexcept {
        status_t status       = status::SUCCESS;
        uint32_t buffer_count = 0;
        stdlib::Array<char, 32> buffer;

        if (base < 2 || base > 16) [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_B;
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
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;
            goto cleanup;
        }

        while (buffer_count--) [[likely]] {
            status = put_char(buffer[buffer_count]);
            if (status != status::SUCCESS) [[unlikely]] {
                goto cleanup;
            }
        }

    cleanup:
        return status;
    }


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
     * @retval `status::NULL_POINTER | status::flags::PARAM_A`
     *          If the buffer is a `nullptr`.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    [[nodiscard]]
    status_t 
    convert_uint_to_digits(_INOUT_ char_t* buffer,
                           _OUT_   uint32_t& buffer_count,
                           _IN_    uint32_t value) noexcept {
        status_t status        = status::SUCCESS;
        uint32_t buffer_length = 0;
        const char_t null_char = '0';
        const uint32_t ten     = 10;

        buffer_count = 0;

        if (!buffer) [[unlikely]] {
            status = status::NULL_POINTER | status::flags::PARAM_A;
            goto cleanup;
        }

        status = stdlib::string::get_length(buffer_length, buffer);
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;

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
     * @brief Outputs `DELETE` at a specific position and 
     *        a new line if the screen width is reached.
     * 
     * @param symbol character output
     * 
     * @retval `status::FAIL`
     *          If the char_t handling fails.
     * 
     * @retval `status::SUCCESS`
     *          Default Case.
     */
    [[nodiscard]]
    status_t 
    handle_backspace() noexcept {
        status_t status = status::SUCCESS;

        if (cursor_x > 0) [[likely]] {
            cursor_x--;

            cursor_cell.symbol = ' ';

            status = (status_t)output_driver.set_symbol_at(cursor_x, 
                                                 cursor_y, 
                                                 cursor_cell);
            if (status != status::SUCCESS) [[unlikely]] {
                status = status::FAIL;
            }
        }

        return status;
    }


    /**
     * @brief Outputs `TAB` at a specific position and 
     *        a new line if the screen width is reached.
     * 
     * @param symbol character output
     * 
     * @retval `status::FAIL`
     *          If the char_t handling fails.
     * 
     * @retval `status::SUCCESS`
     *          Default Case.
     */
    [[nodiscard]]
    status_t 
    handle_tab() noexcept {
        status_t status = status::SUCCESS;

        cursor_cell.symbol = ' ';

        for (size_t puted_spaces = 0; 
             puted_spaces < 4 - (cursor_x % 4);
             puted_spaces++) [[likely]] {
            status = (status_t)output_driver.set_symbol_at(cursor_x, 
                                                     cursor_y, 
                                                     cursor_cell);
            if (status != status::SUCCESS) [[unlikely]] {
                status = status::FAIL;
                break;
            }

            cursor_x++;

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
     * @retval `status::FAIL`
     *          If the char_t handling fails.
     * 
     * @retval `status::SUCCESS` 
     *          Default Case.
     */
    [[nodiscard]]
    status_t 
    handle_normal_char(_IN_ const char_t symbol) noexcept {
        cursor_cell.symbol = symbol;

        status_t status = (status_t)output_driver.set_symbol_at(cursor_x, 
                                                          cursor_y, 
                                                          cursor_cell);
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;
            goto cleanup;
        }

        cursor_x++;

        if (cursor_x >= output_driver.screen_width()) [[unlikely]] {
            new_line();
        }

    cleanup:
        return status;
    }


    /** 
     * @brief Calculates all needed lines for a text output.
     * 
     * @note This function does not modify the cursor position.
     * 
     * @param needed_lines count of needed lines
     * @param text         text for the line calculation
     * 
     * @retval `status::NULL_POINTER | status::flags::PARAM_B`
     *          If `text` is a `nullptr`.
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_B`
     *          If `text` is empty.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    [[nodiscard]]
    status_t 
    calculate_needed_lines(_OUT_ uint32_t& needed_lines, 
                           _IN_  const char_t* const text) noexcept {
        status_t status     = status::SUCCESS;
        uint32_t x          = cursor_x;
        char_t symbol         = '\0';
        const char_t new_line = '\n';

        needed_lines = 1;

        if (!text) [[unlikely]] {
            needed_lines = 0;
            status       = status::NULL_POINTER | status::flags::PARAM_B;
            goto cleanup;
        }

        if (text[0] == '\0') [[unlikely]] {
            needed_lines = 0;
            status       = status::INVALID_PARAMETER | status::flags::PARAM_B;
            goto cleanup;
        }

        for (size_t text_char = 0; 
             text[text_char] != '\0';
             text_char++) [[likely]] {
            symbol = text[text_char];
            if (symbol == new_line) [[unlikely]] {
                needed_lines++;
                x ^= x;
                continue;
            }

            x++;
            if (x >= output_driver.screen_width()) [[unlikely]] {
                needed_lines++;
                x ^= x;
            }
        }

    cleanup:
        return status;
    }
} // namespace


namespace stdlib::console
{
    /** 
     * @brief Gets the X coordinate of the cursor
     * 
     * @return cursor X coordinate
     */        
    _API_ 
    [[nodiscard]] 
    uint32_t 
    get_cursor_x() noexcept {
        return cursor_x;
    }


    /** 
     * @brief Gets the Y coordinate of the cursor
     * 
     * @return cursor Y coordinate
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
     * @param x X coordinate
     * @param y Y coordinate
     */
    _API_ 
    void_t
    set_cursor(_IN_ const uint32_t x, 
               _IN_ const uint32_t y) noexcept {
        if (x < output_driver.screen_width() &&
            y < output_driver.screen_height()) [[likely]] {
            cursor_x = x;
            cursor_y = y;
        }
    }


    /**
     * @brief Clears the screen and resets the cursor.
     * 
     * @retval `status::FAIL`
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_
    status_t 
    reset() noexcept {
        cursor_x = 0;
        cursor_y = 0;

        status_t status = (status_t)output_driver.fill_screen({});
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;
        }

        return status;
    }


    /** 
     * @brief Puts a signed integer.
     * 
     * @param value integer output
     *  
     * @retval `status::FAIL`
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_ 
    status_t 
    put_int(_IN_ int32_t value) noexcept {
        status_t status = status::SUCCESS;

        if (value < 0) {
            status = put_char('-');
            if (status != status::SUCCESS) [[unlikely]] {
                goto cleanup;
            }

            value  = static_cast<uint32_t>(-(value + 1)) + 1;
            status = put_uint(value);
        }
        else {
            status = put_uint(value);
        }

    cleanup:
        return status;
    }


    /** 
     * @brief Outputs a unsigned integer to the terminal.
     * 
     * @param value integer output
     * 
     * @retval `status::FAIL`
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_
    status_t 
    put_uint(_IN_ const uint32_t value) noexcept {
        status_t status     = status::SUCCESS;
        uint32_t char_count = 0;
        stdlib::Array<char, 12> buffer;
        
        if (value == 0) [[unlikely]] {
            status = put_char('0');
            goto cleanup;
        }

        status = convert_uint_to_digits(buffer.data(), char_count, value);
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;
            goto cleanup;
        }

        while (char_count--) [[likely]] {
            status = put_char(buffer[char_count]);

            if (status != status::SUCCESS) [[unlikely]] {
                break;
            }
        }

    cleanup:
        return status;
    }


    /** 
     * @brief Outputs a hexadecimal number to the terminal.
     * 
     * @retval `status::FAIL`
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     * 
     * @param value number output
     */
    _API_  
    status_t
    put_hex(_IN_ const uint32_t value) noexcept {
        status_t status = status::SUCCESS;

        status = put_string("0x");
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;
        }
        else {
            status = put_base(value, 16);
            if (status == (status::INVALID_PARAMETER | 
                           status::flags::PARAM_B)) {
                status = status::FAIL;
            }
        }

        return status;
    }


    /** 
     * @brief Outputs a binary number to the terminal.
     * 
     * @retval `status::FAIL`
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     * 
     * @param value number output
     */
    _API_   
    status_t 
    put_bin(_IN_ const uint32_t value) noexcept {
        status_t status = status::SUCCESS;

        status = put_string("0b");
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;
        }
        else {
            status = put_base(value, 2);
            if (status == (status::INVALID_PARAMETER | 
                           status::flags::PARAM_B)) {
                status = status::FAIL;
            }
        }

        return status;
    }


    /** 
     * @brief Outputs the address of pointer to the 
     *        terminal in hexadecimal.
     * 
     * @retval `status::FAIL`
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     * 
     * @param value address output
     */
    _API_  
    status_t 
    put_ptr(_IN_ const uint32_t value) noexcept {
        status_t status = status::SUCCESS;

        status = put_string("0x");
        if (status != status::SUCCESS) [[unlikely]] {
            status = status::FAIL;
        }
        else {
            status = put_base(value, 16);
            if (status == (status::INVALID_PARAMETER | 
                           status::flags::PARAM_B)) {
                status = status::FAIL;
            }
        }

        return status;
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
     * @retval `status::FAIL`
     *          If the char_t puting fails.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_ 
    status_t 
    put_char(_IN_ const char_t symbol) noexcept {
        status_t status = status::SUCCESS;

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
     * @retval `status::NULL_POINTER` 
     *          If `message` is a `nullptr`.
     * 
     * @retval `status::INVALID_PARAMETER`
     *          If `message` is empty.
     *
     * @retval `status::FAIL` 
     *          Unknown error.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_ 
    status_t
    put_string(_IN_ const char_t* const message) noexcept {
        status_t status       = status::SUCCESS;
        uint32_t needed_lines = 0;

        if (!message) [[unlikely]] {
            status = status::NULL_POINTER;
            goto cleanup;
        }

        if (message[0] == '\0') [[unlikely]] {
            status = status::INVALID_PARAMETER;
            goto cleanup;
        }

        status = calculate_needed_lines(needed_lines, message);
        if (status != status::SUCCESS) [[unlikely]] {
            // The `PARAM_B` flag is changed to `PARAM_A`, 
            // so that the returned status code matches the method signature.
            
            if (status == (status::INVALID_PARAMETER | 
                           status::flags::PARAM_B)) {
                status = status::INVALID_PARAMETER;
            }
            else if (status == (status::NULL_POINTER | 
                                status::flags::PARAM_B)) {
                status = status::NULL_POINTER;
            }

            goto cleanup;
        }
        
        if (needed_lines > output_driver.screen_height() - cursor_y) 
            [[unlikely]] {
            reset();
        }

        for (size_t current_char = 0; 
             message[current_char] != '\0';
             current_char++) [[likely]] {
            status = put_char(message[current_char]);

            if (status != status::SUCCESS) {
                break;
            }
        }

    cleanup:
        return status;
    }
} // namespace stdlib::console
