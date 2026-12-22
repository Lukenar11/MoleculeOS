#pragma once

#include <include/stdlib/console.hpp>
#include <include/stdlib/status.hpp>
#include <include/stdlib/types.hpp>
#include <include/kernel/heap.hpp>

namespace tests
{
    void_t reallocate() noexcept {
        stdlib::console::reset();
        stdlib::console::put_string("=== reallocate basic test ===\n");

        status_t s;
        anyptr_t* p = nullptr;

        // 1) allocate 16 bytes
        s = kernel::heap::allocate(p, 16);
        stdlib::console::put_string("Allocated 16 bytes at: ");
        stdlib::console::put_ptr(reinterpret_cast<uint32_t>(p));
        stdlib::console::put_char('\n');
        
        stdlib::console::put_string((s == status::SUCCESS) 
                                        ? "Relloc OK\n" 
                                        : "Relloc FAILED\n");

        // 2) write test pattern
        uint8_t* b = reinterpret_cast<uint8_t*>(p);
        for (size_t i = 0; i < 16; ++i)
            b[i] = i;

        // 3) reallocate to 64 bytes
        s = kernel::heap::reallocate(p, 64);
        stdlib::console::put_string("Reallocated to 64 bytes at: ");
        stdlib::console::put_ptr(reinterpret_cast<uint32_t>(p));
        stdlib::console::put_char('\n');

        stdlib::console::put_string((s == status::SUCCESS) 
                                        ? "Relloc OK\n" 
                                        : "Relloc FAILED\n");

        // 4) verify copy
        uint8_t* b2 = reinterpret_cast<uint8_t*>(p);
        bool_t ok = true;
        for (size_t i = 0; i < 16; ++i)
            if (b2[i] != i)
                ok = false;

        stdlib::console::put_string(ok ? "Copy OK\n" : "Copy FAILED\n");

        // 5) shrink to 8 bytes
        s = kernel::heap::reallocate(p, 8);
        stdlib::console::put_string("Shrink to 8 bytes at: ");
        stdlib::console::put_ptr(reinterpret_cast<uint32_t>(p));
        stdlib::console::put_char('\n');

        stdlib::console::put_string((s == status::SUCCESS) 
                                        ? "Relloc OK\n" 
                                        : "Relloc FAILED\n");

        // 6) free
        s = kernel::heap::deallocate(p);
        stdlib::console::put_string("Freed final block\n");

        kernel::sys::hang();
    }

    void_t reallocate_special() noexcept {
        stdlib::console::reset();
        stdlib::console::put_string("=== reallocate special cases ===\n");

        // realloc(nullptr, size) → allocate(size)
        anyptr_t* p = nullptr;
        kernel::heap::reallocate(p, 32);
        stdlib::console::put_string("realloc(nullptr, 32) → ");
        stdlib::console::put_ptr(reinterpret_cast<uint32_t>(p));
        stdlib::console::put_char('\n');

        // realloc(ptr, 0) → free(ptr)
        kernel::heap::reallocate(p, 0);
        stdlib::console::put_string("realloc(ptr, 0) → ");
        stdlib::console::put_ptr(reinterpret_cast<uint32_t>(p));
        stdlib::console::put_char('\n');

        kernel::sys::hang();
    }

    // void_t deallocate() noexcept {
    //     stdlib::console::reset();
    //     stdlib::console::put_string("=== deallocate checks ===\n");
// 
    //     // 1) normal free
    //     anyptr_t* p = kernel::heap::allocate(32);
    //     kernel::heap::deallocate(p);
    //     stdlib::console::put_string("Normal free OK\n");
// 
    //     // 2) double free
    //     kernel::heap::deallocate(p);
// 
    //     // 3) misaligned pointer
    //     uint8_t* bad = reinterpret_cast<uint8_t*>(p) + 1;
    //     kernel::heap::deallocate(bad);
// 
    //     // 4) pointer outside the heap
    //     kernel::heap::deallocate(reinterpret_cast<anyptr_t*>(0x12345678));
// 
    //     kernel::sys::hang();
    // }

    // void_t get_allocation_info() noexcept {
    //     stdlib::console::reset();
    //     stdlib::console::put_string("=== get_allocation_info test ===\n");
// 
    //     uint32_t index = 0;
    //     uint32_t blocks = 0;
// 
    //     // 1) allocate 32 bytes → should be 3 blocks (with a block size of 16 bytes)
    //     anyptr_t* p = kernel::heap::allocate(40);
    //     stdlib::console::put_string("Allocated pointer: ");
    //     stdlib::console::put_ptr(reinterpret_cast<uint32_t>(p));
    //     stdlib::console::put_char('\n');
// 
    //     bool_t ok = kernel::heap::get_allocation_info(p, index, blocks);
// 
    //     stdlib::console::put_string("Valid pointer: ");
    //     stdlib::console::put_string(ok ? "yes\n" : "no\n");
// 
    //     stdlib::console::put_string("Block index: ");
    //     stdlib::console::put_uint(index);
    //     stdlib::console::put_char('\n');
// 
    //     stdlib::console::put_string("Block count: ");
    //     stdlib::console::put_uint(blocks);
    //     stdlib::console::put_char('\n');
// 
    //     // 2) misaligned pointer
    //     uint8_t* misaligned = reinterpret_cast<uint8_t*>(p) + 1;
    //     ok = kernel::heap::get_allocation_info(misaligned, index, blocks);
// 
    //     stdlib::console::put_string("Misaligned pointer valid: ");
    //     stdlib::console::put_string(ok ? "yes\n" : "no\n");
// 
    //     // 3) pointer outside the heap
    //     anyptr_t* outside = reinterpret_cast<anyptr_t*>(0x12345678);
    //     ok = kernel::heap::get_allocation_info(outside, index, blocks);
// 
    //     stdlib::console::put_string("Outside pointer valid: ");
    //     stdlib::console::put_string(ok ? "yes\n" : "no\n");
// 
    //     // 4) free block → should be invalid
    //     kernel::heap::deallocate(p);
    //     ok = kernel::heap::get_allocation_info(p, index, blocks);
// 
    //     stdlib::console::put_string("Freed pointer valid: ");
    //     stdlib::console::put_string(ok ? "yes\n" : "no\n");
// 
    //     kernel::sys::hang();
    // }
} // namespace tests
