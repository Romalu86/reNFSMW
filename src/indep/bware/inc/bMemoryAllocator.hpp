#pragma once
#include "../../libs/allocator/1.5.0/include/allocator/iallocator.h"

class bMemoryAllocator : public EA::Allocator::IAllocator
{
public:
    int mRefcount; // PC +04
    int PoolNumber; // PC +08

    // PC 00463D40..00463D56. PS2 __16bMemoryAllocator.
    bMemoryAllocator()
    {
        mRefcount = 1;
        PoolNumber = 0;
    }

    // PC 00460750..00460756. PS2 _$_16bMemoryAllocator.
    ~bMemoryAllocator() 
    {
    }

    // PC 00460760..00460769. PS2 SetMemoryPool__16bMemoryAllocatori.
    void SetMemoryPool(int poolNumber)
    {
        PoolNumber = poolNumber;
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
