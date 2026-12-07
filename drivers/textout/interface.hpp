/**
 * @brief Defines the interface for VGA driver properties and 
 *        character-based screen output.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#pragma once

#include <include/stdlib/types.hpp>
#include <include/stdlib/sal.hpp>
#include <include/stdlib/status.hpp>


namespace drivers::textout
{
    struct Text_Output_Char;
} // namespace drivers::textout


namespace drivers::textout
{
    /**
     * @brief Defines the interface for text output backends.
     *
     * @details Must be implemented by the architecture-specific HAL.
     */
    class Interface {
    public:
        /**
         * @brief Initializes the driver.
         * 
         * @note It's declared as default.
         */
        _API_
        Interface() noexcept = default;


        /**
         * @brief Uninitializes the driver
         * 
         * @note It's declared as default.
         */
        _API_
        ~Interface() noexcept = default;


        /**
         * @brief Fills the screen with the specified symbol.
         *
         * @param filler_symbol Symbol used to fill the screen.
         */
        _API_ 
        [[nodiscard]]
        virtual
        status_t 
        fill_screen(_IN_ const Text_Output_Char& filler_symbol) noexcept = 0;


        /**
         * @brief Outputs a character with a special fore and background color.
         * 
         * @param x      X coordinate for the output
         * @param y      Y coordinate for the output
         * @param symbol character output with the colors
         */
        _API_ 
        [[nodiscard]]
        virtual
        status_t 
        set_symbol_at(_IN_ const uint32_t x,
                      _IN_ const uint32_t y,
                      _IN_ const Text_Output_Char& symbol) noexcept = 0;


        /**
         * @brief Get the char_t and his color that was output at the 
         *        entered coordinate.
         * 
         * @param symbol 
         * @param x      x coordinate of the outputted symbol
         * @param y      y coordinate of the outputted symbol
         *          
         * @retval outputted char_t with the colors
         */
        _API_
        [[nodiscard]]
        virtual
        const
        Text_Output_Char&
        get_symbol_at(_IN_  const uint32_t x,
                      _IN_  const uint32_t y) noexcept = 0;


        /**
         * @brief Gets the screen width.
         * 
         * @note Can be called without any driver initialisation.
         * 
         * @return width of the screen
         */
        _API_
        [[nodiscard]] 
        virtual
        uint32_t 
        screen_width() noexcept = 0;


        /**
         * @brief Gets the screen height.
         * 
         * @note Can be called without any driver initialisation.
         * 
         * @return height of the screen
         */
        _API_
        [[nodiscard]] 
        virtual
        uint32_t 
        screen_height() noexcept = 0;
    };
} // namespace drivers::textout
