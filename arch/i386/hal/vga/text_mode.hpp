/**
 * @brief Defines an Hardware Abstraction Layer (HAL) 
 *        for the text output driver.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The HAL supports VGA text-mode outputs (16 color 25x80 console).
 */


#pragma once

#include <include/drivers/text_output.hpp>

#include <include/stdlib/types.hpp>
#include <include/stdlib/sal.hpp>


namespace hal::vga
{
    /**
     * @brief Provides a VGA text-mode driver for screen output.
     * 
     * @details Implements character-based access to the 
     *          standard 80x25 VGA text buffer.
     * 
     * @details Supports writing individual characters, filling the screen, 
     *          reading cells from the screen content, and 
     *          converting between an abstract character representation and the
     *          low-level 16-bit VGA text mode format.
     */
    class Text_Mode : public drivers::textout::Interface {
    private:
        using Text_Output_Char = drivers::textout::Text_Output_Char;
        using Text_Mode_Color  = drivers::textout::Text_Output_Color;
        
        static constexpr uint32_t SCREEN_WIDTH  = 80;
        static constexpr uint32_t SCREEN_HEIGHT = 25;

        static constexpr uint32_t BLINK_MODE_SHIFT = 15;
        static constexpr uint32_t BACKGROUND_SHIFT = 12;
        static constexpr uint32_t FOREGROUND_SHIFT = 8;

        static constexpr uint16_t BLINK_MODE_MASK = 0x8000;
        static constexpr uint16_t BACKGROUND_MASK = 0x0007;
        static constexpr uint16_t FOREGROUND_MASK = 0x000F;
        static constexpr uint16_t SYMBOL_MASK     = 0x00FF;

        volatile uint16_t* const screen_buffer;
        const uint32_t screen_buffer_size;


        /**
         * @brief Converts the high-level character representation into the
         *        low-level 16-bit VGA text-mode format.
         *
         * @param buffer_entry Output VGA buffer entry.
         * @param symbol       Text-mode character representation with
         *                     foreground color, background color,
         *                     blink mode and symbol.
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::BACKGROUND_COLOR`
         *          If the background color value is out of range.
         * 
         * @retval `status::INVALID_PARAMETER | status::flags::FOREGROUND_COLOR`
         *          If the foreground color value is out of range.
         * 
         * @retval `status::SUCCESS`
         *          Default case.
         */
        [[nodiscard]]
        status_t
        assemble_buffer_entry(_OUT_ uint16_t& buffer_entry,
                              _IN_  const Text_Output_Char& symbol) noexcept;


        /**
         * @brief Converts the low-level 16-bit VGA text-mode format into a 
         *        high-level character representation.
         *
         * @param symbol VGA buffer entry.
         * 
         * @return Text-mode character representation with foreground color,
         *         background color, blink mode and symbol.
         */
        [[nodiscard]]
        const
        Text_Output_Char
        disassemble_buffer_entry(_IN_ const uint16_t symbol) noexcept;


    public:
        /**
         * @brief Initializes the VGA-textmode driver.
         */
        _API_
        Text_Mode() noexcept;


        /**
         * @brief Uninitializes the VGA-textmode driver
         * 
         * @note It's declared as default.
         */
        _API_
        ~Text_Mode() noexcept = default;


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
        fill_screen(_IN_ const Text_Output_Char& filler_symbol)
                    noexcept override;


        /**
         * @brief Outputs a character with a special fore and background color.
         * 
         * @param x      X coordinate for the output
         * @param y      Y coordinate for the output
         * @param color  character color
         * @param symbol character output with the colors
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
                      _IN_ const Text_Output_Char& symbol) noexcept override;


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
        const
        Text_Output_Char&
        get_symbol_at(_IN_  const uint32_t x,
                      _IN_  const uint32_t y) noexcept override;


        /**
         * @brief Gets the screen width.
         * 
         * @note Can be called without any driver initialisation.
         * 
         * @return width of the screen
         */
        _API_
        [[nodiscard]]
        uint32_t
        screen_width() noexcept override;


        /**
         * @brief Gets the screen height.
         * 
         * @note Can be called without any driver initialisation.
         * 
         * @return height of the screen
         */
        _API_
        [[nodiscard]]
        uint32_t
        screen_height() noexcept override;
    };
} // namespace hal::vga
