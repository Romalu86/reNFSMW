#include "../../bware/inc/bware.hpp"
#include <cstdlib>
#include <new>

// PC 00652AC0: ordinary scalar allocation. Original __builtin_new, FDR 20.
// The PC CRT is an external dependency, as in the original MemoryPool callers.
void* operator new(std::size_t size)
{
    return std::malloc(size);
}

// PC 00652AD0: ordinary array allocation. Original __builtin_vec_new.
void* operator new[](std::size_t size)
{
    return std::malloc(size);
}

// PC 00652B00: original __builtin_delete.
void operator delete(void* ptr) noexcept
{
    std::free(ptr);
}

// PC 00652B10: original __builtin_vec_delete.
void operator delete[](void* ptr) noexcept
{
    std::free(ptr);
}

// Native standalone652AF0, preserving the extra observed caller DWORD.
// Exact historical scalar/array/debug operator identity remains unconfirmed.
void* PcAllocateWithFlags(std::size_t size,unsigned int flags)
{
    (void)flags;
    return std::malloc(size);
}

// C++14 sized deallocation uses the same allocation family.
void operator delete(void* ptr, std::size_t) noexcept
{
    ::operator delete(ptr);
}

void operator delete[](void* ptr, std::size_t) noexcept
{
    ::operator delete[](ptr);
}
