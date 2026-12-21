#include "../inc/bware.hpp"
#include <stdint.h>
#include <cstring>

// PC 0045ED50..0045EDCC. PS2 bMemCpy.
#pragma intrinsic(memcpy)
#pragma optimize("s", on)
#pragma optimize("t", on)
extern "C" void bMemCpy(void* destination, const void* source, unsigned int size)
{
    unsigned char* dest = static_cast<unsigned char*>(destination);
    const unsigned char* src = static_cast<const unsigned char*>(source);
    int distance = static_cast<int>(reinterpret_cast<uintptr_t>(dest) - reinterpret_cast<uintptr_t>(src));
    if (distance > 0 && static_cast<int>(size) > distance)
    {
        int remaining = static_cast<int>(size);
        unsigned char* end = dest + size;
        do
        {
            end -= distance;
            remaining -= distance;
            std::memcpy(end, src + remaining, distance);
        } while (remaining >= distance);
        std::memcpy(dest, src, remaining);
        return;
    }
    std::memcpy(dest, src, size);
}
#pragma optimize("", on)
#pragma optimize("", on)

// PC inline in MemoryPool::AddFreeMemory, 004645E4..004645F2 and
// 00464601..0046460F: an arbitrary byte pattern and a dynamic byte count.
// Original bMemCpy.cpp owner, name and parameter/local spellings: PS2 FDR3.
extern "C" void bMemSet(void* dest, unsigned char pattern, unsigned int size)
{
    unsigned char* pdest = static_cast<unsigned char*>(dest);
    unsigned int pattern32 = pattern;
    pattern32 |= pattern32 << 8;
    pattern32 |= pattern32 << 16;
    for (unsigned int words = size >> 2; words; --words)
    {
        *reinterpret_cast<unsigned int*>(pdest) = pattern32;
        pdest += 4;
    }
    for (unsigned int bytes = size & 3u; bytes; --bytes)
        *pdest++ = pattern;
}
