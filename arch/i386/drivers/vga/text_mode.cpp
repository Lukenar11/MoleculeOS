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
     * @brief Defines the available text-colors, for the colored VGA text-mode.
     */
    enum class Text_Mode::Buffer_Entry_Color : uint16_t {
        BLACK         = 0x0000,
        BLUE          = 0x0001,
        GREEN         = 0x0002,
        CYAN          = 0x0003,
        RED           = 0x0004,
        MAGENTA       = 0x0005,
        BROWN         = 0x0006,
        LIGHT_GREY    = 0x0007,
        DARK_GREY     = 0x0008,
        LIGHT_BLUE    = 0x0009,
        LIGHT_GREEN   = 0x000A,
        LIGHT_CYAN    = 0x000B,
        LIGHT_RED     = 0x000C,
        LIGHT_MAGENTA = 0x000D,
        YELLOW        = 0x000E,
        WHITE         = 0x000F
    };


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
    Text_Mode::convert_color(_INOUT_ uint16_t& color) noexcept {
        stdlib::status_t status = stdlib::Status::INVALID_PARAMETER;

        struct Color_Mapping final {
            TA source;
            TB target;
        };

        static constexpr Color_Mapping color_mapping[] = {
            {TA::BLACK,         TB::BLACK        },
            {TA::BLUE,          TB::BLUE         },
            {TA::GREEN,         TB::GREEN        },
            {TA::CYAN,          TB::CYAN         },
            {TA::RED,           TB::RED          },
            {TA::MAGENTA,       TB::MAGENTA      },
            {TA::BROWN,         TB::BROWN        },
            {TA::LIGHT_GREY,    TB::LIGHT_GREY   },
            {TA::DARK_GREY,     TB::DARK_GREY    },
            {TA::LIGHT_BLUE,    TB::LIGHT_BLUE   },
            {TA::LIGHT_GREEN,   TB::LIGHT_GREEN  },
            {TA::LIGHT_CYAN,    TB::LIGHT_CYAN   },
            {TA::LIGHT_RED,     TB::LIGHT_RED    },
            {TA::LIGHT_MAGENTA, TB::LIGHT_MAGENTA},
            {TA::YELLOW,        TB::YELLOW       },
            {TA::WHITE,         TB::WHITE        }
        };

        for (const auto& mapping : color_mapping) [[likely]] {
            if (color == static_cast<uint16_t>(mapping.source)) {
                color  = static_cast<uint16_t>(mapping.target);
                status = stdlib::Status::SUCCESS;

                break;
            }
        }

        return status;
    }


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
    Text_Mode::endcode_symbol_colors(_OUT_ uint16_t& encoded_foreground_color,
                                     _OUT_ uint16_t& encoded_background_color,
                                     _IN_  const Text_Cell symbol) noexcept {
        stdlib::status_t status = stdlib::Status::SUCCESS;

        uint16_t 
        foreground_color = static_cast<uint16_t>(symbol.foreground_color);

        uint16_t 
        background_color = static_cast<uint16_t>(symbol.background_color);

        encoded_foreground_color = 0;
        encoded_background_color = 0;
  
        status = convert_color<Text_Color, 
                               Buffer_Entry_Color>(foreground_color);

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            status = convert_color<Text_Color, 
                                   Buffer_Entry_Color>(background_color);

            if (status == stdlib::Status::SUCCESS) [[likely]] {
                encoded_foreground_color = foreground_color;
                encoded_background_color = background_color;
            }
        }

        return status;
    }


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
        uint16_t foreground_color = 0;
        uint16_t background_color = 0;

        stdlib::status_t status = endcode_symbol_colors(foreground_color, 
                                                        background_color, 
                                                        symbol);

        buffer_entry = 0;

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            if (background_color > BACKGROUND_MASK ||
                foreground_color > FOREGROUND_MASK) [[unlikely]] {
                status = stdlib::Status::INVALID_PARAMETER;
            }
            else [[likely]] {
                const 
                uint8_t 
                buffer_entry_symbol = static_cast<uint8_t>(symbol.symbol);

                buffer_entry = static_cast<uint16_t>((background_color << 
                                                      BACKGROUND_SHIFT) |
                                                     (foreground_color << 
                                                      FOREGROUND_SHIFT) | 
                                                      buffer_entry_symbol);
            }
        }

        return status;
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
    Text_Cell
    Text_Mode::disassemble_buffer_entry(_IN_ const uint16_t buffer_entry) 
                                        noexcept {
        stdlib::status_t status = stdlib::Status::SUCCESS;
        Text_Cell text_cell     = {};

        uint16_t foreground_color = (buffer_entry >> FOREGROUND_SHIFT) & 
                                     FOREGROUND_MASK;
        uint16_t background_color = (buffer_entry >> BACKGROUND_SHIFT) & 
                                     BACKGROUND_MASK;

        status = convert_color<Buffer_Entry_Color, 
                               Text_Color>(foreground_color);

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            status = convert_color<Buffer_Entry_Color, 
                                   Text_Color>(background_color);

            if (status == stdlib::Status::SUCCESS) [[likely]] {
                text_cell.foreground_color = 
                    static_cast<Text_Color>(foreground_color);
                    
                text_cell.background_color = 
                    static_cast<Text_Color>(background_color);

                text_cell.symbol = static_cast<char_t>(buffer_entry & 
                                                       SYMBOL_MASK);
            }
        }
        
        return text_cell;
    }


    /**
     * @brief Initializes the VGA-textmode driver.
     */
    _API_
    Text_Mode::Text_Mode() noexcept :
        screen_buffer(reinterpret_cast<volatile uint16_t*>(0xB8000)) {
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

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            for (size_t entry = 0; entry < SCREEN_BUFFER_SIZE; entry++) 
                 [[likely]] {
                screen_buffer[entry] = buffer_entry;
            }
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

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            screen_buffer[y * SCREEN_WIDTH + x] = buffer_entry;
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
     * @return Outputted character with its colors.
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
    uint32_t
    Text_Mode::screen_height() noexcept {
        return SCREEN_HEIGHT;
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
    uint32_t
    Text_Mode::max_supported_background_color() noexcept {
        return BACKGROUND_MASK;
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
    uint32_t
    Text_Mode::max_supported_foreground_color() noexcept {
        return FOREGROUND_MASK;
    }
} // namespace drivers::vga
