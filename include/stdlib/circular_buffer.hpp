/**
 * @brief Defines a minimal, fixed size circular buffer template.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#pragma once

#include <include/stdlib/types.hpp>
#include <include/stdlib/array.hpp>
#include <include/stdlib/sal.hpp>
#include <include/stdlib/status.hpp>


namespace stdlib
{
    template<typename T, uint32_t S>
    class Circular_Buffer final {
    private:
        static_assert(S > 0, "'Circular_Buffer' size greater than zero");

        stdlib::Array<T, S> buffer;
        uint32_t buffer_head;
        uint32_t buffer_tail;
        bool_t buffer_is_full;


        /**
         * @brief Increments an index inside the circular buffer.
         * 
         * @warning No bounds checking is performed. 
         *          The caller must ensure that `i` is a valid buffer index.
         * 
         * @note This function performs modulo arithmetic to ensure that the
         *       index always stays within the valid range `[0...S-1]`.
         *
         * @param index The current index value.
         *
         * @return The incremented index, wrapped around the buffer size.
         */
        [[nodiscard]]
        inline 
        constexpr 
        uint32_t 
        increment_index(_IN_ const uint32_t index) const noexcept {
            return (index + 1) % S;
        }


    public:
        /**
         * @brief Initializes the circular buffer.
         *
         * @note `buffer_head` & `buffer_tail` starts at `0` and
         *        buffer_is_full is `false`.
         */
        _API_ 
        inline 
        constexpr 
        Circular_Buffer() noexcept : 
            buffer_head(0), 
            buffer_tail(0), 
            buffer_is_full(false) {
        }


        /**
         * @brief Uninitializes the circular buffer.
         *
         * @note `buffer_head` & `buffer_tail` starts at `0` and
         *        buffer_is_full is `false`.
         */
        ~Circular_Buffer() noexcept = default;

        
        /**
         * @brief Inserts an item into the circular buffer.
         *
         * @param item                The element to insert.
         * @param overwrite_last_item If `true`, the 
         *                            oldest element will be overwritten when 
         *                            the buffer is full.
         *
         * @retval `status::FULL`
         *          The buffer is full and `overwrite_last_item` is `false`.
         * 
         * @retval `status::SUCCESS`
         *          Default Case.
         */
        _API_ 
        _status_t 
        push(_IN_ const T& item, 
             _IN_ const bool_t overwrite_last_item=false) noexcept {
            _status_t status = stdlib::Status::SUCCESS;

            if (buffer_is_full) [[unlikely]] {
                if (!overwrite_last_item) [[unlikely]] {
                    status = stdlib::Status::FULL;
                    goto cleanup;
                }

                buffer_tail = increment_index(buffer_tail);
            }

            buffer[buffer_head] = item;
            buffer_head         = increment_index(buffer_head);
            buffer_is_full      = (buffer_head == buffer_tail);
        
        cleanup:
            return status;
        }


        /**
         * @brief Removes the oldest element from the buffer.
         *
         * @param item The removed element.
         * 
         * @retval `status::BUFFER_UNDERFLOW`
         *          If the buffer is empty.
         *
         * @retval `status::SUCCESS`
         *          Default case.
         */
        _API_ 
        _status_t 
        pop(_OUT_ T& item) noexcept {
            _status_t status = stdlib::Status::SUCCESS;

            if (empty()) [[unlikely]] {
                status = stdlib::Status::UNDERFLOW;
            }
            else [[likely]] {
                item           = buffer[buffer_tail];
                buffer_is_full = false;
                buffer_tail    = increment_index(buffer_tail);
            }

            return status;
        }


        /**
         * @brief Reads the oldest element without removing it.
         *
         * @param item The element at the buffer tail.
         *
         * @retval `status::BUFFER_UNDERFLOW`
         *          If the buffer is empty.
         *
         * @retval `status::SUCCESS`
         *          Default case.
         */
        _API_ 
        _status_t 
        peek(_OUT_ const T& item) const noexcept {
            _status_t status = stdlib::Status::SUCCESS;

            if (empty()) [[unlikely]] {
                status = stdlib::Status::UNDERFLOW;
            }
            else [[likely]] {
                item = buffer[buffer_tail];
            }
        
            return status;
        }

        
        /**
         * @brief Resets the buffer.
         */
        _API_ 
        inline 
        void_t 
        reset() noexcept {
            buffer_head    = 0;
            buffer_tail    = 0;
            buffer_is_full = false;
        }


        /**
         * @brief Returns the buffer size.
         *
         * @return The buffer capacity.
         */
        _API_ 
        [[nodiscard]] 
        inline 
        constexpr 
        uint32_t 
        capacity() const noexcept { 
            return S; 
        }


        /**
         * @brief Returns the number of elements in the buffer.
         * 
         * @note If the buffer is full, this function returns the buffer size.
         *
         * @return The number of stored elements.
         */
        _API_ 
        [[nodiscard]] 
        inline 
        uint32_t 
        count() const noexcept {
            uint32_t count;

            if (buffer_is_full) [[unlikely]] {
                count = S;
                goto cleanup;
            }

            if (buffer_head >= buffer_tail) [[unlikely]] {
                count = buffer_head - buffer_tail;
                goto cleanup;
            }

            count = S + buffer_head - buffer_tail;

        cleanup:
            return count;
        }


        /**
         * @brief Checks whether the buffer is empty.
         *
         * @retval `true` If the buffer is empty.
         * @retval `false` Default case.
         */
        _API_ 
        [[nodiscard]] 
        inline 
        constexpr 
        bool_t 
        empty() const noexcept {
            return !buffer_is_full && (buffer_head == buffer_tail);
        }


        /**
         * @brief Checks whether the buffer is full.
         *
         * @retval `true` If the buffer is full.
         * @retval `false` Default case.
         */
        _API_ 
        [[nodiscard]] 
        inline 
        constexpr 
        bool_t 
        is_full() const noexcept {
            return buffer_is_full;
        }
    };
} // namespace stdlib
