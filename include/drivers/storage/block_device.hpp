#pragma once

#include "drivers/storage/ata_programmable_io.hpp"

#include <include/stdlib/sal.hpp>
#include <include/stdlib/types.hpp>


namespace drivers::storage
{
    class Block_Device final {
    private:
        ATA_Programmable_IO driver;
        Storage_Capabilities capabilities;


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
        void
        init() noexcept;


        /**
         * @brief Performs a read
         *        operations over a specific block range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start-block and block-count.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the address is to smal or is to not supported.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If the addressing-format are not supported.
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
        load_sectors(_INOUT_ Block_Device_Operation& operation) noexcept;


        /**
         * @brief Performs a write
         *        operations over a specific block range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start-block and block-count.^
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the address is to smal or is to not supported.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If the addressing-format are not supported.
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
        store_sectors(_INOUT_ Block_Device_Operation& operation) noexcept;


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
        sector_size() noexcept;
    };
} // namespace drivers::storage
