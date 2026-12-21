#include "FastMem.h"
#include "../../../bware/inc/bware.hpp"
#include <string.h>
#include <stddef.h>
#include <new>

// Provisional name for the two fields used when expansion is enabled.
// The first available allocation starts at the next 16-byte boundary.
struct FastMemBlockHeader
{
    void* previous;
    unsigned int bytes;
};
static_assert(sizeof(FastMemBlockHeader) == 8, "PC expansion link and byte count");

// Original Main.cpp dependency, PC 0064A560; declaration only in this TU.
void FastMemEmergencyInitialization(unsigned int&, const char*&, unsigned int&, unsigned int&);
static_assert(sizeof(FastMem) == 0x32C, "PC FastMem allocation extent");
static_assert(offsetof(FastMem, mBlock) == 0x110, "PC FastMem block pointer");
static_assert(offsetof(FastMem, mAlloc) == 0x11C, "PC FastMem counters");
static_assert(offsetof(FastMem, mTrackMax) == 0x324, "PC FastMem track limit");

// PC 005CA450..005CA453. PS2 __7FastMem.
FastMem::FastMem() {}

// PC 005CA460..005CA4B3. PS2 __7FastMemPQ32EA9Allocator10IAllocatorUiPCcUiUi.
FastMem::FastMem(EA::Allocator::IAllocator*, unsigned int size, const char* name, unsigned int expansion, unsigned int trackMax)
{
    mName = name;
    mExpansionSize = expansion;
    mInited = false;
    mBytes = size;
    mBlock = 0;
    mUsed = 0;
    mAllocOver = 0;
    mTrack = 0;
    mTrackMax = trackMax;
    mTrackCount = 0;
}

// PC 005D0240..005D02D1. PS2 Init__7FastMem.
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

// PC 005D02E0..005D0367. PS2 Deinit__7FastMem.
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

// PC 005CA4C0..005CA4D2. PS2 CoreAlloc__7FastMemUiPCc.
void* FastMem::CoreAlloc(unsigned int size, const char*)
{
    return bMalloc(size, 0);
}

// PC 005CA4E0..005CA4EE. PS2 CoreFree__7FastMemPv.
void FastMem::CoreFree(void* ptr)
{
    bFree(ptr);
}

// PC 005CA4F0..005CA54F. PS2 CreateBlock__7FastMemUi.
bool FastMem::CreateBlock(unsigned int)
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

// PC 005D03A0..005D044F. PS2 SplitOrExpand__7FastMemUi.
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

// PC 005D0450..005D0521. PS2 AssignToFree__7FastMemUi.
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

// PC 005D29D0..005D2A46. PS2 Alloc__7FastMemUiPCc.
void* FastMem::Alloc(unsigned int size, const char*)
{
    void* memory;
    if (size > 1024) memory = bMalloc(size, 0);
    else
    {
        unsigned int index = (size - 1) >> 4;
        if (!mFreeLists[index] && !AssignToFree(index))
        {
            bReleasePrintf("Out of Fastmem memory\n");
            bBreak();
            return 0;
        }
        memory = mFreeLists[index];
        mFreeLists[index] = static_cast<FreeBlock*>(memory)->mNext;
    }
    bMemZero(memory, size);
    return memory;
}

// PC 005D0370..005D03A0. PS2 Free__7FastMemPvUiPCc.
void FastMem::Free(void* memory, unsigned int size, const char*)
{
    if (size > 1024) bFree(memory);
    else
    {
        unsigned int index = (size - 1) >> 4;
        FreeBlock* block = ::new (memory) FreeBlock;
        block->mNext = mFreeLists[index];
        mFreeLists[index] = block;
    }
}

// PC 005D2A50..005D2AB1. PS2 Resize__7FastMemPvUiUiPCc.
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

// PC 005CA550..005CA551. PS2 DumpRecord__7FastMem.
void FastMem::DumpRecord() {}

// PC 005CA560..005CA565. PS2 DumpRecord__7FastMemRQ27FastMem12DumpRecorder.
unsigned int FastMem::DumpRecord(DumpRecorder&) { return 0; }

// Original derived recorder type: PS2 ConsoleDumpRecorder type record.
// PC vtable 008A34DC contains the two methods below in this order.
class ConsoleDumpRecorder : public FastMem::DumpRecorder
{
public:
    void ReportBlockKind(const char* kind, unsigned int size,
                         unsigned int used, unsigned int available) ;
    void ReportBlockSize(unsigned int size, unsigned int used,
                         unsigned int available) ;
};

// PC 005D0220..005D0223. The retail virtual body does no reporting.
void ConsoleDumpRecorder::ReportBlockKind(const char*, unsigned int,
                                         unsigned int, unsigned int)
{
}

// PC 005D0230..005D0233. RET12 confirms the separate three-argument slot.
void ConsoleDumpRecorder::ReportBlockSize(unsigned int, unsigned int, unsigned int)
{
}

// PC 005D0530..005D0555. One local recorder, initialized on the first request.
// Original guard is not synchronized: use the target's /Zc:threadSafeInit- setting.
FastMem::DumpRecorder& FastMem::GetConsoleRecorder()
{
    static ConsoleDumpRecorder recorder;
    return recorder;
}
