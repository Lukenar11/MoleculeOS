/**
 * @brief Defines an simple VGA colored text-output driver 
 *        (16 color 25x80 console).
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The driver is used as hardware-backend for the text-output driver.
 */


#pragma once

#include <include/drivers/textout/interface.hpp>
#include <include/drivers/textout/types.hpp>
#include <include/stdlib/types.hpp>
#include <include/stdlib/sal.hpp>


namespace drivers::vga
{
    class Text_Mode : public drivers::textout::Interface<drivers::textout::Text_Cell, 
                                                         Text_Mode> {
    private:
        using Text_Cell = drivers::textout::Text_Cell;


        static constexpr uint32_t SCREEN_WIDTH  = 80;
        static constexpr uint32_t SCREEN_HEIGHT = 25;

        static constexpr size_t SCREEN_BUFFER_SIZE = SCREEN_HEIGHT * 
                                                     SCREEN_WIDTH;

        static constexpr uint32_t BACKGROUND_SHIFT = 12;
        static constexpr uint32_t FOREGROUND_SHIFT = 8;

        static constexpr uint16_t BACKGROUND_MASK = 0x0007;
        static constexpr uint16_t FOREGROUND_MASK = 0x000F;
        static constexpr uint16_t SYMBOL_MASK     = 0x00FF;

        enum class Buffer_Entry_Color : uint16_t;

        volatile uint16_t* const screen_buffer;

        
        template <typename TA, typename TB>

        /**
         * @brief Converts a color value into another color value representation.
         *
         * @tparam `TA` Source color enumeration type.
         * @tparam `TB` Target color enumeration type.
         *
         * @param color color value representation to convert
         *
         * @retval `INVALID_PARAMETER`
         *          If the input color value is not part of the 
         *          supported mapping.
         *
         * @retval `SUCCESS`
         *          default case
         */
        [[nodiscard]]
        stdlib::status_t
        convert_color(_INOUT_ uint16_t& color) noexcept;


        /**
         * @brief Endcodes the high-level character representation into a
         *        foreground and background - color for the 
         *        low-level 16-bit VGA text-mode format.
         * 
         * @param encoded_foreground_color VGA-encoded foreground color
         * @param encoded_background_color VGA-encoded foreground color
         * @param symbol                   Text-mode character representation 
         *                                 with foreground color, 
         *                                 background color and symbol.
         * 
         * @retval `INVALID_PARAMETER`
         *          If the foreground or background color value is out of range.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        [[nodiscard]]
        stdlib::status_t
        endcode_symbol_colors(_OUT_ uint16_t& encoded_foreground_color,
                              _OUT_ uint16_t& encoded_background_color,
                              _IN_  const Text_Cell symbol) noexcept;


        /**
         * @brief Converts the high-level character representation into the
         *        low-level 16-bit VGA text-mode format.
         * 
         * @param buffer_entry Output VGA buffer entry.
         * @param symbol       Text-mode character representation with
         *                     foreground color, background color and symbol.
         * 
         * @retval `INVALID_PARAMETER`
         *          If the foreground or background color value is out of range.
         * 
         * @retval `SUCCESS`
         *          default case.
         */
        [[nodiscard]]
        stdlib::status_t
        assemble_buffer_entry(_OUT_ uint16_t& buffer_entry,
                              _IN_  const Text_Cell& symbol) noexcept;


        /**
         * @brief Converts the low-level 16-bit VGA text-mode format into a 
         *        high-level character representation.
         *
         * @param symbol VGA buffer entry.
         *
         * @return Text-mode character representation with 
         *         foreground color, background color and symbol.
         */
        [[nodiscard]]
        Text_Cell
        disassemble_buffer_entry(_IN_ const uint16_t symbol) noexcept;


    public:
        /**
         * @brief Initializes the VGA-textmode driver.
         */
        _API_
        Text_Mode() noexcept;


        /**
         * @brief Destroys the VGA-textmode driver.
         * 
         * @note It's declared as default.
         */
        _API_
        ~Text_Mode() noexcept = default;


        /**
         * @brief Fills the screen with the specified symbol.
         *
         * @param symbol Symbol used to fill the screen.
         * 
         * @retval `INVALID_PARAMETER`
         *          If the foreground or background color value is out of range.
         * 
         * @retval `SUCCESS`
         *          default case.
         */
        _API_
        [[nodiscard]]
        stdlib::status_t
        fill_screen(_IN_ const Text_Cell& symbol) noexcept override;


        /**
         * @brief Outputs a character with a special fore and background color.
         * 
         * @param x      X-coordinate for the output
         * @param y      Y-coordinate for the output
         * @param symbol character output with the colors
         * 
         * @retval `INVALID_PARAMETER`
         *          If the foreground or background color value is out of range.
         * 
         * @retval `SUCCESS`
         *          Default Case.
         */
        _API_
        [[nodiscard]]
        stdlib::status_t
        set_symbol_at(_IN_ const uint32_t x,
                      _IN_ const uint32_t y,
                      _IN_ const Text_Cell& symbol) noexcept override;


        /**
         * @brief Get the character and his color that was output at the 
         *        entered coordinate.
         * 
         * @param x X-coordinate of the outputted symbol
         * @param y Y-coordinate of the outputted symbol
         *          
         * @return Outputted character with its colors.
         */
        _API_
        [[nodiscard]]
        Text_Cell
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
        max_supported_background_color() noexcept;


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
        max_supported_foreground_color() noexcept;
    };
} // namespace drivers::vga
