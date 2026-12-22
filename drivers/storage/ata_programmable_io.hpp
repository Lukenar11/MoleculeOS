/**
 * @brief Defines the driver API for ATA-PIO storage access (PATA 40-Pin).
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The driver only supports 28-Bit LBA's, for the sake of simplicity.
 * @note The driver is used as hardware-backend for the block-device driver.
 */


#pragma once

#include <include/drivers/storage/interface.hpp>
#include <include/drivers/storage/types.hpp>


namespace drivers::storage
{
    /**
     * @brief Provides an ATA-PIO driver for storage access.
     * 
     * @details Implements storage access to the 
     *          classic PATA 40-Pin hard drives.
     * 
     * @details Supports data transfer from RAM to the hard drive and
     *          data transfer from the hard drive to the RAM,
     *          based on a starting LBA28 address and 
     *          a number of sectors to be transferred.
     */
    class ATA_Programmable_IO : public Interface<ATA_Programmable_IO, 
                                                 Block_Device_Operation> {
    private:
        static constexpr uint32_t MAX_ALLOWED_SECTOR_COUNT = 256;
        static constexpr uint32_t CHUNK_SECTORS            = 8;

        static constexpr uint32_t MAX_RETRIES = 4;
        static constexpr diff_t MAX_POLLS     = 5'000'000;

        static constexpr uint32_t SECTOR_SIZE      = 512;                                
        static constexpr uint32_t SECTOR_WORD_SIZE = SECTOR_SIZE / 
                                                     sizeof(uint16_t);

        static constexpr uint32_t ATA_LBA28_MAX       = 0x0FFFFFFF;
        static constexpr uint16_t ATA_LBA_SUPPORT_BIT = 0x0200;

        static constexpr uint8_t NIBBLE_MASK = 0x0F;
        static constexpr uint8_t BYTE_MASK   = 0xFF;

        enum class Driver_Status  : uint8_t;
        enum class Driver_Error   : uint8_t;
        enum class Driver_Command : uint8_t;
        enum class Driver_Control : uint8_t;
        enum class Driver_Port    : uint16_t;
        enum class Driver_Device  : uint8_t;

        enum class Driver_Action : uint8_t;

        Driver_Action driver_action;

        struct Identify_Data final {
            uint32_t partition_length        = 0;
            uint32_t lba_start_address       = 0;
            uint16_t device_control_register = 0;
            uint16_t io_port_base            = 0;
            uint16_t error_port              = 0;
            uint16_t status_port             = 0;
            uint8_t drive_select_flags       = 0;
            uint8_t lba_flags                = 0;
            bool_t lba_supported             = false;
        }
        identify_data;


        static_assert(CHUNK_SECTORS <= MAX_ALLOWED_SECTOR_COUNT, 
                      "CHUNK_SECTORS <= MAX_ALLOWED_SECTOR_COUNT");

        static_assert(CHUNK_SECTORS > 0);
        static_assert(CHUNK_SECTORS <= 256);


        /**
         * @brief Polls the ATA status register until busy clears or 
         *        an error appeared.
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
        [[nodiscard]] 
        _status_t 
        wait_until_unbusy_or_error() const noexcept;


        /**
         * @brief Introduces a delay of ~400 ns.
         *
         * @note The ATA specification requires a minimum delay of 400 ns 
         *       after certain operations.
         * 
         * @details The delay is implemented by reading the 
         *          ATA bus multiple times (each read operation taking ~100ns).
         * 
         * @details Since a read operation does not take exactly 100ns,
         *          a delay of 500 ns is introduced as a safety measure.
         */
        void_t 
        delay() const noexcept;


        /**
         * @brief Performs a software reset of the hard drive and waits
         *        until the controller is operational again.
         */
        void_t 
        reset_driver() const noexcept;


        /**
         * @brief Handles retryable ATA errors and updates the retry counter.
         * 
         * @param retries 
         *        Retry counter that may be adjusted for certain errors.
         * 
         * @return `true`/`false` 
         *          If the ATA error is not retryable.
         */
        [[nodiscard]]
        bool_t
        handle_retryable_ata_error(_INOUT_ int32_t& retries) const noexcept;


        /**
         * @brief Polls the ATA status register until device ready is set or 
         *        an error appeared.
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
        [[nodiscard]] 
        _status_t 
        wait_until_ready_or_error() const noexcept;


        /**
         * @brief Issues the ATA command `IDENTIFY` for the 
         *        currently selected drive.
         *
         * @param drive_select Drive/Head register value, 
         *                     selecting master or slave.
         */
        void_t
        issue_identify_command(_IN_ const uint8_t drive_select) const noexcept;


        /**
         * @brief Tries to identify a single device on the 
         *        already configured ATA channel, 
         *        with retries and error handling.
         *
         * @param id_command_buffer Pointer to a buffer for the 
         *                          `IDENTIFY` data.
         * @param drive_select      Drive/Head register value,
         *                          selecting master or slave.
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
        [[nodiscard]]
        _status_t
        try_drive_identify(_OUT_ uint16_t* const id_command_buffer,
                           _IN_  const uint8_t drive_select) const noexcept;


        /**
         * @brief Uses the ATA command `IDENTIFY` to retrieve the
         *        hard drive's identification data.
         *
         * @param id_command_buffer Pointer to a buffer for the 
         *                          `IDENTIFY` data.
         * @param drive_select      Drive/Head register value, 
         *                          selecting master or slave.
         * @param io_base           Base I/O port of the ATA channel.
         * @param control_register  Control register port of the ATA channel.
         * @param lba_mode          Drive/Head register base flags for the
         *                          LBA operation.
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
        [[nodiscard]] 
        _status_t 
        identify_drive(_OUT_ uint16_t* const id_command_buffer,
                       _IN_  const uint8_t drive_select,
                       _IN_  const uint16_t io_base,
                       _IN_  const uint16_t control_register,
                       _IN_  const uint8_t lba_mode) noexcept;


        /**
         * @brief Probes an ATA channel (master + slave) and configures the 
         *        driver if a valid hard drive is detected.
         *
         * @param io_port          Base I/O port of the ATA channel.
         * @param control_register Control register port of the ATA channel.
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
         * @retval `UNSUPPORTED_OPERATION`
         *          If LBA-Addressing are not supported.
         * 
         * @retval `NO_DEVICE`
         *          If no block-device was found.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        [[nodiscard]]
        _status_t 
        probe_and_configure_channel(_IN_ const uint16_t io_port,
                                    _IN_ const uint16_t control_register) 
                                    noexcept;


        /**
         * @brief Checks if an ATA channel is valid.
         * 
         * @param io_port          Base I/O port of the ATA channel.
         * @param control_register Control register port of the ATA channel.
         * 
         * @return `true`/`false`
         *          If the ATA channel is valid or not valid
         */
        [[nodiscard]]
        bool_t
        is_valid_channel(_IN_ const uint16_t io_port,
                         _IN_ const uint16_t control_register) 
                         const noexcept;


        /**
         * @brief Initializes one ATA channel and 
         *        retries probing on transient errors.
         *
         * @param io_port          Base I/O port of the ATA channel.
         * @param control_register Control register port of the ATA channel.
         * 
         * @retval `INVALID_PARAMETER`
         *          If the given ATA channel parameters are invalid. 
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
         * @retval `UNSUPPORTED_OPERATION`
         *          If LBA-Addressing are not supported.
         *
         * @retval `NO_DEVICE`
         *          If no block-device was found.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        [[nodiscard]]
        _status_t
        init_channel(_IN_ const uint16_t io_port, 
                     _IN_ const uint16_t control_register) noexcept;


        /**
         * @brief Performs a `PIO` read or write operation 
         *        for a given number of sectors.
         *
         * @param buffer       Pointer to a buffer for the sector data.
         * @param sector_count Number of sectors to transfer.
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
        [[nodiscard]] 
        _status_t
        transfer_sector_data(_INOUT_ uint16_t*& buffer,
                             _IN_    const uint32_t sector_count) const noexcept;


        /**
         * @brief Performs a `PIO` read or write operation for 
         *        a given number of sectors, flushes the hard-drive cache and 
         *        waits if an `WRITE` operation is performed.
         * 
         * @param buffer       Pointer to a buffer for sector data.
         * @param sector_count Number of sectors to transfer.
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
        [[nodiscard]]
        _status_t
        run_pio_transfer(_INOUT_ uint16_t*& buffer,
                         _IN_    const uint32_t sector_count) const noexcept;


        /**
         * @brief Executes a complete ATA-PIO read or write operation starting
         *        at a specific LBA address.
         *
         * @param buffer       Pointer to a buffer for sector data.
         * @param absolute_lba absolute LBA start address.
         * @param sector_count Number of sectors to transfer.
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
        [[nodiscard]] 
        _status_t 
        start_pio_transfer(_INOUT_ uint16_t*& buffer,
                           _IN_    const uint32_t absolute_lba,
                           _IN_    const uint32_t sector_count) const noexcept;


        /**
         * @brief Tries to transfer one sector chunk, 
         *        with error and retries handling.
         *
         * @param buffer       Pointer to a buffer for sector data.
         * @param absolute_lba LBA start address.
         * @param sector_count Number of sectors to read or write.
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
        [[nodiscard]]
        _status_t
        try_chunk_transfer(_INOUT_ uint16_t*& buffer,
                           _IN_    const uint32_t absolute_lba,
                           _IN_    const uint32_t sector_count) const noexcept;


        /**
         * @brief Checks whether a memory access operation is within the
         *        allowed LBA range.
         *
         * @param relative_lba absolute LBA start address.
         * @param absolute_lba LBA start address.
         * @param sector_count Number of sectors to read or write.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the relative and 
         *          absolute LBA is to smal or is to not supported.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If LBA-Addressing are not supported.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        [[nodiscard]]
        _status_t
        validate_transfer_request(_IN_ const uint32_t relative_lba,
                                  _IN_ const uint32_t absolute_lba,
                                  _IN_ const uint32_t sector_count) 
                                  const noexcept;


        /**
         * @brief Performs chunked read/write
         *        operations over a specific sector range.
         *
         * @param buffer       Pointer to a buffer for sector data.
         * @param relative_lba LBA start address.
         * @param sector_count Number of sectors to transfer.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the relative and 
         *          absolute LBA is to smal or is to not supported.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If LBA-Addressing are not supported.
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
        [[nodiscard]]
        _status_t 
        execute_transfer_request(_INOUT_ uint16_t*& buffer,
                                 _IN_    uint32_t relative_lba,
                                 _IN_    uint32_t sector_count) noexcept;


    public:
        /**
         * @brief Nulls the ATA-PIO driver.
         */
        _API_
        ATA_Programmable_IO() noexcept;


        /**
         * @brief Uninitializes the ATA-PIO driver.
         * 
         * @note Is declared as default.
         */
        _API_
        ~ATA_Programmable_IO() noexcept = default;


        /**
         * @brief Initializes the ATA-PIO driver.
         * 
         * @param capabilities Properties about the storage access driver.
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
         * @retval `UNSUPPORTED_OPERATION`
         *          If LBA-Addressing are not supported.
         * 
         * @retval `INTERNAL_ERROR`
         *          If an internal unknown error occurs.
         * 
         * @retval `NO_DEVICE`
         *          If no block-device was found.
         * 
         * @retval `SUCCESS`
         *          default case
         */
        _API_
        [[nodiscard]]
        _status_t
        init(_OUT_ Storage_Capabilities& capabilities) noexcept override;


        /**
         * @brief Performs chunked read
         *        operations over a specific sector range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start LBA and sector count.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the relative and 
         *          absolute LBA is to smal or is to not supported.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If LBA-Addressing are not supported.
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
        load(_INOUT_ Block_Device_Operation& operation) noexcept override;


        /**
         * @brief Performs chunked write
         *        operations over a specific sector range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start LBA and sector count.
         * 
         * @retval `OUT_OF_BOUNDS`
         *          If the relative and 
         *          absolute LBA is to smal or is to not supported.
         * 
         * @retval `UNSUPPORTED_OPERATION`
         *          If LBA-Addressing are not supported.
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
        store(_INOUT_ Block_Device_Operation& operation) noexcept override;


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
