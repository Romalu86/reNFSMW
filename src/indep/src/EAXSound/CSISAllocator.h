#pragma once
#include "../../bware/inc/bSlotPool.hpp"

// Original external interface declaration from the CSIS compilation unit.
// No external SDK implementation or additional source owner is asserted here.
// Raw source declaration order is three args, five args, Free. The original
// PC table is five args, three args, Free; modern MSVC slot order is unverified.
namespace EA { namespace Allocator {
class ICoreAllocator {
public:
    virtual void* Alloc(unsigned int, const char*, unsigned int) = 0;
    virtual void* Alloc(unsigned int, const char*, unsigned int, unsigned int, unsigned int) = 0;
    virtual void Free(void*, unsigned int) = 0;
    static ICoreAllocator* GetDefaultAllocator();
};
} }
extern SlotPool* pCsisSlotPools[1];
extern const char* g_pcsCSISAllocString;
class CSISCoreAllocator : public EA::Allocator::ICoreAllocator {
public:
    void* Alloc(unsigned int size, const char* name, unsigned int flags) ;
    void* Alloc(unsigned int size, const char* name, unsigned int flags, unsigned int alignment, unsigned int alignmentOffset) ;
    void Free(void* block, unsigned int size) ;
};
static_assert(sizeof(CSISCoreAllocator) == 4, "PC CSISCoreAllocator");
extern CSISCoreAllocator g_CSISCoreAllocator;


inline void* CSISCoreAllocator::Alloc(unsigned int size, const char* name , unsigned int flags , unsigned int alignment , unsigned int alignmentOffset )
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
