#include "include/drivers/storage/block_device.hpp"


namespace kernel::sys
{
    void 
    panic(const char_t* message) noexcept;
} // namespace kernel::sys


namespace drivers::storage
{
    /**
     * @brief Checks whether a memory access operation is within the
     *        allowed LBA range.
     *
     * @param buffer       Pointer to a buffer for sector data.
     * @param buffer_size  Buffer byte size.
     * @param relative_lba LBA start address.
     * @param to_transfer  Number of sectors to read or write.
     *
     * @retval `status::NULL_POINTER | status::flags::PARAM_A`
     *          If `buffer` is a `nullptr`.
     * 
     * @retval `status::BUFFER_TOO_SMALL | status::flags::PARAM_B`
     *          If `buffer_size` is too small for the requested transfer.
     *
     * @retval `status::ATA_INVALID_LBA | status::flags::PARAM_C`
     *          If `relative_lba` is outside the valid partition range or 
     *          the requested transfer range exceeds the partition length.
     *
     * @retval `status::ATA_INVALID_SECTOR_COUNT | status::flags::PARAM_D`
     *          If `to_transfer` is `0` or exceeds the 
     *          allowed maximum sectorcount.
     * 
     * @retval `status::ATA_NO_DEVICE`
     *          If no device is configured.
     *
     * @retval `status::SUCCESS`
     *          Default case.
     */
    [[nodiscard]] 
    status_t
    Block_Device::validate_transfer_request(_IN_ const uint16_t* const buffer,
                                            _IN_ const uint32_t buffer_byte_size,
                                            _IN_ const uint32_t block_offset,
                                            _IN_ const uint32_t to_transfer)
                                            const noexcept {
        status_t status = status::SUCCESS;

        if (capabilities.block_count == 0) [[unlikely]] {
            status = status::ATA_NO_DEVICE;
            goto cleanup;
        }

        if (!buffer) [[unlikely]] {
            status = status::NULL_POINTER | status::flags::PARAM_A;
            goto cleanup;
        }

        if (capabilities.block_byte_size == 0 ||
            capabilities.max_blocks_per_transfer == 0) [[unlikely]] {
            status = status::FAIL;
            goto cleanup;
        }

        if (to_transfer == 0 ||
            to_transfer > capabilities.block_count ||
            to_transfer > capabilities.max_blocks_per_transfer) [[unlikely]] {
            status = status::ATA_INVALID_SECTOR_COUNT | status::flags::PARAM_D;
            goto cleanup;
        }

        if (capabilities.block_byte_size == 0) [[unlikely]] {
            status = status::FAIL;
            goto cleanup;
        }

        if (to_transfer > (buffer_byte_size / capabilities.block_byte_size)) [[unlikely]] {
            status = status::BUFFER_TOO_SMALL | status::flags::PARAM_B;
            goto cleanup;
        }

        if (block_offset >= capabilities.block_count ||
            to_transfer > (capabilities.block_count - block_offset)) 
            [[unlikely]] {
            status = status::ATA_INVALID_LBA | status::flags::PARAM_C;
            goto cleanup;
        }

        if (block_offset > (stdlib::UINT32_MAX - capabilities.start_block)) 
            [[unlikely]] {
            status = status::ATA_INVALID_LBA | status::flags::PARAM_B;
            goto cleanup;
        }

        if ((to_transfer - 1) >
            (stdlib::UINT32_MAX - capabilities.start_block + block_offset)) [[unlikely]] {
            status = status::ATA_INVALID_LBA | status::flags::PARAM_B;
            goto cleanup;
        }

        if (to_transfer * capabilities.block_byte_size > 
            (stdlib::UINT32_MAX - reinterpret_cast<uint32_t>(buffer)))
            [[unlikely]] {
            status = status::FAIL;
            goto cleanup;
        }

        if (sector_count > MAX_ALLOWED_SECTOR_COUNT) [[unlikely]] {
            status = stdlib::Status::TOO_LARGE;
            goto cleanup;
        }

    cleanup:
        return status;
    }


    _API_
    Block_Device::Block_Device() noexcept {
        status_t status = driver.init(capabilities);

        if (status != status::SUCCESS) [[unlikely]] {
            kernel::sys::panic("Block_Device init failed!");
        }
    }


    /**
     * @brief Performings chunked read
     *        operations over a specific sector range.
     *
     * @param operation Operation struct with buffer pointer,
     *                  start LBA and sector count.
     * 
     * @note If `operation.sector_count` is `0`, 
     *       the `operation.sector_count` isset to `256`.
     * 
     * @retval `status::NULL_POINTER`
     *          If `buffer` is a `nullptr`.
     *
     * @retval `status::BUFFER_TOO_SMALL`
     *          If `buffer_size` is too small for the requested transfer.
     * 
     * @retval `status::ATA_INVALID_LBA`
     *          If `relative_lba` is outside the valid partition range or 
     *          the requested transfer range exceeds the partition length.
     *
     * @retval `status::ATA_INVALID_SECTOR_COUNT`
     *          If `sector_count` exceeds the allowed maximum sectorcount.
     * 
     * @retval `status::ATA_NO_DEVICE`
     *          If no device is configured.
     *
     * @retval `status::ATA_ERROR`
     *          If an error is reported during the transfer.
     *
     * @retval `status::ATA_DEVICE_FAULT`
     *          If the device enters an error state.
     *
     * @retval `status::ATA_TIMEOUT`
     *          If no response is received in the timeout period.
     *
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_
    [[nodiscard]]
    status_t
    Block_Device::load_sectors(_INOUT_ Block_Device_Operation& operation) 
                               noexcept {
        status_t status = validate_transfer_request(operation.buffer,
                                                    operation.buffer_byte_size,
                                                    operation.block_offset,
                                                    operation.block_count);

        if (status == status::SUCCESS) [[likely]] {
            status = driver.load_sectors(operation);
        }
        
        return status;
    }


    /**
     * @brief Performings chunked write
     *        operations over a specific sector range.
     *
     * @param operation Operation struct with buffer pointer,
     *                  start LBA and sector count.
     * 
     * @note If `operation.sector_count` is `0`, 
     *       the `operation.sector_count` isset to `256`.
     * 
     * @retval `status::NULL_POINTER`
     *          If `buffer` is a `nullptr`.
     *
     * @retval `status::BUFFER_TOO_SMALL`
     *          If `buffer_size` is too small for the requested transfer.
     * 
     * @retval `status::ATA_INVALID_LBA`
     *          If `relative_lba` is outside the valid partition range or 
     *          the requested transfer range exceeds the partition length.
     *
     * @retval `status::ATA_INVALID_SECTOR_COUNT`
     *          If `sector_count` exceeds the allowed maximum sectorcount.
     * 
     * @retval `status::ATA_NO_DEVICE`
     *          If no device is configured.
     *
     * @retval `status::ATA_ERROR`
     *          If an error is reported during the transfer.
     *
     * @retval `status::ATA_DEVICE_FAULT`
     *          If the device enters an error state.
     *
     * @retval `status::ATA_TIMEOUT`
     *          If no response is received in the timeout period.
     *
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_
    [[nodiscard]]
    status_t
    Block_Device::store_sectors(_INOUT_ Block_Device_Operation& operation) 
                                noexcept {
        status_t status = validate_transfer_request(operation.buffer, 
                                                    operation.buffer_byte_size,
                                                    operation.block_offset,
                                                    operation.block_count);

        if (status == status::SUCCESS) [[likely]] {
            status = driver.store_sectors(operation);
        }

        return status;
    }
} // namespace drivers::storage
