#include "FastMem.h"
#include "../../../bware/inc/bware.hpp"
#include <string.h>
#include <stddef.h>
#include <new>

struct FastMemBlockHeader
{
    void* previous;
    unsigned int bytes;
};

void FastMemEmergencyInitialization(unsigned int& bytes, const char*& name, unsigned int& expansionsize, unsigned int& trackingsize);

FastMem::FastMem() {}

FastMem::FastMem(EA::Allocator::IAllocator* allocator, unsigned int bytes, const char* name, unsigned int expansionsize, unsigned int trackingsize)
{
    mName = name;
    mExpansionSize = expansionsize;
    mInited = false;
    mBytes = bytes;
    mBlock = 0;
    mUsed = 0;
    mAllocOver = 0;
    mTrack = 0;
    mTrackMax = trackingsize;
    mTrackCount = 0;
}

void FastMem::Init()
{
    if (mInited) return;
    FastMemEmergencyInitialization(mBytes, mName, mExpansionSize, mTrackMax);
    for (unsigned int i = 0; i != 64; ++i)
    {
        mFreeLists[i] = 0;
        mAlloc[i] = 0;
        mAvail[i] = 0;
    }
    const unsigned int bytes = mBytes;
    mBlock = bMalloc(bytes, 0);
    if (mExpansionSize > 0)
    {
        ::new (mBlock) FastMemBlockHeader;
        static_cast<FastMemBlockHeader*>(mBlock)->previous = 0;
        static_cast<FastMemBlockHeader*>(mBlock)->bytes = mBytes;
        mUsed = 16;
    }
    mInited = true;
}

void FastMem::Deinit()
{
    if (!mInited) return;
    void* block = mBlock;
    while (block)
    {
        void* next = mExpansionSize > 0 ? static_cast<FastMemBlockHeader*>(block)->previous : 0;
        bFree(block);
        block = next;
    }
    mAllocOver = 0;
    mName = 0;
    mBlock = 0;
    mBytes = 0;
    mUsed = 0;
    mExpansionSize = 0;
    for (unsigned int i = 0; i != 64; ++i)
    {
        mFreeLists[i] = 0;
        mAlloc[i] = 0;
        mAvail[i] = 0;
    }
}

void* FastMem::CoreAlloc(unsigned int bytes, const char* kind)
{
    return bMalloc(bytes, 0);
}

void FastMem::CoreFree(void* ptr)
{
    bFree(ptr);
}

bool FastMem::CreateBlock(unsigned int listIndex)
{
    if (!mExpansionSize || mLocks > 0) return false;
    void* block = bMalloc(mExpansionSize, 0);
    if (!block) return false;
    FastMemBlockHeader* header = ::new (block) FastMemBlockHeader;
    header->previous = mBlock;
    header->bytes = mExpansionSize;
    mBlock = block;
    mBytes = mExpansionSize;
    mUsed = 16;
    return true;
}

bool FastMem::SplitOrExpand(unsigned int bytes)
{
    if (mBytes < mUsed + bytes)
    {
        if (mBytes - mUsed > 16 && (mUsed & 31)) SplitOrExpand(16);
        while (mBytes - mUsed > 32) SplitOrExpand(32);
        if (!CreateBlock(bytes)) return false;
    }
    void* memory = static_cast<unsigned char*>(mBlock) + mUsed;
    mUsed += bytes;
    if (bytes > 1024) bFree(memory);
    else
    {
        unsigned int index = (bytes - 1) >> 4;
        FreeBlock* block = ::new (memory) FreeBlock;
        block->mNext = mFreeLists[index];
        mFreeLists[index] = block;
    }
    return true;
}

bool FastMem::AssignToFree(unsigned int bytes)
{
    if (!mInited) Init();
    unsigned int size = (bytes + 1) << 4;
    unsigned int mask = size - 1;
    if ((size & mask) == 0)
    {
        if (bytes > 0 && (mUsed & 31) && !SplitOrExpand(16)) return false;
        if (bytes > 1)
        {
            unsigned int count = 3;
            while ((mUsed & 63) && count-- > 0)
                if (!SplitOrExpand(32)) return false;
        }
        if (bytes > 3)
        {
            mask &= 127;
            while (mUsed & mask)
                if (!SplitOrExpand(64)) return false;
        }
    }
    return SplitOrExpand(size);
}

void* FastMem::Alloc(unsigned int bytes, const char* kind)
{
    void* memory;
    if (bytes > 1024) memory = bMalloc(bytes, 0);
    else
    {
        unsigned int index = (bytes - 1) >> 4;
        if (!mFreeLists[index] && !AssignToFree(index))
        {
            bReleasePrintf("Out of Fastmem memory\n");
            bBreak();
            return 0;
        }
        memory = mFreeLists[index];
        mFreeLists[index] = static_cast<FreeBlock*>(memory)->mNext;
    }
    bMemZero(memory, bytes);
    return memory;
}

void FastMem::Free(void* memory, unsigned int bytes, const char* kind)
{
    if (bytes > 1024) bFree(memory);
    else
    {
        unsigned int index = (bytes - 1) >> 4;
        FreeBlock* block = ::new (memory) FreeBlock;
        block->mNext = mFreeLists[index];
        mFreeLists[index] = block;
    }
}

void* FastMem::Resize(void* ptr, unsigned int oldBytes, unsigned int newBytes, const char* kind)
{
    void* result = Alloc(newBytes, kind);
    memcpy(result, ptr, oldBytes);
    if (oldBytes > 1024) bFree(ptr);
    else
    {
        unsigned int index = (oldBytes - 1) >> 4;
        FreeBlock* block = ::new (ptr) FreeBlock;
        block->mNext = mFreeLists[index];
        mFreeLists[index] = block;
    }
    return result;
}

void FastMem::DumpRecord() {}

unsigned int FastMem::DumpRecord(DumpRecorder& recorder) { return 0; }

class ConsoleDumpRecorder : public FastMem::DumpRecorder
{
public:
    void ReportBlockKind(const char* name, unsigned int bytes,
                         unsigned int count, unsigned int highwater) ;
    void ReportBlockSize(unsigned int size, unsigned int freeblocks,
                         unsigned int usedblocks) ;
};

void ConsoleDumpRecorder::ReportBlockKind(const char* name, unsigned int bytes,
                                         unsigned int count, unsigned int highwater)
{
}

void ConsoleDumpRecorder::ReportBlockSize(unsigned int size, unsigned int freeblocks, unsigned int usedblocks)
{
}

FastMem::DumpRecorder& FastMem::GetConsoleRecorder()
{
    static ConsoleDumpRecorder recorder;
    return recorder;
}
