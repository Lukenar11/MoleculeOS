#pragma once

#include <include/stdlib/types.hpp>


namespace drivers
{
    /**
     * @brief Defines the available VGA text-mode colors.
     * 
     * @details The values ​​correspond to the 4-bit VGA text mode color index 
     *          for the foreground and background colors.
     */
    enum class Text_Output_Color : uint8_t {
        BLACK         = 0x00,
        BLUE          = 0x01,
        GREEN         = 0x02,
        CYAN          = 0x03,
        RED           = 0x04,
        MAGENTA       = 0x05,
        BROWN         = 0x06,
        LIGHT_GREY    = 0x07,
        DARK_GREY     = 0x08,
        LIGHT_BLU     = 0x09,
        LIGHT_GREEN   = 0x0A,
        LIGHT_CYAN    = 0x0B,
        LIGHT_RED     = 0x0C,
        LIGHT_MAGENTA = 0x0D,
        YELLOW        = 0x0E,
        WHITE         = 0x0F
    };


    /**
     * @brief Represents a single VGA text-mode character cell.
     * 
     * @note `background_color` is set to 
     *       `Text_Output_Color::BLACK` by default.
     * 
     * @note `foreground_color` is set to 
     *       `Text_Output_Color::LIGHT_GREY` by default.
     * 
     * @note `blink_mode` is set to 
     *       `false` by default.
     * 
     * @note `symbol` is set to 
     *       `' '` by default.
     */
    struct Text_Output_Cell final {
        Text_Output_Color background_color = Text_Output_Color::BLACK;
        Text_Output_Color foreground_color = Text_Output_Color::LIGHT_GREY;
        char_t symbol                      = ' ';
    };
} // namespace drivers
