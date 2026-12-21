#pragma once

class IAttribAllocator {
public:
    virtual void *Allocate(unsigned int size, const char *name) = 0;
    virtual void Free(void *memory, unsigned int size, const char *name) = 0;
};
class AttribAlloc {
    friend struct VehicleFamilyBindings;
public:
    // PC 00655750; the Release implementation discards the diagnostic name.
    static void *Allocate(unsigned int size, const char *name ) {
        return mAllocator->Allocate(size, 0);
    }
    // PC 00655770; argument guards belong to the original callers.
    static void Free(void *memory, unsigned int size, const char *name ) {
        mAllocator->Free(memory, size, 0);
    }
    static IAttribAllocator *OverrideAllocator(IAttribAllocator *allocator);
private:
    static IAttribAllocator *mAllocator;
};
