#pragma once
#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../../libs/allocator/1.5.0/include/allocator/iallocator.h"
#include "../../bware/inc/bware.hpp"
#include "AudioMemoryManager.hpp"

class PF_Allocator : public EA::Allocator::IAllocator {
public:
    PF_Allocator();
    ~PF_Allocator() ;
    void* Alloc(unsigned int size, const EA::TagValuePair& flags) ;
    void* Alloc(unsigned int size);
    void Free(void* pBlock, unsigned int size) ;
    int AddRef() ;
    int Release() ;
private:
    int mRefcount;
};

inline PF_Allocator::PF_Allocator()
    : mRefcount(1)
{

}

inline PF_Allocator::~PF_Allocator()
{

}

inline void* PF_Allocator::Alloc(unsigned int size, const EA::TagValuePair& flags )
{
    int amount=static_cast<int>(size);
    if (amount<=bLargestMalloc(AudioMemoryPool)) return bMalloc(amount,(AudioMemoryPool&15)+B_MEMORY_ALIGN_64_FROM_TOP);
    bMemoryPrintAllocationsByAddress(AudioMemoryPool,0,B_MEMORY_PRINT_LAST_ALLOCATION);
    return bMalloc(amount,B_MEMORY_ALIGN_64_FROM_TOP);
}

inline void PF_Allocator::Free(void* pBlock, unsigned int size )
{
    if (pBlock) bFree(pBlock);
}

inline int PF_Allocator::AddRef()
{
    return ++mRefcount;
}

inline int PF_Allocator::Release()
{
    if (--mRefcount>0) return mRefcount;
    delete this;
    return 0;
}
