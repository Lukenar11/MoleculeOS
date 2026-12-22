/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION:
    This file contains the internal implementation of 
    one of the terminal commands available in MoleculeOS.

    This command deletes a specific file.

    The commands can be called by the 
    shell interpreter from a table generated at compile time, 
    where each entry contains a specific hash and a function call to the 
    command's internal implementation.

NOTES:
*/

#include "cmds/remove.hpp"

namespace shell::commands
{
    void_t remove(const stdlib::Array<char_t, 64>& args) noexcept {
        using namespace kernel::filesys;
        
        static const char_t* command_name = "remove: ";

        Parsed_File_Name& parsed_filename = parse_filename(args);
        if (parsed_filename.error.data()[0] != '\0') [[unlikely]] {
            print_command_error(command_name);
            print_command_error(parsed_filename.error.data());

            command_end();
            return;
        }

        kernel::filesys::Handle handle;
        kernel::filesys::open_file(handle, 
                                   parsed_filename.name.data(), 
                                   parsed_filename.format.data(),
                                   kernel::filesys::Handle_Flags::WRITE);
  
        if (kernel::filesys::remove_file(handle) == status::NOT_FOUND) [[unlikely]] {
            static const char_t* error_message = "file does not exist";

            print_command_error(command_name);
            print_command_error(error_message);

            command_end();
            return;
        }

        kernel::filesys::close_file(handle);
        command_end();
    }
} // namespace shell::commands
