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
        virtual void ReportBlockKind(const char* name, unsigned int bytes, unsigned int count, unsigned int highwater) = 0;
        virtual void ReportBlockSize(unsigned int size, unsigned int freeblocks, unsigned int usedblocks) = 0;
    };
    struct AllocDesc;
    FastMem();
    FastMem(EA::Allocator::IAllocator* allocator, unsigned int bytes, const char* name, unsigned int expansionsize, unsigned int trackingsize);
    ~FastMem() { if (mBlock) Deinit(); }
    void Init();
    void Deinit();
    void* Alloc(unsigned int size, const char* name);
    void Free(void* memory, unsigned int size, const char* name);
    void* Resize(void* memory, unsigned int oldSize, unsigned int newSize, const char* name);
    void* CoreAlloc(unsigned int size, const char* name);
    void CoreFree(void* memory);
    bool SplitOrExpand(unsigned int bytes);
    bool AssignToFree(unsigned int bytes);
    bool CreateBlock(unsigned int listIndex);
    static DumpRecorder& GetConsoleRecorder();
    void DumpRecord();
    unsigned int DumpRecord(DumpRecorder& recorder);

    FreeBlock* mFreeLists[64];
    const char* mName;
    unsigned int mExpansionSize;
    unsigned int mLocks;
    bool mInited;
    void* mBlock;
    unsigned int mBytes;
    unsigned int mUsed;
    unsigned int mAlloc[64];
    unsigned int mAvail[64];
    unsigned int mAllocOver;
    AllocDesc* mTrack;
    unsigned int mTrackMax;
    unsigned int mTrackCount;
};
extern FastMem gFastMem;

namespace UMemory {
inline void Free(void* ptr)
{
    bFree(ptr);
}
}
