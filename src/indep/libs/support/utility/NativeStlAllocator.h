#pragma once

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
