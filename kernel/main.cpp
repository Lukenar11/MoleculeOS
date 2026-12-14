/**
 * @brief Implements kernel entry point and system main loop, 
 *        after the architecture dependent initialisation.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The main function must not return, 
 *       leaving the main loop triggers a panic.
 */


#include "kernel/include/heap.hpp"
#include "kernel/include/filesys.hpp"

#include <include/kernel/sys.hpp>
#include <include/terminal/user.hpp>


namespace
{
    _C_API_
    extern "C" { 
        extern uint8_t _heap_start_;
        extern uint8_t _heap_end_;
    }
    
    terminal::Terminal user_terminal;
} // namespace


namespace kernel
{                
    _API_
    [[noreturn]]
    void 
    main() noexcept {
        heap::init(&_heap_start_, &_heap_end_);
        
        user_terminal.init();

        while (true) {
            sys::sleep();
            user_terminal.step();
        }

        sys::panic("Unexpected return from the kernel-main loop!");
    }
}
