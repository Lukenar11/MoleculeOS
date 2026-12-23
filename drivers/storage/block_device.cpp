#include "include/drivers/storage/block_device.hpp"

#include <include/stdlib/status.hpp>


namespace kernel::sys
{
    void_t 
    panic(const char_t* message) noexcept;

    void_t 
    disable_interrupts();

    void_t 
    enable_interrupts();
} // namespace kernel::sys


namespace drivers::storage
{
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
    Block_Device::validate_transfer_request(_IN_ const uint16_t* const buffer,
                                            _IN_ const uint32_t buffer_byte_size,
                                            _IN_ const uint32_t block_offset,
                                            _IN_ const uint32_t to_transfer) 
                                            const noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        uint32_t required_bytes = 0;
        uint32_t buffer_address = 0;
        uint32_t absolute_start = 0;

        if (capabilities.block_count == 0) [[unlikely]] {
            status = stdlib::Status::NO_DEVICE;
            goto cleanup;
        }

        if (!buffer) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (capabilities.block_byte_size == 0 ||
            capabilities.max_blocks_per_transfer == 0) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
            goto cleanup;
        }

        if (to_transfer == 0) [[unlikely]] {
            status = stdlib::Status::INVALID_PARAMETER;
            goto cleanup;
        }

        if (to_transfer > capabilities.max_blocks_per_transfer) [[unlikely]] {
            status = stdlib::Status::TOO_LARGE;
            goto cleanup;
        }

        if (block_offset >= capabilities.block_count ||
            to_transfer > (capabilities.block_count - block_offset)) 
            [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
            goto cleanup;
        }

        if (to_transfer > (stdlib::UINT32_MAX / capabilities.block_byte_size))
            [[unlikely]] {
            status = stdlib::Status::TOO_LARGE;
            goto cleanup;
        }

        required_bytes = to_transfer * capabilities.block_byte_size;

        if (required_bytes > buffer_byte_size) [[unlikely]] {
            status = stdlib::Status::TOO_SMALL;
            goto cleanup;
        }

        buffer_address = reinterpret_cast<uint32_t>(buffer);

        if ((required_bytes - 1) > (stdlib::UINT32_MAX - buffer_address)) 
            [[unlikely]] {
            status = stdlib::Status::INVALID_PARAMETER;
            goto cleanup;
        }

        if (block_offset > (stdlib::UINT32_MAX - capabilities.start_block)) 
            [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
            goto cleanup;
        }

        absolute_start = capabilities.start_block + block_offset;

        if ((to_transfer - 1) > (stdlib::UINT32_MAX - absolute_start)) 
            [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
            goto cleanup;
        }

    cleanup:
        return status;
    }
    

    /**
     * @brief Initializes the block-device driver.
     * 
     * @param capabilities Properties about the storage access driver.
     */
    _API_
    void_t
    Block_Device::init() noexcept {
        _status_t status = backend.init(capabilities);

        if (status != stdlib::Status::SUCCESS) [[unlikely]] {
            kernel::sys::panic("Block_Device init failed!");
        }
    }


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
    Block_Device::load(_INOUT_ Block_Device_Operation& operation) noexcept {
        kernel::sys::disable_interrupts();

        _status_t status = validate_transfer_request(operation.buffer,
                                                     operation.buffer_byte_size,
                                                     operation.block_offset,
                                                     operation.block_count);

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            status = backend.load(operation);
        }

        kernel::sys::enable_interrupts();
        
        return status;
    }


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
    Block_Device::store(_INOUT_ Block_Device_Operation& operation) noexcept {
        kernel::sys::disable_interrupts();

        _status_t status = validate_transfer_request(operation.buffer, 
                                                     operation.buffer_byte_size,
                                                     operation.block_offset,
                                                     operation.block_count);

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            status = backend.store(operation);
        }

        kernel::sys::enable_interrupts();

        return status;
    }


    /**
     * @brief Gets the size of one block.
     * 
     * @note Can be called without any driver initialisation.
     * 
     * @retval block byte size
     */
    _API_
    [[nodiscard]] 
    uint32_t
    Block_Device::block_size() noexcept {
        return Backend::block_size();
    }
} // namespace drivers::storage
