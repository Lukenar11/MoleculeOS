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

#include "shell.hpp"

namespace shell
{
    void_t Shell::print_overflow_error(const char_t* error_message_for, 
                                     const uint32_t max_buffer_size)
                                     const noexcept {
        static const char_t* error_messages[] = {
            "SHELL ERROR:\n\t",
            " overflow. Max size: ",
            " symbols\n\n"
        };

        set_error_message_text_color();

        stdlib::console::put_string(error_messages[0]);
        stdlib::console::put_string(error_message_for);
        stdlib::console::put_string(error_messages[1]);
        stdlib::console::put_uint(max_buffer_size);
        stdlib::console::put_string(error_messages[2]);

        set_default_text_color();
    };

    bool_t Shell::tokenize_input_buffer() {
        bool_t tokenize_commands = true;
        for (size_t i = 0; i < input_buffer_index; ++i) [[likely]] {
            const char_t key = input_buffer[i];

            if (key == '\0') [[unlikely]]
                break;

            if (tokenize_commands && commands_index == 0 && key == ' ')
                continue;

            if (key == ' ' && args_index == 0) {
                tokenize_commands = false;
                continue;
            }

            auto& target_buffer = (tokenize_commands) ? commands : args;
            auto& target_index  = (tokenize_commands) ? commands_index : args_index;
            if (!append_char(target_buffer, target_index, key)) [[unlikely]] {
                static const char_t* command_buffer_error_message  = "Command buffer";
                static const char_t* argument_buffer_error_message = "Argument buffer";

                const char_t* overflow_error_message = (tokenize_commands) 
                                                     ? command_buffer_error_message
                                                     : argument_buffer_error_message;
                    
                print_overflow_error(overflow_error_message, target_buffer.size());
                return false;
            }
        }

        commands[commands_index]   = '\0';
        args[args_index] = '\0';

        return true;
    }

    bool_t Shell::validate_tokens() noexcept {
        if (commands_index == 0 && args_index > 0) [[unlikely]] {
            set_error_message_text_color();

            static const char_t* error_message = "Error: args without command.\n\n";
            stdlib::console::put_string(error_message);
        
            set_default_text_color();
            return false;
        }

        if (commands_index == 0 || commands[0] == '\0') [[unlikely]] {
            static const char_t* error_message = "No command entered.\n\n";
            stdlib::console::put_string(error_message);

            return false;
        }

        return true;
    }

    void_t Shell::parse_commands() noexcept {
        const uint32_t command_hash = make_hash(commands.data());
        for (const auto& entry : shell_command_table) [[likely]]
            if (entry.hash == command_hash) {
                entry.function(args);
                return;
            }

        static const char_t error_messages[] = {
            "COMMAND ERROR:\n"
            "\tThe command was either misspelled or does not exist!\n"
            "\tType \"help\" to see a list of commands.\n\n"
        };

        set_error_message_text_color();
        stdlib::console::put_string(error_messages);
        set_default_text_color();
    }

    constexpr void_t Shell::flush_pipeline() noexcept {
        input_buffer.fill('\0');
        commands.fill('\0');
        args.fill('\0');

        input_buffer_index = 0;
        commands_index     = 0;
        args_index    = 0;
    }

    void_t Shell::step(const char_t& key) {
        if (key == '\b') {
            if (input_buffer_index > 0) {
                --input_buffer_index;
                input_buffer[input_buffer_index] = '\0';
            }
            return;
        }

        if (key == '\n') [[unlikely]] {
            const bool_t is_tokenized = tokenize_input_buffer();
            if (is_tokenized && validate_tokens())
                parse_commands();

            flush_pipeline();
            return;
        }

        if (append_char(input_buffer, input_buffer_index, key))
            return;

        stdlib::console::put_char('\n');
        print_overflow_error("Input buffer", input_buffer.size());

        flush_pipeline();
    }
} // namespace shell
