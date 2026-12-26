#pragma once
#include "attribsys.h"

namespace Attrib {

inline void* Vault::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}

inline void Vault::AddRef() const
{
    ++mRefCount;
}

}
