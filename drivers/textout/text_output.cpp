/**
 * @brief Implements an driver for colored text-outputs.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#include "include/drivers/textout/text_output.hpp"


namespace drivers::textout
{
    /**
     * @brief Sanitizes a text cell by replacing unsupported color values.
     *
     * @param symbol_was_sanitized indicator whether 
     *                             any color value was replaced
     * @param symbol               Text cell to sanitize.
     *
     * @return sanitized text cell
     */
    [[nodiscard]]
    Text_Cell 
    Text_Output::sanitize_symbol(_OUT_ bool_t& symbol_was_sanitized, 
                                 _IN_ Text_Cell symbol) noexcept {
        const 
        uint32_t 
        foreground_color = static_cast<uint32_t>(symbol.foreground_color);

        const 
        uint32_t 
        background_color = static_cast<uint32_t>(symbol.background_color);
        
        symbol_was_sanitized = false;

        if (foreground_color > Backend::max_supported_foreground_color()) 
            [[unlikely]] {
            symbol.foreground_color = Text_Color::LIGHT_GREY;
            symbol_was_sanitized    = true;
        }

        if (background_color > Backend::max_supported_foreground_color()) 
            [[unlikely]] {
            symbol.background_color = Text_Color::BLACK;
            symbol_was_sanitized    = true;
        }

        return symbol;
    }


    /**
     * @brief Detects whether a backend error should be classified as an
     *        I/O error.
     *
     * @param status               current status
     * @param symbol_was_sanitized indicator whether the symbol is sanitized
     *
     * @return `true`/`false`
     */
    [[nodiscard]]
    bool_t
    Text_Output::is_io_error(_IN_ const stdlib::Status status, 
                             _IN_ const bool_t symbol_was_sanitized) noexcept {
        bool_t io_error_occurred = false;

        if (status != stdlib::Status::SUCCESS && symbol_was_sanitized) {
            io_error_occurred = true;
        }

        return io_error_occurred;
    }



    /**
     * @brief Fills the screen with the specified symbol.
     *
     * @param symbol Symbol used to fill the screen.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_
    [[nodiscard]]
    stdlib::status_t
    Text_Output::fill_screen(_IN_ Text_Cell symbol) noexcept {
        stdlib::status_t status     = stdlib::Status::SUCCESS;
        bool_t symbol_was_sanitized = false;

        symbol = sanitize_symbol(symbol_was_sanitized, symbol);
        status = driver_backend.fill_screen(symbol);

        if (is_io_error(status, symbol_was_sanitized)) [[unlikely]] {
            status = stdlib::Status::IO_ERROR;
        }

        return status;
    }


    /**
     * @brief Outputs a character with a special fore and background color.
     * 
     * @param x      X-coordinate for the output
     * @param y      Y-coordinate for the output
     * @param symbol character output with the colors
     * 
     * @retval `OUT_OF_BOUNCE`
     *          If the X or Y - coordinate value is out of range.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `IO_ERROR`
     *          If the symbol could not be displayed.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_
    [[nodiscard]]
    stdlib::status_t
    Text_Output::set_symbol_at(_IN_ const uint32_t x,
                               _IN_ const uint32_t y,
                               _IN_ Text_Cell symbol) noexcept {
        stdlib::status_t status = stdlib::Status::SUCCESS;

        if (x >= Backend::screen_width() || 
            y >= Backend::screen_height()) [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
        }
        else [[likely]] {
            bool_t symbol_was_sanitized = false;

            symbol = sanitize_symbol(symbol_was_sanitized, symbol);
            status = driver_backend.set_symbol_at(x, y, symbol);

            if (is_io_error(status, symbol_was_sanitized)) [[unlikely]] {
                status = stdlib::Status::IO_ERROR;
            }
        }

        return status;
    }


    /**
     * @brief Get the character and his color that was output at the 
     *        entered coordinate.
     * 
     * @param x X-coordinate of the outputted symbol
     * @param y Y-coordinate of the outputted symbol
     * 
     * @retval `OUT_OF_BOUNCE`
     *          If the X or Y - coordinate value is out of range.
     * 
     * @retval `SUCCESS`
     *          default case
     *          
     * @retval outputted character with the colors
     */
    _API_
    [[nodiscard]]
    stdlib::status_t
    Text_Output::get_symbol_at(_OUT_ Text_Cell& symbol,
                               _IN_  const uint32_t x,
                               _IN_  const uint32_t y) noexcept {
        stdlib::status_t status = stdlib::Status::SUCCESS;

        symbol = {};

        if (x >= Backend::screen_width() || 
            y >= Backend::screen_height()) [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
        }
        else [[likely]] {
            symbol = driver_backend.get_symbol_at(x, y);
        }

        return status;
    }


    /**
     * @brief Gets the screen width.
     * 
     * @note Can be called without any driver initialisation.
     * 
     * @return width of the screen
     */
    _API_
    [[nodiscard]]
    static
    uint32_t
    Text_Output::screen_width() noexcept {
        return Backend::screen_width();
    }


    /**
     * @brief Gets the screen height.
     * 
     * @note Can be called without any driver initialisation.
     * 
     * @return height of the screen
     */
    _API_
    [[nodiscard]]
    static
    uint32_t
    Text_Output::screen_height() noexcept {
        return Backend::screen_height();
    }
} // namespace drivers::textout
