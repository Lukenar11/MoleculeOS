/**
 * @brief Defines an interface for text-output driver backends.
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


namespace drivers::textout
{
    template<typename T, typename Func>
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
         * @brief Destroys the driver instance.
         * 
         * @note It's declared as default.
         */
        _API_
        ~Interface() noexcept = default;


        /**
         * @brief Fills the screen with the specified symbol.
         *
         * @param symbol Symbol used to fill the screen.
         */
        _API_ 
        [[nodiscard]]
        virtual
        stdlib::status_t 
        fill_screen(_IN_ const T& symbol) noexcept = 0;


        /**
         * @brief Outputs a character with a special fore and background color.
         * 
         * @param x      X-coordinate for the output
         * @param y      Y-coordinate for the output
         * @param symbol character output with the colors
         */
        _API_ 
        [[nodiscard]]
        virtual
        stdlib::status_t 
        set_symbol_at(_IN_ const uint32_t x,
                      _IN_ const uint32_t y,
                      _IN_ const T& symbol) noexcept = 0;


        /**
         * @brief Get the character and his color that was output at the 
         *        entered coordinate.
         * 
         * @param x X-coordinate of the outputted symbol
         * @param y Y-coordinate of the outputted symbol
         *          
         * @retval outputted character with the colors
         */
        _API_
        [[nodiscard]]
        virtual
        T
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
        static
        uint32_t
        screen_width() noexcept {
            return Func::screen_width();
        };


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
        screen_height() noexcept {
            return Func::screen_height();
        }


        /**
         * @brief Gets the hardware-supported background color mask.
         *
         * @note Can be called without any driver initialization.
         *
         * @return hardware-supported background color mas
         */
        _API_
        [[nodiscard]]
        static
        uint32_t
        max_supported_background_color() noexcept {
            return Func::max_supported_background_color();
        }


        /**
         * @brief Gets the hardware-supported foreground color mask.
         *
         * @note Can be called without any driver initialization.
         *
         * @return hardware-supported foreground color mas
         */
        _API_
        [[nodiscard]]
        static
        uint32_t
        max_supported_foreground_color() noexcept {
            return Func::max_supported_foreground_color();
        }
    };
} // namespace drivers::textout
