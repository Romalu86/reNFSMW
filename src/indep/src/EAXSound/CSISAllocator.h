#pragma once
#include "../../bware/inc/bSlotPool.hpp"

namespace EA { namespace Allocator {
class ICoreAllocator {
public:
    virtual void* Alloc(unsigned int size, const char* allocationName, unsigned int flags) = 0;
    virtual void* Alloc(unsigned int size, const char* allocationName, unsigned int flags, unsigned int alignment, unsigned int alignmentOffset) = 0;
    virtual void Free(void* memory, unsigned int size) = 0;
    static ICoreAllocator* GetDefaultAllocator();
};
} }
extern SlotPool* pCsisSlotPools[1];
extern const char* g_pcsCSISAllocString;
class CSISCoreAllocator : public EA::Allocator::ICoreAllocator {
public:
    void* Alloc(unsigned int size, const char* name, unsigned int flags) ;
    void* Alloc(unsigned int size, const char* name, unsigned int flags, unsigned int alignment, unsigned int alignOffset) ;
    void Free(void* block, unsigned int size) ;
};

extern CSISCoreAllocator g_CSISCoreAllocator;

inline void* CSISCoreAllocator::Alloc(unsigned int size, const char* name , unsigned int flags , unsigned int alignment , unsigned int alignOffset )
{
    return Alloc(size, g_pcsCSISAllocString, 0);
}

inline void* CSISCoreAllocator::Alloc(unsigned int size , const char* name , unsigned int flags )
{
    return bOMalloc(pCsisSlotPools[0]);
}

inline void CSISCoreAllocator::Free(void* block, unsigned int size )
{
    bFree(pCsisSlotPools[0], block);
}

 static void* CSISAllocatorMemAlloc(unsigned int numBytes )
{
    return bOMalloc(pCsisSlotPools[0]);
}

 static void CSISAllocatorMemFree(void* memPtr)
{
    bFree(pCsisSlotPools[0], memPtr);
}
