#pragma once
#include "../../libs/allocator/1.5.0/include/allocator/iallocator.h"

class bMemoryAllocator : public EA::Allocator::IAllocator
{
public:
    int mRefcount;
    int PoolNumber;

    bMemoryAllocator()
    {
        mRefcount = 1;
        PoolNumber = 0;
    }

    ~bMemoryAllocator()
    {
    }

    void SetMemoryPool(int pool_number)
    {
        PoolNumber = pool_number;
    }

    void* Alloc(unsigned int size, const EA::TagValuePair& tags) ;
    void* Alloc(unsigned int size);
    void Free(void* memory, unsigned int size) ;
    int AddRef() ;
    int Release() ;
};

extern bMemoryAllocator TheMemoryAllocator;
extern bMemoryAllocator TheMemoryPersistentAllocator;
extern EA::Allocator::IAllocator* gMemoryAllocator;
extern EA::Allocator::IAllocator* gMemoryPersistentAllocator;
