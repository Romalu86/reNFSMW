#pragma once

// VC7.1's default character allocator uses the game's STL memory category.
// This policy must precede every basic_string instantiation in the PC build.
#if defined(_MSC_VER) && _MSC_VER == 1310
#include "FastMem.h"
#include <xmemory>

namespace std {
template<> inline allocator<char>::pointer allocator<char>::allocate(size_type count)
{
    return static_cast<pointer>(gFastMem.Alloc(static_cast<unsigned int>(count), "STL"));
}

template<> inline void allocator<char>::deallocate(pointer memory, size_type count)
{
    if (memory)
        gFastMem.Free(memory, static_cast<unsigned int>(count), "STL");
}
}
#endif
