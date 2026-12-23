/**
 * @brief Defines the public system heap API.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note 
 */


#pragma once

#include <include/stdlib/sal.hpp>
#include <include/stdlib/types.hpp>
#include <include/stdlib/status.hpp>


namespace kernel::heap
{
    /**  
     * @brief Allocates a memory block with a specific size.
     * 
     * @note Don't forget to free the allocated memory with `deallocate`,
     *       otherwise memory leaks will occur.
     * 
     * @param memory_block pointer to the allocated memory block
     * @param byte_size    memory block byte size
     * 
     * @retval `INVALID_PARAMETER`
     *          If the byte-size is `0`.
     * 
     * @retval `FULL`
     *          If the memory-pool doesn't have enough free space or the
     *          byte-size is to large.
     * 
     * @retval `OUT_OF_MEMORY`
     *          If the heap can't mark memory blocks as used.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    allocate(_OUT_ anyptr_t*& memory_block, 
             _IN_  const uint32_t byte_size) noexcept;


    /**  
     * @brief Allocates a memory block with a specific size and
     *        nulls all bytes in the allocated block.
     * 
     * @note Don't forget to free the allocated memory with `deallocate`,
     *       otherwise memory leaks will occur.
     * 
     * @param memory_block pointer to the allocated memory block
     * @param byte_size    memory block byte size
     * 
     * @retval `INVALID_PARAMETER`
     *          If the byte-size is `0`.
     * 
     * @retval `FULL`
     *          If the memory-pool doesn't have enough free space or the 
     *          byte-size is to large.
     * 
     * @retval `OUT_OF_MEMORY`
     *          If the heap can't mark memory blocks as used.
     * 
     * @retval `INTERNAL_ERROR` 
     *          unknown internal error
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    clear_allocate(_OUT_ anyptr_t*& memory_block, 
                   _IN_  const uint32_t byte_size) noexcept;


    /** 
     * @brief Reallocates a memory block with a specific size and 
     *        preserves the previous contents up to the smaller size. 
     * 
     * @note Don't forget to free the allocated memory with `deallocate`, 
     *       otherwise memory leaks will occur. 
     * 
     * @param memory_block Pointer to the allocated memory block. 
     * @param byte_size    New memory block byte size.
     * 
     * @retval `NULL_POINTER`
     *          If the memory-block pointer is a `nullptr` or the 
     *          memory pool pointer inside the heap is empty.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the new byte-size is `0`.
     * 
     * @retval `OUT_OF_MEMORY` 
     *          If memory-block pointer is outside of the 
     *          allocated memory block or the 
     *          heap can't mark memory blocks as used.
     *  
     * @retval `FULL`
     *          If the memory-pool doesn't have enough free space
     *          or the new byte-size is to large.
     * 
     * @retval `CORRUPTED` 
     *          If the allocated memory block is not align.
     * 
     * @retval `INTERNAL_ERROR` 
     *          unknown internal error
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    reallocate(_INOUT_ anyptr_t*& memory_block, 
               _IN_    const uint32_t byte_size) noexcept;


    /** 
     * @brief Deallocates a memory block. 
     * 
     * @note If the deallocation was success, this nulls `memory_block`.
     * 
     * @param memory_block Pointer to the memory block to be deallocated.
     * 
     * @retval `NULL_POINTER`
     *          If the memory-block pointer is a `nullptr` or the 
     *          memory pool pointer inside the heap is empty.
     * 
     * @retval `OUT_OF_MEMORY`
     *          If the memory-block is outside if the allocated memory block.
     * 
     * @retval `CORRUPTED`
     *          If the allocated memory block is not align.
     * 
     * @retval `INTERNAL_ERROR`
     *          unknown error.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    deallocate(_INOUT_ anyptr_t*& memory_block) noexcept;
} // namespace kernel::heap
