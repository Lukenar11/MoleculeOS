/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
    
DESCRIPTION:
    This class is the main terminal class, 
    which delivers a high-level UI for the user and uses the shell internally.

    The terminal draws ans updates the user cursor and 
    gives the shell char_t per char_t user inputs.
        
NOTES:
    Some methods are placed in the header 
    because they are so small that the compiler can inline them.
*/

#include "terminal/include/terminal.hpp"

#include <include/drivers/keyboard/input.hpp>
#include <include/stdlib/console.hpp>

namespace terminal 
{
    void_t Terminal::init() noexcept {
        shell::commands::info();
        draw_cursor();
    }

    void_t Terminal::draw_cursor() noexcept {
        stdlib::console::set_text_color(stdlib::console::Text_Color::CYAN, 
                                        stdlib::console::Text_Color::CYAN);

        stdlib::console::put_char(' ');

        stdlib::console::set_text_color(stdlib::console::Text_Color::BLACK, 
                                        stdlib::console::Text_Color::LIGHT_GREY);
    }

    void_t Terminal::step() noexcept {
        const char_t new_line = '\n';
        char_t key;
        
        while (drivers::ps2::Keyboard_Input::pop_scancode_key(key) == status::SUCCESS) {
            stdlib::console::put_char('\b');
            stdlib::console::put_char(key);

            shell.step(key);

            draw_cursor();
            
            if (key == new_line) [[unlikely]] {
                break;
            }
        }
    }
}
