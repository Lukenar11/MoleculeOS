/**
 * @brief Defines the system heap (block-allocator).
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The heap needed the linker defined symbols, 
 *       `_heap_start_` and `_heap_end_` for the initialisation.
 */


#pragma once

#include <include/kernel/heap.hpp>


namespace kernel::heap
{
    /** 
     * @brief Initializes the heap.
     * 
     * @param heap_begin memory pool start address
     * @param heap_end   memory pool end address
     */
    _API_ 
    void_t 
    init(_IN_ const uint8_t* const heap_begin, 
         _IN_ const uint8_t* const heap_end) noexcept;
} // namespace kernel::heap
