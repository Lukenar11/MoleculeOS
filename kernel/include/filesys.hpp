/**
 * @brief Defines the file system.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note 
 */


#pragma once

#include <include/kernel/filesys.hpp>


namespace kernel::filesys
{
    /** 
     * @brief Initializes the file system. 
     */
    _API_ 
    void_t 
    init() noexcept;
} // namespace kernel::filesys
