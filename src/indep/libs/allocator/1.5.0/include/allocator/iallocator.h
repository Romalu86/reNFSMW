#pragma once
// Original EA interface. The defaulted lifetime operations contain no payload
// work; native bMemoryAllocator construction/destruction only changes vtables.
// SDK lifetime completion has zero recovered engine-function credit.
// This case spelling occurs verbatim in PS2 N_SOL source records.
namespace EA
{
struct TagValuePair
{
    unsigned int mTag;
    union
    {
        int mInt;
        unsigned int mSize;
        float mFloat;
        const void* mPointer;
    } mValue;
    TagValuePair* mNext;
};

namespace Allocator
{
class IAllocator
{
public:
    virtual void* Alloc(unsigned int size, const TagValuePair& tags) = 0;
    virtual void Free(void* memory, unsigned int size) = 0;
    virtual int AddRef() = 0;
    virtual int Release() = 0;
protected:
    virtual ~IAllocator() {}
};
}
}
