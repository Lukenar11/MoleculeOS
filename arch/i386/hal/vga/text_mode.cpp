/**
 * @brief Implements an Hardware Abstraction Layer (HAL) 
 *        for the text output driver.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The HAL supports VGA text-mode outputs (16 color 25x80 console).
 */


#include "text_mode.hpp"


namespace hal::vga
{
    /**
     * @brief Converts the high-level character representation into the
     *        low-level 16-bit VGA text-mode format.
     * 
     * @param buffer_entry Output VGA buffer entry.
     * @param symbol       Text-mode character representation with
     *                     foreground color, background color,
     *                     blink mode and symbol.
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_B`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    [[nodiscard]]
    status_t
    Text_Mode::assemble_buffer_entry(_OUT_ uint16_t& buffer_entry,
                                     _IN_  const Text_Output_Char& symbol)
                                     noexcept {
        status_t status = status::SUCCESS;

        buffer_entry = 0;

        if (static_cast<uint16_t>(symbol.background_color) > BACKGROUND_MASK) 
            [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_B;
            goto cleanup;
        }

        if (static_cast<uint16_t>(symbol.foreground_color) > FOREGROUND_MASK) 
            [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_B;
            goto cleanup;
        }

        buffer_entry = (static_cast<uint16_t>(symbol.blink_mode) << 
                        BLINK_MODE_SHIFT) | 
                       (static_cast<uint16_t>(symbol.background_color) << 
                        BACKGROUND_SHIFT) |
                       (static_cast<uint16_t>(symbol.foreground_color) << 
                        FOREGROUND_SHIFT) | 
                        static_cast<uint8_t>(symbol.symbol);
 
    cleanup:
        return status;
    }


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
    Text_Mode::disassemble_buffer_entry(_IN_ const uint16_t symbol) noexcept {
        return {
            .background_color = static_cast<Text_Mode_Color>((symbol >> 
                                                              BACKGROUND_SHIFT) & 
                                                              BACKGROUND_MASK),
            .foreground_color = static_cast<Text_Mode_Color>((symbol >> 
                                                              FOREGROUND_SHIFT) & 
                                                              FOREGROUND_MASK),
            .blink_mode = static_cast<bool>(symbol & BLINK_MODE_MASK),
            .symbol     = static_cast<char>(symbol & SYMBOL_MASK)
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
    Text_Mode::fill_screen(_IN_ const Text_Output_Char& filler_symbol) noexcept {
        uint16_t buffer_entry = 0;
        status_t status       = assemble_buffer_entry(buffer_entry, 
                                                      filler_symbol);

        if (status == (status::INVALID_PARAMETER | 
                       status::flags::PARAM_B)) [[unlikely]] {
            // The `PARAM_B` flag is changed to `PARAM_A`, 
            // so that the returned status code matches the method signature.
            
            status = status::INVALID_PARAMETER | status::flags::PARAM_A;
            goto cleanup;
        }

        for (uint32_t entry_number = 0; 
             entry_number < screen_buffer_size; 
             entry_number++) [[likely]] {
            screen_buffer[entry_number] = buffer_entry;
        }

    cleanup:
        return status;
    }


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
    Text_Mode::set_symbol_at(_IN_ const uint32_t x,
                             _IN_ const uint32_t y,
                             _IN_ const Text_Output_Char& symbol) noexcept {
        status_t status       = status::SUCCESS;
        uint16_t buffer_entry = 0;

        status = assemble_buffer_entry(buffer_entry, symbol);
        if (status == (status::INVALID_PARAMETER | 
                       status::flags::PARAM_B)) [[unlikely]] {
            // The `PARAM_B` flag is changed to `PARAM_C`, 
            // so that the returned status code matches the method signature.

            status = status::INVALID_PARAMETER | status::flags::PARAM_C;
            goto cleanup;
        }

        screen_buffer[y * SCREEN_WIDTH + x] = buffer_entry;

    cleanup:
        return status;
    }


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
    Text_Mode::get_symbol_at(_IN_  const uint32_t x,
                             _IN_  const uint32_t y) noexcept {
        status_t status       = status::SUCCESS;
        uint16_t buffer_entry = 0;

        symbol = {};

        buffer_entry = screen_buffer[y * SCREEN_WIDTH + x];
        symbol       = disassemble_buffer_entry(buffer_entry);

    cleanup:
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
    uint32_t
    screen_width() noexcept {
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
    uint32_t
    screen_height() noexcept {
        return SCREEN_HEIGHT;
    }
} // namespace hal::vga
