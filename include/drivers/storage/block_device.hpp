#pragma once

#include <include/stdlib/sal.hpp>
#include <include/stdlib/types.hpp>

#ifdef _CONFIG_ATA_PIO_
#   include "drivers/storage/ata_programmable_io.hpp"


namespace
{
    using Backend = drivers::storage::ATA_Programmable_IO;
} // namespace
#else
#   error Configuration is not supported!
#endif


namespace drivers::storage
{
    class Block_Device final {
    private:
        Backend backend;
        Storage_Capabilities capabilities;


        /**
         * @brief Validates a block transfer request before execution.
         *
         * @param buffer           Pointer to the destination/source buffer.
         * @param buffer_byte_size Buffer size in bytes.
         * @param block_offset     Block index relative to the 
         *                         device start block.
         * @param to_transfer      Number of blocks to transfer.
         *
         * @retval `NO_DEVICE`
         *          If no block-device was found.
         * 
         * @retval `NULL_POINTER`
         *          If the buffer-pointer is a `nullptr`.
         * 
         * @retval `INTERNAL_ERROR`
         *          If an internal unknown error occurs.
         * 
         * @retval `INVALID_PARAMETER`
         *          If the blocks to transfer is `0`.
         * 
         * @retval `TOO_LARGE`
         *          If the blocks to transfer exceed the 
         *          maximum allowed amount.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the block-offset is too smal or to high.
         * 
         * @retval `TOO_SMALL`
         *          If the buffer size is too smal.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        [[nodiscard]] 
        _status_t 
        validate_transfer_request(_IN_ const uint16_t* const buffer,
                                  _IN_ const uint32_t buffer_size,
                                  _IN_ const uint32_t relative_lba, 
                                  _IN_ const uint32_t to_transfer) const noexcept;
    

    public:
        _API_
        Block_Device() noexcept = default;

        
        _API_
        ~Block_Device() noexcept = default;


        /**
         * @brief Initializes the block-device driver.
         * 
         * @param capabilities Properties about the storage access driver.
         */
        _API_
        void_t
        init() noexcept;


        /**
         * @brief Performs a read
         *        operations over a specific block range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start-block and block-count.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the address is to smal or is to not supported or
         *          if the block-offset is too smal or to high.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If the addressing-format are not supported.
         * 
         * @retval `NO_DEVICE`
         *          If no block-device was found.
         * 
         * @retval `NULL_POINTER`
         *          If the buffer-pointer is a `nullptr`.
         * 
         * @retval `INTERNAL_ERROR`
         *          If an internal unknown error occurs.
         * 
         * @retval `INVALID_PARAMETER`
         *          If the blocks to transfer is `0`.
         * 
         * @retval `TOO_LARGE`
         *          If the blocks to transfer exceed the 
         *          maximum allowed amount.
         * 
         * @retval `TOO_SMALL`
         *          If the buffer size is too smal.
         * 
         * @retval `TIMEOUT`
         *          If no response is received in the timeout period.
         * 
         * @retval `IO_ERROR`
         *          If an error is reported during the polls.
         * 
         * @retval `DEVICE_FAULT`
         *          If the device enters an error state.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        _API_
        [[nodiscard]]
        _status_t
        load(_INOUT_ Block_Device_Operation& operation) noexcept;


        /**
         * @brief Performs a write
         *        operations over a specific block range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start-block and block-count.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the address is to smal or is to not supported or
         *          if the block-offset is too smal or to high.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If the addressing-format are not supported.
         * 
         * @retval `NO_DEVICE`
         *          If no block-device was found.
         * 
         * @retval `NULL_POINTER`
         *          If the buffer-pointer is a `nullptr`.
         * 
         * @retval `INTERNAL_ERROR`
         *          If an internal unknown error occurs.
         * 
         * @retval `INVALID_PARAMETER`
         *          If the blocks to transfer is `0`.
         * 
         * @retval `TOO_LARGE`
         *          If the blocks to transfer exceed the 
         *          maximum allowed amount.
         * 
         * @retval `TOO_SMALL`
         *          If the buffer size is too smal.
         * 
         * @retval `TIMEOUT`
         *          If no response is received in the timeout period.
         * 
         * @retval `IO_ERROR`
         *          If an error is reported during the polls.
         * 
         * @retval `DEVICE_FAULT`
         *          If the device enters an error state.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        _API_
        [[nodiscard]]
        _status_t
        store(_INOUT_ Block_Device_Operation& operation) noexcept;


        /**
         * @brief Gets the size of one sector.
         * 
         * @note Can be called without any driver initialisation.
         * 
         * @retval sector byte size
         */
        _API_
        [[nodiscard]]
        static 
        uint32_t
        block_size() noexcept;
    };
} // namespace drivers::storage
