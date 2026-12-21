#include "../../../include/common/realmemcard/memcard_system.h"
#include "../../../../../allocator/1.5.0/include/allocator/iallocator.h"

namespace Realmc {
static EA::Allocator::IAllocator* gAllocator;
void SetMemAllocator(EA::Allocator::IAllocator* allocator) { gAllocator=allocator; }
void* DefaultSizeAlloc(const char* blockName,int size,int align,int,int)
{
    EA::TagValuePair name={1,{0},0};name.mValue.mPointer=blockName;
    EA::TagValuePair alignment={2,{align},&name};
    return gAllocator->Alloc(size,alignment);
}
void DefaultSizeFree(void* memory,int size) { gAllocator->Free(memory,size); }
void* AllocateMem(const char* blockName,int size,int align,int,int)
{
    EA::TagValuePair name={1,{0},0};name.mValue.mPointer=blockName;
    EA::TagValuePair alignment={2,{align},&name};
    return gAllocator->Alloc(size,alignment);
}
void* AllocateMemSize(const char* blockName,int size,int align,int,int)
{
    EA::TagValuePair name={1,{0},0};name.mValue.mPointer=blockName;
    EA::TagValuePair alignment={2,{align},&name};
    return gAllocator->Alloc(size,alignment);
}
void FreeMem(void* memory) { gAllocator->Free(memory,0); }
void FreeMemSize(void* memory,int size) { gAllocator->Free(memory,size); }
}
