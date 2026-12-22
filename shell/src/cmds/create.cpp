/**
LICENSE:
    Copyright (c) 2026 Lukenar11 (Luke Matthes)
    MIT licensed
    https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE

DESCRIPTION:
    This file contains the internal implementation of 
    one of the terminal commands available in MoleculeOS.

    This command creates a file.

    The commands can be called by the 
    shell interpreter from a table generated at compile time, 
    where each entry contains a specific hash and a function call to the 
    command's internal implementation.

NOTES:
*/

#include "cmds/create.hpp"

static void_t split_file_name_and_size(const stdlib::Array<char_t, 64>& args,
                                     stdlib::Array<char_t, 64>& filename,
                                     uint32_t& file_size) 
                                     noexcept {
    using namespace stdlib;

    file_size = 1024;

    stdlib::string::copy(filename.data(), args.data());

    char_t* filename_ptr = filename.data();

    while (*filename_ptr == ' ') 
        ++filename_ptr;

    if (filename_ptr != filename.data())
        stdlib::string::copy(filename.data(), filename_ptr);

    char_t* last_space = nullptr;

    for (char_t* filename_ptr = filename.data(); *filename_ptr != '\0'; ++filename_ptr)
        if (*filename_ptr == ' ')
            last_space = filename_ptr;

    if (last_space == nullptr)
        return;

    char_t* size_ptr = last_space + 1;
    if (*size_ptr == '\0')
        return;

    for (char_t* i_ptr = size_ptr; *i_ptr != '\0'; ++i_ptr)
        if (!stdlib::string::is_digit(*i_ptr))
            return;

    int32_t temp;
    stdlib::string::to_int(temp, size_ptr);
    file_size = static_cast<uint32_t>(temp);

    *last_space = '\0';

    return;
}

namespace shell::commands
{
    void_t create(const stdlib::Array<char_t, 64>& args) noexcept {
        using namespace kernel::filesys;
        using namespace stdlib;

        static const char_t* command_name = "create: ";

        Array<char_t, 64> filename_args;
        uint32_t file_size;

        split_file_name_and_size(args, filename_args, file_size);

        Parsed_File_Name& parsed_filename = parse_filename(filename_args);
        if (parsed_filename.error.data()[0] != '\0') [[unlikely]] {
            print_command_error(command_name);
            print_command_error(parsed_filename.error.data());

            command_end();
            return;
        }

        kernel::filesys::Handle handle;
        status_t status = kernel::filesys::open_file(handle, 
                                                     parsed_filename.name.data(), 
                                                     parsed_filename.format.data(), 
                                                     kernel::filesys::Handle_Flags::CREATE);
        if (status != status::SUCCESS) [[unlikely]] {
            print_command_error(command_name);
            print_command_error("file could not be created");

            command_end();
            return;
        }

        kernel::filesys::close_file(handle);
        command_end();
    }
} // namespace shell::commands
