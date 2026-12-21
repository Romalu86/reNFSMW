#include "AttribAlloc.h"
#include "attribsys.h"

// PC 0064AE60. Garbage collection precedes changing the allocator.
IAttribAllocator *AttribAlloc::OverrideAllocator(IAttribAllocator *newAllocator) {
    Attrib::Database::sThis->CollectGarbage();
    IAttribAllocator *previous = mAllocator;
    mAllocator = newAllocator;
    return previous;
}

#include "../../libs/support/utility/FastMem.h"

// Original CPP-local type FDR20 raw012E96D8; no implicit lifecycle credit.
class DefaultAttribAllocator : public IAttribAllocator
{
public:
    void* Allocate(unsigned int bytes,const char* name) ;
    void Free(void* ptr,unsigned int bytes,const char* name) ;
};

// PC 008F7EA8 points to the four-byte DefaultAttribAllocator at 008F8330.
// The instance name is descriptive; the class and mAllocator names are original.
static DefaultAttribAllocator DefaultAttributeAllocatorInstance;
#pragma data_seg(".data$048")
IAttribAllocator* AttribAlloc::mAllocator = &DefaultAttributeAllocatorInstance;
#pragma data_seg()


void* DefaultAttribAllocator::Allocate(unsigned int bytes,const char* name)
{
    return gFastMem.Alloc(bytes,name);
}


void DefaultAttribAllocator::Free(void* ptr,unsigned int bytes,const char* name)
{
    gFastMem.Free(ptr,bytes,name);
}
