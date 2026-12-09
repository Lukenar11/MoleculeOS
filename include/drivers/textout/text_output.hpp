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
#   include <arch/i386/hal/vga/text_mode.hpp>


namespace
{
    using Text_Output_Backend = hal::Text_Mode;
}
#else
#   error Architecture is not supported!
#endif


namespace drivers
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
         * @param filler_symbol Symbol used to fill the screen.
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::PARAM_A`
         *          If the foreground or background color value is out of range.
         * 
         * @retval `status::SUCCESS`
         *          Default case.
         */
        _API_
        [[nodiscard]]
        status_t
        fill_screen(_IN_ const Text_Output_Cell& filler_symbol) noexcept;


        /**
         * @brief Outputs a character with a special fore and background color.
         * 
         * @param x      X coordinate for the output
         * @param y      Y coordinate for the output
         * @param color  character color
         * @param symbol character output with the colors
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::PARAM_A`
         *          If `x` is greater then or equal to the screen width.
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::PARAM_B`
         *          If `y` is greater then or equal to the screen height.
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::PARAM_C`
         *          If the foreground or background color value is out of range.
         * 
         * @retval `status::SUCCESS`
         *          Default Case.
         */
        _API_
        [[nodiscard]]
        status_t
        set_symbol_at(_IN_ const uint32_t x,
                      _IN_ const uint32_t y,
                      _IN_ const Text_Output_Cell& symbol) noexcept;


            /**
         * @brief Get the character and his color that was output at the 
         *        entered coordinate.
         * 
         * @param symbol outputted character with the color
         * @param x      x coordinate of the outputted symbol
         * @param y      y coordinate of the outputted symbol
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::PARAM_B`
         *          If `x` is greater or equal to the screen width.
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::PARAM_C`
         *          If `y` is greater or equal to the screen height.
         * 
         * @retval `status::SUCCESS`
         *          Default case.
         */
        _API_
        [[nodiscard]]
        status_t
        get_symbol_at(_OUT_ Text_Output_Cell& symbol,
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
        inline
        uint32_t
        screen_width() noexcept {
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
        inline
        uint32_t
        screen_height() noexcept {
            return Backend::screen_height();
        }
    };
} // namespace drivers
