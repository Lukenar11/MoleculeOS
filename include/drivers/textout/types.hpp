/**
 * @brief Defines a text-representation & the available text-colors for 
 *        the text-output driver.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#pragma once

#include <include/stdlib/types.hpp>


namespace drivers::textout
{
    /**
     * @brief Defines the available text-colors.
     */
    enum class Text_Color : uint8_t {
        BLACK         = 0x00,
        BLUE          = 0x01,
        GREEN         = 0x02,
        CYAN          = 0x03,
        RED           = 0x04,
        MAGENTA       = 0x05,
        BROWN         = 0x06,
        LIGHT_GREY    = 0x07,
        DARK_GREY     = 0x08,
        LIGHT_BLUE    = 0x09,
        LIGHT_GREEN   = 0x0A,
        LIGHT_CYAN    = 0x0B,
        LIGHT_RED     = 0x0C,
        LIGHT_MAGENTA = 0x0D,
        YELLOW        = 0x0E,
        WHITE         = 0x0F
    };


    /**
     * @brief Represents a single cell for character-outputs.
     * 
     * @note `background_color` is set to 
     *       `Text_Color::BLACK` by default.
     * 
     * @note `foreground_color` is set to 
     *       `Text_Color::LIGHT_GREY` by default.
     * 
     * @note `symbol` is set to 
     *       `' '` by default.
     */
    struct Text_Cell final {
        Text_Color background_color = Text_Color::BLACK;
        Text_Color foreground_color = Text_Color::LIGHT_GREY;
        char_t symbol               = ' ';
    };
} // namespace drivers::textout
