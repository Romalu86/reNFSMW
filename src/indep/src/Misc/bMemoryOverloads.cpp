#include "../../bware/inc/bware.hpp"
#include <cstdlib>
#include <new>

void* operator new(std::size_t size)
{
    return std::malloc(size);
}

void* operator new[](std::size_t size)
{
    return std::malloc(size);
}

void operator delete(void* ptr) noexcept
{
    std::free(ptr);
}

void operator delete[](void* ptr) noexcept
{
    std::free(ptr);
}

void* PcAllocateWithFlags(std::size_t size,unsigned int flags)
{
    (void)flags;
    return std::malloc(size);
}

void operator delete(void* ptr, std::size_t size) noexcept
{
    ::operator delete(ptr);
}

void operator delete[](void* ptr, std::size_t size) noexcept
{
    ::operator delete[](ptr);
}
