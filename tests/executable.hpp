#pragma once

#include <include/stdlib/types.hpp>
#include <include/stdlib/console.hpp>
#include <include/kernel/filesys.hpp>
#include <include/stdlib/memory.hpp>

namespace tests
{
    /** 
     * Warum müssen Sprünge nud Branches in i386 nur so komplex sein!?
     * 
     * Später in MoleculeOS ein richtiges "exec()" für Programme zu bauen, 
     * wird der horror.🤢
     */

    void_t 
    program_main() {
        stdlib::console::reset();
    }

    void_t 
    exec() {
        kernel::filesys::File_Entry* file_entry;
        kernel::filesys::create_file(file_entry, 
                                                               "hello", 
                                                               "run", 
                                                               48);

        const 
        uint8_t* 
        program_start = reinterpret_cast<const uint8_t*>(&program_main);

        stdlib::memory::copy_block(file_entry->file_data_ptr, program_start, 48);

        auto* run_program = reinterpret_cast<void_t(*)()>(file_entry->file_data_ptr);
        run_program();

        kernel::sys::hang();
    }
} // namespace tests
