#pragma once
#include "../../../bware/inc/bware.hpp"
#include "../../allocator/1.5.0/include/allocator/iallocator.h"

class FastMem
{
public:
    struct FreeBlock { FreeBlock* mNext; };
    class DumpRecorder
    {
    public:
        virtual void ReportBlockKind(const char*, unsigned int, unsigned int, unsigned int) = 0;
        virtual void ReportBlockSize(unsigned int, unsigned int, unsigned int) = 0;
    };
    struct AllocDesc;
    FastMem();
    FastMem(EA::Allocator::IAllocator*, unsigned int, const char*, unsigned int, unsigned int);
    ~FastMem() { if (mBlock) Deinit(); }
    void Init();
    void Deinit();
    void* Alloc(unsigned int size, const char* name);
    void Free(void* memory, unsigned int size, const char* name);
    void* Resize(void* memory, unsigned int oldSize, unsigned int newSize, const char* name);
    void* CoreAlloc(unsigned int size, const char* name);
    void CoreFree(void* memory);
    bool SplitOrExpand(unsigned int size);
    bool AssignToFree(unsigned int index);
    bool CreateBlock(unsigned int size);
    static DumpRecorder& GetConsoleRecorder();
    void DumpRecord();
    unsigned int DumpRecord(DumpRecorder& recorder);

    // Field names: original PS2 type record 006F5810. Offsets below are PC-derived.
    FreeBlock* mFreeLists[64]; // PC +000, free bucket access in 005D0370/005D29D0
    const char* mName;         // +100
    unsigned int mExpansionSize; // +104
    unsigned int mLocks;      // +108
    bool mInited;             // +10C
    void* mBlock;             // +110
    unsigned int mBytes;      // +114
    unsigned int mUsed;       // +118
    unsigned int mAlloc[64];  // +11C
    unsigned int mAvail[64];  // +21C
    unsigned int mAllocOver;  // +31C
    AllocDesc* mTrack;        // +320
    unsigned int mTrackMax;   // +324
    unsigned int mTrackCount; // +328
};
extern FastMem gFastMem;

// Original qualification is UMemory::Free; namespace spelling is an explicit
// recovery choice because debug data does not establish a UMemory class type.
namespace UMemory {
inline void Free(void* ptr)
{
    bFree(ptr);
}
}
