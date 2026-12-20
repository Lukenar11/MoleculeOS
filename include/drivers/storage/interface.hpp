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
         * @brief Performs a read
         *        operations over a specific block range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start-block and block-count.
         */ 
        _API_
        [[nodiscard]]
        virtual 
        _status_t
        load(_INOUT_ T& operation) noexcept = 0;


        /**
         * @brief Performs a write
         *        operations over a specific block range.
         *
         * @param operation Operation struct with buffer pointer,
         *                  start-block and block-count.
         */ 
        _API_
        [[nodiscard]]
        virtual
        _status_t
        store(_INOUT_ T& operation) noexcept = 0;


        /**
         * @brief Gets the size of one block.
         * 
         * @note Can be called without any driver initialisation.
         * 
         * @retval block byte size
         */
        _API_
        [[nodiscard]]
        static 
        uint32_t
        block_size() noexcept {
            return Func::block_size();
        }
    };
} // namespace drivers::storage
