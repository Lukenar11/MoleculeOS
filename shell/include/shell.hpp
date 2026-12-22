/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT Licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION:
    This is the command interpreter used by the MoleculeOS shell. 
        
    The interpreter receives raw keyboard input, 
    tokenizes the input string, separates command and arguments,
    and dispatches the 
    appropriate handler based on a compile‑time hash lookup table.
    
NOTES:
    Some methods are placed in the header 
    because they are so small that the compiler can inline them.
*/

#pragma once

#include "cmds.hpp"
#include "utils/shell_helpers.hpp"
#include "utils/utils.hpp"
#include <include/stdlib/types.hpp>
#include <include/stdlib/array.hpp>
#include <include/stdlib/console.hpp>

namespace
{
    [[nodiscard]]
    inline constexpr uint32_t make_hash(const char_t* command) noexcept {
        const uint32_t mul_32 = 5;
        uint32_t hash         = 0;
        while (*command) [[likely]] {
            hash = (hash << mul_32) - hash + static_cast<char_t>(*command);
            command++;
        }

        return hash;
    }

    constexpr shell::Command_Entry shell_command_table[] = {
        {make_hash("help"),      [](auto& _)    -> void_t {shell::commands::help();}},
        {make_hash("info"),      [](auto& _)    -> void_t {shell::commands::info();}},
        {make_hash("clear"),     [](auto& _)    -> void_t {shell::commands::clear();}},
        {make_hash("reboot"),    [](auto& _)    -> void_t {shell::commands::reboot();}},
        {make_hash("shutdown"),  [](auto& _)    -> void_t {shell::commands::shutdown();}},
        {make_hash("echo"),      [](auto& args) -> void_t {shell::commands::echo(args);}},
        {make_hash("create"),    [](auto& args) -> void_t {shell::commands::create(args);}},
        {make_hash("list"),      [](auto& _)    -> void_t {shell::commands::list();}},
        {make_hash("remove"),    [](auto& args) -> void_t {shell::commands::remove(args);}},
        {make_hash("rename"),    [](auto& args) -> void_t {shell::commands::rename(args);}},
        {make_hash("copy"),      [](auto& args) -> void_t {shell::commands::copy(args);}},
        {make_hash("exists"),    [](auto& args) -> void_t {shell::commands::exists(args);}},
    };
}

namespace shell
{
    class Shell final {
    private:
        stdlib::Array<char_t, 128> input_buffer;
        stdlib::Array<char_t, 64> commands;
        stdlib::Array<char_t, 64> args;

        uint32_t input_buffer_index = 0;
        uint32_t commands_index = 0;
        uint32_t args_index = 0;

        static inline void_t set_error_message_text_color() noexcept {
            stdlib::console::set_text_color(stdlib::console::Text_Color::BLACK,
                                            stdlib::console::Text_Color::LIGHT_MAGENTA);
        }

        static inline void_t set_default_text_color() noexcept {
            stdlib::console::set_text_color(stdlib::console::Text_Color::BLACK,
                                            stdlib::console::Text_Color::LIGHT_GREY);
        }

        void_t print_overflow_error(const char_t* error_message_for, 
                                  const uint32_t max_buffer_size) const noexcept;

        bool_t validate_tokens() noexcept;

        bool_t tokenize_input_buffer();
        void_t parse_commands() noexcept;
            
        constexpr void_t flush_pipeline() noexcept;

    public:
        void_t step(const char_t& key);

        Shell() noexcept  = default;
        ~Shell() noexcept = default;
    };
} // namespace shell
