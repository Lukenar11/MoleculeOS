/**
 * @brief Implements an driver for ATA-PIO storage access (PATA 40-Pin).
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note The driver only supports 28-Bit LBA's, for the sake of simplicity.
 * @note The driver is used as hardware-backend for the block-device driver.
 */


#include "ata_programmable_io.hpp"

#include <include/stdlib/array.hpp>
#include <include/stdlib/platform_io.hpp>


namespace drivers::storage
{
    /**
     * @brief Defines the available ATA status codes.
     * 
     * @details The values ​​correspond to the status codes from the 
     *          ATA status register, defined by the ATA specification.
     */
    enum class ATA_Programmable_IO::Driver_Status : uint8_t {
        ERR  = 0x01,
        DRQ  = 0x08,
        DF   = 0x20,
        DRDY = 0x40,
        BSY  = 0x80
    };


    /**
     * @brief Defines the available ATA error codes.
     * 
     * @details The values ​​correspond to the error codes from the 
     *          ATA error register, defined by the ATA specification.
     */
    enum class ATA_Programmable_IO::Driver_Error : uint8_t {
        AMNF  = 0x01,
        TK0NF = 0x02,
        ABRT  = 0x04,
        MCR   = 0x08,
        IDNF  = 0x10,
        MC    = 0x20,
        UNC   = 0x40,
        BBK   = 0x80
    };


    /**
     * @brief Defines the available ATA command codes.
     * 
     * @details The values correspond to the command register codes
     *          defined by the ATA specification.
     */
    enum class ATA_Programmable_IO::Driver_Command : uint8_t {
        READ_SECTORS    = 0x20,
        WRITE_SECTORS   = 0x30,
        FLUSH_CACHE     = 0xE7,
        IDENTIFY_DEVICE = 0xEC        
    };


    /**
     * @brief Defines the available ATA control register flags.
     * 
     * @details The values correspond to the control register bits,
     *          defined by the ATA specification.
     */
    enum class ATA_Programmable_IO::Driver_Control : uint8_t {
        DCR_DEFAULT = 0x00,
        RST         = 0x04
    };


    /**
     * @brief Defines the available ATA I/O and control port base addresses.
     * 
     * @details The values correspond to the standard primary and secondary
     *          ATA channel base addresses for the data and control registers.
     */
    enum class ATA_Programmable_IO::Driver_Port : uint16_t {
        IDE_SECONDARY_IO_BASE  = 0x0170,
        IDE_PRIMARY_IO_BASE    = 0x01F0,
        IDE_SECONDARY_DCR_BASE = 0x0376,
        IDE_PRIMARY_DCR_BASE   = 0x03F6
    };


    /**
     * @brief Defines the available ATA device select values.
     * 
     * @details The values correspond to the Drive/Head register base values
     *          used to select the master or slave device and to prepare the
     *          Drive/Head register for ATA access.
     */
    enum class ATA_Programmable_IO::Driver_Device : uint8_t {
        MASTER_SELECT = 0xA0,
        SLAVE_SELECT  = 0xB0,
        MASTER        = 0xE0,
        SLAVE         = 0xF0
    };


    /**
     * @brief Defines driver action states.
     * 
     * @note This is an abstract representation of the 
     *       user requested driver operation and 
     *       has nothing to do with the ATA protocol.
     */
    enum class ATA_Programmable_IO::Driver_Action : uint8_t {
        NONE  = 0x00,
        READ  = 0x01,
        WRITE = 0x02
    };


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
    ATA_Programmable_IO::wait_until_unbusy_or_error() const noexcept {
        _status_t status   = stdlib::Status::TIMEOUT;
        uint8_t ata_status = 0;

        for (diff_t timeout = MAX_POLLS; timeout >= 0; --timeout) [[likely]] {
            ata_status = stdlib::byte_input(identify_data.status_port);

            if (ata_status & static_cast<uint8_t>(Driver_Status::BSY)) {
                continue;
            }

            if (ata_status & static_cast<uint8_t>(Driver_Status::ERR)) {
                status = stdlib::Status::IO_ERROR;
                break;
            }

            if (ata_status & static_cast<uint8_t>(Driver_Status::DF)) {
                status = stdlib::Status::DEVICE_FAULT;
                break;
            }

            if (!(ata_status & static_cast<uint8_t>(Driver_Status::DRDY)) ||
                 (ata_status & static_cast<uint8_t>(Driver_Status::DRQ))) {
                continue;
            }

            status = stdlib::Status::SUCCESS;
            break;
        }

        return status;
    }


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
    ATA_Programmable_IO::delay() const noexcept {
        for (size_t ns_delay = 0; ns_delay < 5; ns_delay++) [[likely]] {
            stdlib::byte_input(identify_data.device_control_register);
        }
    }


