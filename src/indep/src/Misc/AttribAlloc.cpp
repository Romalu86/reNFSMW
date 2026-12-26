#include "AttribAlloc.h"
#include "attribsys.h"

IAttribAllocator *AttribAlloc::OverrideAllocator(IAttribAllocator *newAllocator) {
    Attrib::Database::sThis->CollectGarbage();
    IAttribAllocator *previous = mAllocator;
    mAllocator = newAllocator;
    return previous;
}

#include "../../libs/support/utility/FastMem.h"

class DefaultAttribAllocator : public IAttribAllocator
{
public:
    void* Allocate(unsigned int bytes,const char* name) ;
    void Free(void* ptr,unsigned int bytes,const char* name) ;
};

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
