/**
 * @brief Public HAL text-output API.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note 
 */


#pragma once

#ifdef _ARCHITECTURE_I386_
#   include "arch/i386/hal/vga/text_mode.hpp"
#else
#   error Architecture is not supported!
#endif