    /**
     * @brief Performs a software reset of the hard drive and waits
     *        until the controller is operational again.
     */
    void_t 
    ATA_Programmable_IO::reset_driver() const noexcept {
        stdlib::byte_output(identify_data.device_control_register, 
                            static_cast<uint8_t>(Driver_Control::RST));

        // 10µs delay
        for (size_t reset_delay = 0; reset_delay < 20; reset_delay++) 
             [[likely]] {
            delay();
        }

        stdlib::byte_output(identify_data.device_control_register, 
                            static_cast<uint8_t>(Driver_Control::DCR_DEFAULT));

        delay();

        uint8_t ata_status = 0;
        
        for (diff_t timeout = MAX_POLLS; timeout >= 0; --timeout) [[likely]] {
            ata_status = stdlib::byte_input(identify_data.status_port);

            if (!(ata_status & static_cast<uint8_t>(Driver_Status::BSY)) && 
                 (ata_status & static_cast<uint8_t>(Driver_Status::DRDY))) {
                break;
            }
        }
    }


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
    ATA_Programmable_IO::handle_retryable_ata_error(_INOUT_ int32_t& retries) 
                                                    const noexcept {
        bool_t is_retryable = false;

        const 
        uint8_t error_register = stdlib::byte_input(identify_data.error_port);

        reset_driver();

        if (error_register & (static_cast<uint8_t>(Driver_Error::MC) |
                              static_cast<uint8_t>(Driver_Error::MCR))) {
            is_retryable = true;
        }
        else if (error_register & static_cast<uint8_t>(Driver_Error::TK0NF)) {
            retries      = 1;
            is_retryable = true;
        }
        
        return is_retryable;
    }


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
    ATA_Programmable_IO::wait_until_ready_or_error() const noexcept {
        _status_t status   = stdlib::Status::TIMEOUT;
        uint8_t ata_status = 0;

        for (diff_t timeout = MAX_POLLS; timeout >= 0; --timeout)[[likely]] {
            ata_status = stdlib::byte_input(identify_data.status_port);

            if (ata_status & static_cast<uint8_t>(Driver_Status::BSY)) {
                continue;
            }

            if (ata_status & static_cast<uint8_t>(Driver_Status::ERR)) {
                status = stdlib::Status::IO_ERROR;
                break;
            }

            if (ata_status & static_cast<uint8_t>(Driver_Status::DF)) {
                status = stdlib::Status::DEVICE_FAULT;
                break;
            }

            if (ata_status & static_cast<uint8_t>(Driver_Status::DRQ)) {
                status = stdlib::Status::SUCCESS;
                break;
            }
        }

        return status;
    }


    /**
     * @brief Issues the ATA command `IDENTIFY` for the 
     *        currently selected drive.
     *
     * @param drive_select Drive/Head register value, 
     *                     selecting master or slave.
     */
    void_t
    ATA_Programmable_IO::issue_identify_command(_IN_ const uint8_t drive_select) 
                                                const noexcept {
        stdlib::byte_output(identify_data.io_port_base + 6, 
                            drive_select);
        delay();

        stdlib::byte_output(identify_data.io_port_base + 7, 
                            static_cast<uint8_t>(Driver_Command::IDENTIFY_DEVICE));
        delay();
    };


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
    ATA_Programmable_IO::try_drive_identify(_OUT_ uint16_t* const id_command_buffer,
                                            _IN_  const uint8_t drive_select) 
                                            const noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        reset_driver();
        issue_identify_command(drive_select);

        for (diff_t retries = MAX_RETRIES; retries >= 0; --retries) 
             [[likely]] {
            status = wait_until_ready_or_error();

            if (status == stdlib::Status::SUCCESS) {
                stdlib::word_input_stream(identify_data.io_port_base, 
                                          SECTOR_WORD_SIZE, 
                                          id_command_buffer);
                break;
            }
            else if (status == stdlib::Status::IO_ERROR &&
                     handle_retryable_ata_error(retries)) {
                delay();
                issue_identify_command(drive_select);

                continue;
            }
            else {
                if (retries == 0) {
                    break;
                }

                reset_driver();
                issue_identify_command(drive_select);

                continue;
            }
        }

