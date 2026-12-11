/**
 * @brief Implements an simple VGA colored text-output driver 
 *        (16 color 25x80 console).
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The driver is used as hardware-backend for the text-output driver.
 */


#include "text_mode.hpp"


namespace drivers::vga
{
    using Text_Cell  = drivers::textout::Text_Cell;
    using Text_Color = drivers::textout::Text_Color;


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
     *          default case
     */
    [[nodiscard]]
    stdlib::status_t
    Text_Mode::assemble_buffer_entry(_OUT_ uint16_t& buffer_entry,
                                     _IN_  const Text_Cell& symbol) noexcept {
        stdlib::status_t status = stdlib::Status_Code::SUCCESS;

        buffer_entry = 0;

        if (static_cast<uint16_t>(symbol.background_color) > BACKGROUND_MASK ||
            static_cast<uint16_t>(symbol.foreground_color) > FOREGROUND_MASK) 
            [[unlikely]] {
            status = stdlib::Status_Code::INVALID_PARAMETER;
        }
        else [[likely]] {
            buffer_entry = (static_cast<uint16_t>(symbol.background_color) << 
                            BACKGROUND_SHIFT) |
                           (static_cast<uint16_t>(symbol.foreground_color) << 
                            FOREGROUND_SHIFT) | 
                            static_cast<uint8_t>(symbol.symbol);
        }

        return status;
    }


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
    Text_Mode::disassemble_buffer_entry(_IN_ const uint16_t symbol) noexcept {
        return {
            .background_color = static_cast<Text_Color>((symbol >> 
                                                         BACKGROUND_SHIFT) & 
                                                         BACKGROUND_MASK),
            .foreground_color = static_cast<Text_Color>((symbol >> 
                                                         FOREGROUND_SHIFT) & 
                                                         FOREGROUND_MASK),
            .symbol           = static_cast<char_t>(symbol & SYMBOL_MASK)
        };
    }


    /**
     * @brief Initializes the VGA-textmode driver.
     */
    _API_
    Text_Mode::Text_Mode() noexcept :
        screen_buffer(reinterpret_cast<volatile uint16_t*>(0xB8000)),
        screen_buffer_size(SCREEN_HEIGHT * SCREEN_WIDTH) {
    }


    /**
     * @brief Fills the screen with the specified symbol.
     *
     * @param symbol Symbol used to fill the screen.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_ 
    [[nodiscard]]
    stdlib::status_t 
    Text_Mode::fill_screen(_IN_ const Text_Cell& symbol) noexcept {
        uint16_t buffer_entry         = 0;
        const stdlib::status_t status = assemble_buffer_entry(buffer_entry, 
                                                              symbol);

        if (status == stdlib::Status_Code::SUCCESS) [[likely]] {
            for (size_t entry = 0; entry < screen_buffer_size; entry++) 
                 [[likely]] {
                screen_buffer[entry] = buffer_entry;
            }
        }

    cleanup:
        return status;
    }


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
     *          default Case
     */
    _API_ 
    [[nodiscard]]
    stdlib::status_t 
    Text_Mode::set_symbol_at(_IN_ const uint32_t x,
                             _IN_ const uint32_t y,
                             _IN_ const Text_Cell& symbol) noexcept {
        uint16_t buffer_entry         = 0;
        const stdlib::status_t status = assemble_buffer_entry(buffer_entry, 
                                                              symbol);

        if (status == stdlib::Status_Code::SUCCESS) [[likely]] {
            screen_buffer[y * SCREEN_WIDTH + x] = buffer_entry;
        }

    cleanup:
        return status;
    }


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
    Text_Cell
    Text_Mode::get_symbol_at(_IN_  const uint32_t x,
                             _IN_  const uint32_t y) noexcept {
        const uint16_t buffer_entry = screen_buffer[y * SCREEN_WIDTH + x];

        return disassemble_buffer_entry(buffer_entry);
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
    Text_Mode::screen_width() noexcept {
        return SCREEN_WIDTH;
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
    Text_Mode::screen_height() noexcept {
        return SCREEN_HEIGHT;
    }
} // namespace drivers::vga
