#pragma once

#include <include/stdlib/types.hpp>


namespace drivers::storage
{
    enum class Storage_Kind : uint8_t {
        UNKNOWN = 0,
        ATA_PIO = 1,
    };


    struct Storage_Capabilities final {
        Storage_Kind kind                = Storage_Kind::UNKNOWN;
        uint32_t start_block             = 0;
        uint32_t block_byte_size         = 0;
        uint32_t block_count             = 0;
        uint32_t max_blocks_per_transfer = 0;
    };


    /**
     * @brief Represents an block-device driver operation.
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
     * @note `offset_block`
     *        is set to `0` by default.
     * 
     * @note `sector_count`
     *        is set to `0` by default.
     */
    struct Block_Device_Operation final {
        uint16_t* buffer          = nullptr;
        uint16_t* resume_cursor   = nullptr;
        uint32_t buffer_byte_size = 0;
        uint32_t block_offset     = 0;
        uint32_t block_count      = 0;
    };
} // namespace drivers::storage