        return status;
    }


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
    ATA_Programmable_IO::identify_drive(_OUT_ uint16_t* const id_command_buffer,
                                        _IN_  const uint8_t drive_select,
                                        _IN_  const uint16_t io_base,
                                        _IN_  const uint16_t control_register,
                                        _IN_  const uint8_t lba_mode)
                                        noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        identify_data.io_port_base            = io_base;
        identify_data.status_port             = identify_data.io_port_base + 7;
        identify_data.error_port              = identify_data.io_port_base + 1;
        identify_data.device_control_register = control_register;
        identify_data.drive_select_flags      = drive_select;
        identify_data.lba_flags               = lba_mode;

        status = try_drive_identify(id_command_buffer, drive_select);
        
        if (status == stdlib::Status::SUCCESS) [[likely]] {
            identify_data.lba_supported = id_command_buffer[49] & 
                                          ATA_LBA_SUPPORT_BIT;
        }

        return status;
    }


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
    ATA_Programmable_IO::probe_and_configure_channel(_IN_ const uint16_t io_port,
                                                     _IN_ const uint16_t control_register)
                                                     noexcept {
        _status_t status      = stdlib::Status::NO_DEVICE;
        uint32_t storage_size = 0;

        stdlib::Array<uint16_t, SECTOR_WORD_SIZE> id_command_buffer;

        const struct Device_Config final {
            uint8_t drive_select = 0;
            uint8_t lba_mode     = 0;
        }
        devices[] = {
            { 
                static_cast<uint8_t>(Driver_Device::MASTER_SELECT), 
                static_cast<uint8_t>(Driver_Device::MASTER)
            },
        
            {
                static_cast<uint8_t>(Driver_Device::SLAVE_SELECT),  
                static_cast<uint8_t>(Driver_Device::SLAVE)
            }
        };

        for (const auto& device : devices) [[likely]] {
            status = identify_drive(id_command_buffer.data(),
                                    device.drive_select,
                                    io_port,
                                    control_register,
                                    device.lba_mode);

            if (status == stdlib::Status::IO_ERROR ||
                status == stdlib::Status::TIMEOUT ||
                status == stdlib::Status::DEVICE_FAULT) {
                reset_driver();
            }

            if (!identify_data.lba_supported) {
                status = stdlib::Status::UNSUPPORTED_OPERATION;
                continue;
            }

            storage_size = (static_cast<uint32_t>(id_command_buffer[61]) << 16) |
                            static_cast<uint32_t>(id_command_buffer[60]);

            identify_data.io_port_base            = io_port;
            identify_data.device_control_register = control_register;
            identify_data.lba_start_address       = 0;

            if (storage_size > ATA_LBA28_MAX) {
                identify_data.partition_length = ATA_LBA28_MAX;
            }
            else {
                identify_data.partition_length = storage_size;
            }

            break;
        }

        return status;
    }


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
    ATA_Programmable_IO::is_valid_channel(_IN_ const uint16_t io_port,
                                          _IN_ const uint16_t control_register) 
                                          const noexcept {
        return (io_port == 
                static_cast<uint16_t>(Driver_Port::IDE_PRIMARY_IO_BASE) &&
                control_register == 
                static_cast<uint16_t>(Driver_Port::IDE_PRIMARY_DCR_BASE)) ||
               (io_port == 
                static_cast<uint16_t>(Driver_Port::IDE_SECONDARY_IO_BASE) &&
                control_register == 
                static_cast<uint16_t>(Driver_Port::IDE_SECONDARY_DCR_BASE));
    }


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
    ATA_Programmable_IO::init_channel(_IN_ const uint16_t io_port,
                                      _IN_ const uint16_t control_register) 
                                      noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        if (!is_valid_channel(io_port, control_register)) [[unlikely]] {
            status = stdlib::Status::INVALID_PARAMETER;
        }
        else [[likely]] {
            for (diff_t retries = MAX_RETRIES; retries >= 0; --retries) 
                 [[unlikely]] {
                status = probe_and_configure_channel(io_port, 
                                                     control_register);

                if (status == stdlib::Status::NO_DEVICE || 
                    status == stdlib::Status::SUCCESS) {
                    break;
                }

                continue;
            }
        }

        return status;
    }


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
    ATA_Programmable_IO::transfer_sector_data(_INOUT_ uint16_t*& buffer,
                                              _IN_    const uint32_t sector_count) 
                                              const noexcept { 
        _status_t status = stdlib::Status::SUCCESS;

        for (size_t sector = 0; sector < sector_count; sector++) [[likely]] {
            delay();

            status = wait_until_ready_or_error();

            if (status != stdlib::Status::SUCCESS) [[likely]] {
                break;
            }

            if (driver_action == Driver_Action::READ) {
                stdlib::word_input_stream(identify_data.io_port_base,
                                          SECTOR_WORD_SIZE,
                                          buffer);
            }
            else {
                stdlib::word_output_stream(identify_data.io_port_base,
                                           SECTOR_WORD_SIZE,
                                           buffer);
            }

            buffer += SECTOR_WORD_SIZE;

            delay();
        }

        return status;
    }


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
    ATA_Programmable_IO::run_pio_transfer(_INOUT_ uint16_t*& buffer,
                                          _IN_    const uint32_t sector_count) 
                                          const noexcept {
        _status_t status = transfer_sector_data(buffer, sector_count);

        if (status == stdlib::Status::SUCCESS) [[unlikely]] {
            status = wait_until_unbusy_or_error();

            if (status == stdlib::Status::SUCCESS &&
                driver_action == Driver_Action::WRITE) [[likely]] {
                stdlib::byte_output(identify_data.io_port_base + 7,
                                    static_cast<uint8_t>(Driver_Command::FLUSH_CACHE));
                    
                status = wait_until_unbusy_or_error();
            }
        }

        return status;
    }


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
    ATA_Programmable_IO::start_pio_transfer(_INOUT_ uint16_t*& buffer,
                                            _IN_    const uint32_t absolute_lba,
                                            _IN_    const uint32_t sector_count) 
                                            const noexcept {
        _status_t status = wait_until_unbusy_or_error();

        if (status == stdlib::Status::SUCCESS) [[likely]] { 
            // transmits LBA-address flags  
            stdlib::byte_output(identify_data.io_port_base + 6,
                                ((absolute_lba >> 24) & NIBBLE_MASK) | 
                                identify_data.lba_flags);
                            
            delay();

            // transmits the LBA-Address
            stdlib::byte_output(identify_data.io_port_base + 2, 
                                static_cast<uint8_t>(sector_count));

            stdlib::byte_output(identify_data.io_port_base + 3, 
                                (absolute_lba >> 0) & BYTE_MASK);

            stdlib::byte_output(identify_data.io_port_base + 4, 
                                (absolute_lba >> 8) & BYTE_MASK);

            stdlib::byte_output(identify_data.io_port_base + 5, 
                                (absolute_lba >> 16) & BYTE_MASK);

            // transmits the LBA-command (READ/WRITE)
            if (driver_action == Driver_Action::READ) {
                stdlib::byte_output(identify_data.io_port_base + 7, 
                                    static_cast<uint8_t>(Driver_Command::READ_SECTORS));
            }
            else {
                stdlib::byte_output(identify_data.io_port_base + 7, 
                                    static_cast<uint8_t>(Driver_Command::WRITE_SECTORS));
            }

            delay();

            status = run_pio_transfer(buffer, sector_count);
        }

        return status;
    }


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
    ATA_Programmable_IO::try_chunk_transfer(_INOUT_ uint16_t*& buffer,
                                            _IN_    const uint32_t absolute_lba,
                                            _IN_    const uint32_t sector_count) 
                                            const noexcept {
        _status_t status = stdlib::Status::TIMEOUT;

        for (diff_t retries = MAX_RETRIES; retries >= 0; --retries) 
             [[likely]] {
            status = start_pio_transfer(buffer, 
                                        absolute_lba, 
                                        sector_count);

            if (status == stdlib::Status::SUCCESS) [[likely]] {
                break;
            }

            if (status == stdlib::Status::IO_ERROR) [[unlikely]] {
                if (handle_retryable_ata_error(retries)) {
                    delay();
                    continue;
                }

                break;
            }

            if (status == stdlib::Status::TIMEOUT ||
                status == stdlib::Status::DEVICE_FAULT) [[unlikely]] {
                reset_driver();
                delay();
                continue;
            }

            break;
        }

        return status;
    }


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
    ATA_Programmable_IO::validate_transfer_request(_IN_ const uint32_t relative_lba,
                                                   _IN_ const uint32_t absolute_lba,
                                                   _IN_ const uint32_t sector_count) 
                                                   const noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        if (identify_data.lba_start_address > ATA_LBA28_MAX ||
            relative_lba > (ATA_LBA28_MAX - identify_data.lba_start_address)) 
            [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
            goto cleanup;
        }

        if (!identify_data.lba_supported) [[unlikely]] {
            status = stdlib::Status::UNSUPPORTED_OPERATION;
            goto cleanup;
        }

        if ((sector_count - 1) > (ATA_LBA28_MAX - absolute_lba)) [[unlikely]] {
            status = stdlib::Status::OUT_OF_BOUNDS;
            goto cleanup;
        }

    cleanup:
        return status;
    }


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
    ATA_Programmable_IO::execute_transfer_request(_INOUT_ uint16_t*& buffer,
                                                  _IN_    uint32_t relative_lba,
                                                  _IN_    uint32_t sector_count)
                                                  noexcept {
        _status_t status      = stdlib::Status::SUCCESS;
        uint32_t absolute_lba = identify_data.lba_start_address + relative_lba;
        uint32_t chunk        = 0;
        
        status = validate_transfer_request(relative_lba, 
                                           absolute_lba, 
                                           sector_count);

        if (status != stdlib::Status::SUCCESS) [[unlikely]] {
            goto cleanup;
        }

        status = wait_until_unbusy_or_error();

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            while (sector_count > 0) [[likely]] {
                if (sector_count > CHUNK_SECTORS) {
                    chunk = CHUNK_SECTORS;
                }
                else {
                    chunk = sector_count;
                }

                status = try_chunk_transfer(buffer, absolute_lba, chunk);

                if (status != stdlib::Status::SUCCESS) [[unlikely]] {
                    break;
                }

                absolute_lba += chunk;
                relative_lba += chunk;
                sector_count -= chunk;
            }
        }

    cleanup:
        reset_driver();
        delay();

        return status;
    }


    /**
     * @brief Nulls the ATA-PIO driver.
     */
    _API_
    ATA_Programmable_IO::ATA_Programmable_IO() noexcept :
        driver_action(Driver_Action::NONE),
        identify_data({}) {
    }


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
    ATA_Programmable_IO::init(_OUT_ Storage_Capabilities& capabilities) 
                              noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        const struct Channel final { 
            uint16_t io_port          = 0;
            uint16_t control_register = 0;
        }
        channels[] = {
            {
                static_cast<uint16_t>(Driver_Port::IDE_PRIMARY_IO_BASE),   
                static_cast<uint16_t>(Driver_Port::IDE_PRIMARY_DCR_BASE)
            },
            {
                static_cast<uint16_t>(Driver_Port::IDE_SECONDARY_IO_BASE), 
                static_cast<uint16_t>(Driver_Port::IDE_SECONDARY_DCR_BASE)
            }
        };

        for (const auto& channel : channels) [[likely]] {
            status = init_channel(channel.io_port, channel.control_register);

            if (status != stdlib::Status::SUCCESS) [[unlikely]] {
                continue;
            }

            break;
        }

        if (status == stdlib::Status::SUCCESS && 
            !identify_data.lba_supported) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
        } 

        if (status == stdlib::Status::INVALID_PARAMETER) [[unlikely]] {
            status = stdlib::Status::INTERNAL_ERROR;
        }

        capabilities.block_count             = identify_data.partition_length;
        capabilities.block_byte_size         = SECTOR_SIZE;
        capabilities.kind                    = Storage_Kind::ATA_PIO;
        capabilities.max_blocks_per_transfer = MAX_ALLOWED_SECTOR_COUNT;
        capabilities.start_block             = identify_data.lba_start_address;

        return status;
    }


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
    ATA_Programmable_IO::load(_INOUT_ Block_Device_Operation& operation) 
                              noexcept {
        driver_action = Driver_Action::READ;

        uint16_t* buffer_begin = operation.buffer;
        _status_t status       = execute_transfer_request(operation.buffer, 
                                                          operation.block_offset, 
                                                          operation.block_count);

        operation.resume_cursor = operation.buffer;
        operation.buffer        = buffer_begin;

        return status;
    }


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
    ATA_Programmable_IO::store(_INOUT_ Block_Device_Operation& operation) 
                               noexcept {
        driver_action = Driver_Action::WRITE;

        uint16_t* buffer_begin = operation.buffer;
        _status_t status       = execute_transfer_request(operation.buffer, 
                                                          operation.block_offset, 
                                                          operation.block_count);

        operation.resume_cursor = operation.buffer;
        operation.buffer        = buffer_begin;

        return status;
    }


    /**
     * @brief Gets the size of one sector.
     * 
     * @note Can be called without any driver initialisation.
     * 
     * @retval sector byte size
     */
    _API_
    [[nodiscard]]
    uint32_t
    ATA_Programmable_IO::block_size() noexcept {
        return SECTOR_SIZE;
    }
} // namespace drivers::storage
