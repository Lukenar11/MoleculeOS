#pragma once

namespace drivers::storage
{
    /**
     * @brief Represents an ATA-PIO driver operation.
     * 
     * @note `buffer`
     *        is set to `nullptr` by default.
     * 
     * @note `resume_cursor`
     *        is set to `nullptr` by default.
     * 
     * @note `buffer_byte_size` 
     *        is set to `0` by default.
     * 
     * @note `relative_lba`
     *        is set to `0` by default.
     * 
     * @note `sector_count`
     *        is set to `0` by default.
     */
    struct Programmable_IO_Operation final {
        uint16_t* buffer          = nullptr;
        uint16_t* resume_cursor   = nullptr;
        uint32_t buffer_byte_size = 0;
        uint32_t relative_lba     = 0;
        uint32_t sector_count     = 0;
    };
} // namespace drivers::storage
