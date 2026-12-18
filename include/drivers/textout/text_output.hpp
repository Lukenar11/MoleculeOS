/**
 * @brief Defines an driver for colored text-outputs.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#pragma once

#ifdef _ARCHITECTURE_I386_
#   include "arch/i386/drivers/vga/text_mode.hpp"


namespace
{
    using Text_Output_Backend = drivers::vga::Text_Mode;
} // namespace
#else
#   error Architecture is not supported!
#endif


namespace drivers::textout
{
    /**
     * @brief Provides a driver for screen output.
     * 
     * @details Supports writing individual characters, filling the screen & 
     *          reading cells from the screen content.
     */
    class Text_Output final {
    private:
        using Backend = Text_Output_Backend;

        Backend driver_backend;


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
        sanitize_symbol(_OUT_ bool_t& symbol_was_sanitized, 
                        _IN_  const Text_Cell symbol) noexcept;


        [[nodiscard]]
        bool_t
        is_io_error(_IN_ const stdlib::Status status, 
                    _IN_ const bool_t symbol_was_sanitized) noexcept;

    
    public:
        /**
         * @brief Initializes the driver.
         * 
         * @note It's declared as default.
         */
        Text_Output() noexcept = default;


        /**
         * @brief Uninitializes the driver.
         * 
         * @note It's declared as default.
         */
        ~Text_Output() noexcept = default;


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
        _status_t
        fill_screen(_IN_ Text_Cell symbol) noexcept;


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
         *          default Case
         */
        _API_
        [[nodiscard]]
        _status_t
        set_symbol_at(_IN_ const uint32_t x,
                      _IN_ const uint32_t y,
                      _IN_ Text_Cell symbol) noexcept;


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
        _status_t
        get_symbol_at(_OUT_ Text_Cell& symbol,
                      _IN_  const uint32_t x,
                      _IN_  const uint32_t y) noexcept;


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
        screen_width() noexcept;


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
        screen_height() noexcept;
    };
} // namespace drivers::textout
