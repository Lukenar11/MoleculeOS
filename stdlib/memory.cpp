/**
 * @brief Implements a library for basic memory manipulation.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#include "include/stdlib/memory.hpp"


namespace
{
    /**
     * @brief Validates the parameters for the most class methods.
     * 
     * @param destination pointer to the validate
     * @param source      pointer to the validate
     * 
     * @retval `NULL_POINTER`
     *          If the destination or the source is a `nullptr`.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    [[nodiscard]] 
    _status_t
    validate_destination_and_source(_IN_ const anyptr_t* const destination, 
                                    _IN_ const anyptr_t* const source) noexcept {
        _status_t status = stdlib::Status::SUCCESS;

        if (!destination) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

        if (!source) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
            goto cleanup;
        }

    cleanup:
        return status;
    }
} // namespace


namespace stdlib::memory
{
    /**
     * @brief Copys a memory block with a specific byte_size.
     *
     * @param destination pointer to the destination memory block
     * @param source      pointer to the source memory block
     * @param byte_size   memory block byte byte size
     *
     * @retval `NULL_POINTER`
     *          If the destination or the source is a `nullptr`.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    copy_block(_IN_ anyptr_t* const destination, 
               _IN_ const anyptr_t* const source, 
               _IN_ const uint32_t byte_size) noexcept {
        _status_t status = validate_destination_and_source(destination, 
                                                           source);

        if (status == stdlib::Status::SUCCESS && 
            byte_size != 0 && 
            destination != source) [[likely]] {
            uint8_t* 
            destination_byte = static_cast<uint8_t* const>(destination); 

            const 
            uint8_t* source_byte = static_cast<const uint8_t* const>(source);

            for (size_t byte = 0; byte < byte_size; byte++) [[likely]] {
                destination_byte[byte] = source_byte[byte];
            }
        }

        return status;
    }


    /**
     * @brief Copys a memory block with a specific byte_size and 
     *        alows backward copying.
     *
     * @param destination pointer to the destination memory block
     * @param source      pointer to the source memory block
     * @param byte_size   memory block byte byte size
     *
     * @retval `NULL_POINTER`
     *          If the destination or the source is a `nullptr`.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    move_block(_IN_ anyptr_t* const destination, 
               _IN_ const anyptr_t* const source, 
               _IN_ const uint32_t byte_size) noexcept {
        _status_t status = validate_destination_and_source(destination, 
                                                           source);

        if (status == stdlib::Status::SUCCESS) [[likely]] {
            uint8_t* 
            destination_byte = static_cast<uint8_t* const>(destination);

            const 
            uint8_t* source_byte = static_cast<const uint8_t* const>(source);
            
            if (byte_size == 0 ||
                destination == source) [[unlikely]] {
                status = stdlib::Status::SUCCESS;
                goto cleanup;
            }

            if (reinterpret_cast<address_t>(destination_byte) < 
                reinterpret_cast<address_t>(source_byte) ||
                reinterpret_cast<address_t>(destination_byte) >= 
                reinterpret_cast<address_t>(source_byte) + byte_size) 
                [[likely]] {
                for (size_t byte = 0; byte < byte_size; byte++) [[likely]] {
                    destination_byte[byte] = source_byte[byte];
                }
            } 
            else {
                destination_byte += byte_size;
                source_byte      += byte_size;
            
                for (diff_t byte = byte_size; byte > 0; --byte) [[likely]] {
                    destination_byte[byte - 1] = source_byte[byte - 1];
                } 
            }
        }

    cleanup:
        return status;
    }


    /**
     * @brief Fils a memory block with a specific byte size 
     *        with a specific value.
     *
     * @param destination pointer to the memory block
     * @param value       value with which the memory block has to be filed
     * @param byte_size   memory block byte byte size
     *
     * @retval `NULL_POINTER`
     *          If the destination or the source is a `nullptr`.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    set_block(_IN_ anyptr_t* const destination, 
              _IN_ const int32_t value, 
              _IN_ const uint32_t byte_size) noexcept {
        _status_t status          = stdlib::Status::SUCCESS;
        uint8_t* destination_byte = static_cast<uint8_t* const>(destination);
        uint8_t byte              = static_cast<uint8_t>(value);

        if (!destination) [[unlikely]] {
            status = stdlib::Status::NULL_POINTER;
        }
        else [[likely]] {
            if (byte_size == 0) [[unlikely]] {
                status = stdlib::Status::SUCCESS;
            }
            else [[likely]] {
                for (size_t memory = 0; memory < byte_size; memory++) 
                     [[likely]] {
                    destination_byte[memory] = byte;
                }
            }
        }

        return status;
    };


    /**
     * @brief Compares the values in two diffenent memory blocks 
     *        with a specific byte size.
     *
     * @param a           pointer to destination memory block-a
     * @param b           pointer to source memory block-b
     * @param byte_size   memory block byte byte size
     *
     * @retval `NULL_POINTER`
     *          If the destination or the source is a `nullptr`.
     * 
     * @retval `GREATER_THAN`
     *          If the content of memory block-a is greater then the 
     *          content of memory block-b.
     *  
     * @retval `LESS_THAN`
     *          If the content of memory block a is less then the 
     *          content of memory block-b.
     * 
     * @retval `EQUAL_TO`
     *          If the contents of both memory blocks are identical.
     */
    _API_ 
    [[nodiscard]]
    _status_t 
    compare_block(_IN_ const anyptr_t* const a, 
                  _IN_ const anyptr_t* const b,
                  _IN_ uint32_t byte_size) noexcept {
        _status_t status = validate_destination_and_source(a, b);

        if (status == stdlib::Status::SUCCESS) [[unlikely]] {
            const uint8_t* a_byte = static_cast<const uint8_t* const>(a);
            const uint8_t* b_byte = static_cast<const uint8_t* const>(b);
             
            if (byte_size == 0) [[unlikely]] {
                status = stdlib::Status::SUCCESS;
                goto cleanup;
            }

            if (a == b) [[unlikely]] {
                status = stdlib::Status::EQUAL_TO;
                goto cleanup;
            }

            while (byte_size--) [[likely]] {
                if (*a_byte < *b_byte) {
                    status = stdlib::Status::LESS_THAN;
                    break;
                }

                if (*a_byte > *b_byte) {
                    status = stdlib::Status::GREATER_THAN;
                    break;
                }

                a_byte += 1;
                b_byte += 1;
            }
        }

    cleanup:
        if (status == stdlib::Status::SUCCESS) {
            status = stdlib::Status::EQUAL_TO;
        }

        return status;
    }
} // namespace stdlib::memory
