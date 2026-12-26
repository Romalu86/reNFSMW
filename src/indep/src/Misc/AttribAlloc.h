#pragma once

class IAttribAllocator {
public:
    virtual void *Allocate(unsigned int size, const char *name) = 0;
    virtual void Free(void *memory, unsigned int size, const char *name) = 0;
};
class AttribAlloc {
    friend struct VehicleFamilyBindings;
public:

    static void *Allocate(unsigned int size, const char *name ) {
        return mAllocator->Allocate(size, 0);
    }

    static void Free(void *memory, unsigned int size, const char *name ) {
        mAllocator->Free(memory, size, 0);
    }
    static IAttribAllocator *OverrideAllocator(IAttribAllocator *newAllocator);
private:
    static IAttribAllocator *mAllocator;
};
