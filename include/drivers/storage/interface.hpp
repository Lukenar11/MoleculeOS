/**
 * @brief Defines the interface for ATA driver properties and storage access.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#pragma once

#include <include/stdlib/types.hpp>
#include <include/stdlib/status.hpp>
#include <include/stdlib/sal.hpp>


namespace drivers::storage
{
    struct Storage_Capabilities;
} // namespace drivers::storage


namespace drivers::storage
{
    /**
     * @brief Links driver properties to operations for storage drivers.
     * 
     * @details It serves as a common foundation for 
     *          specific driver implementations.
     */
    template<typename Func, typename T>
    class Interface {
    public:
        /**
         * @brief Initializes the driver.
         * 
         * @note Is declared as `default`.
         */
        _API_
        Interface() noexcept = default;


        /**
         * @brief Uninitializes the driver.
         * 
         * @note Is declared as `default`.
         */
        _API_
        ~Interface() noexcept = default;


        /**
         * @brief Initializes the driver.
         * 
         * @param capabilities Properties about the storage access driver.
         * 
         * @brief Initializes the ATA-PIO driver.
         */
        _API_
        [[nodiscard]]
        virtual
        _status_t
        init(_OUT_ Storage_Capabilities& capabilities) noexcept = 0;


        /**
         * @brief Performs chunked read
         *        operations over a specific sector range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start LBA and sector count.
         * 
         * @note If `operation.sector_count` is `0`, 
         *       the `operation.sector_count` isset to `256`.
         */ 
        _API_
        [[nodiscard]]
        virtual 
        _status_t
        load_sectors(_INOUT_ T& operation) noexcept = 0;


        /**
         * @brief Performs chunked write
         *        operations over a specific sector range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start LBA and sector count.
         * 
         * @note If `operation.sector_count` is `0`, 
         *       the `operation.sector_count` isset to `256`.
         */ 
        _API_
        [[nodiscard]]
        virtual
        _status_t
        store_sectors(_INOUT_ T& operation) noexcept = 0;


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
        inline
        uint32_t
        sector_size() noexcept {
            return Func::sector_size();
        }
    };
} // namespace drivers::storage
