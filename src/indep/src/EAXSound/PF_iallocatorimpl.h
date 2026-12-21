#pragma once
#include "../../libs/allocator/1.5.0/include/allocator/iallocator.h"
#include "../../bware/inc/bware.hpp"
#include "AudioMemoryManager.hpp"
// Original game allocator implementation; EA SDK interface remains external.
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
static_assert(sizeof(PF_Allocator)==8,"Original PC Pathfinder allocator");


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
    if (amount<=bLargestMalloc(AudioMemoryPool)) return bMalloc(amount,(AudioMemoryPool&15)+0x1040);
    bMemoryPrintAllocationsByAddress(AudioMemoryPool,0,0x7fffffff);
    return bMalloc(amount,0x1040);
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
