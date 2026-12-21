#pragma once
#include "attribsys.h"

namespace Attrib {

// AddVault's allocation at 006640AE..006640CB retains the accounting call.
inline void* Vault::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}

// Original own inline source line105, FDR20/012E79C8..012E79D4.
// PC00664153..0066415D increments the receiving vault itself.
inline void Vault::AddRef() const
{
    ++mRefCount;
}

}
