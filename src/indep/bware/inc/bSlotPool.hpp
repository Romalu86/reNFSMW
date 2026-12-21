#pragma once
#include "bList.hpp"

enum SlotPoolFlags {
    SLOTPOOL_FLAG_OVERFLOW_IF_FULL=1,
    SLOTPOOL_FLAG_ZERO_ALLOCATED_MEMORY=2,
    SLOTPOOL_FLAG_WARN_IF_OVERFLOW=4,
    SLOTPOOL_FLAG_WARN_IF_NONEMPTY_DELETE=8
};

struct SlotPoolEntry
{
    SlotPoolEntry* Next;
};

// PC accesses prove a 0x30-byte header followed by slot data. No PS2 layout is used.
class SlotPool : public bTNode<SlotPool>
{
public:
    SlotPool* NextSlotPool;               // PC +08
    const char* DebugName;                 // PC +0C
    SlotPoolEntry* FreeSlots;              // PC +10
    unsigned int Flags;                   // PC +14
    int NumAllocatedSlots;                 // PC +18
    int MostNumAllocatedSlots;             // PC +1C
    int MemoryPool;                        // PC +20
    int NumSlots;                          // PC +24
    int SlotSize;                          // PC +28
    int TotalNumSlots;                     // PC +2C
    SlotPoolEntry Slots[1];                // PC +30, variable extent

    // Original bSlotPool.hpp:45/46; native slot-pool allocation policy stores.
    void SetFlag(SlotPoolFlags flag) { Flags |= static_cast<unsigned int>(flag); }
    void ClearFlag(SlotPoolFlags flag) { Flags &= ~static_cast<unsigned int>(flag); }
    static SlotPool* NewSlotPool(int slotSize, int numSlots, const char* name, int memoryPool);
    static void DeleteSlotPool(SlotPool* pool);
    void FlushSlotPool();
    void ExpandSlotPool(int numSlots);
    int GetSlotNumber(void* slot);
    bool IsInPool(void* p) { return GetSlotNumber(p) >= 0; }
    void* GetSlot(int number);
    void* GetAllocatedSlot(int number);
    const char* GetName();
    int IsFull();
    int IsEmpty();
    // Original bSlotPool.hpp line84; complete PC004FA660..004FA672.
    int HasOverflowed() { return TotalNumSlots != NumSlots; }
    int CountFreeSlots();
    int CountAllocatedSlots();
    int CountTotalSlots();
    int CountMostAllocatedSlots();
    void CleanupExpandedSlotPools();
    void VerifyPoolIntegrity();
    void* Malloc();
    void* FastMalloc();
    void Free(void* slot);
    void* Malloc(int count, void** lastSlot);
    void Free(void* firstSlot, void* lastSlot);
};

class SlotPoolManager
{
public:
    int Initialized;                      // PC +00
    bTList<SlotPool> SlotPoolList;          // PC +04

    SlotPoolManager();
    ~SlotPoolManager();
    SlotPool* NewSlotPool(int slotSize, int numSlots, const char* name, int memoryPool);
    void DeleteSlotPool(SlotPool* pool);
    void CleanupExpandedSlotPools();
    void TraverseSlotPoolsForDiagnostics();
};

extern SlotPoolManager TheSlotPoolManager;
extern SlotPool* bPNodeSlotPool;
extern int bPListWantToClose;

SlotPool* bNewSlotPool(int slotSize, int numSlots, const char* name, int memoryPool);
void bDeleteSlotPool(SlotPool* pool);
void* bMalloc(SlotPool* pool);
void* bOMalloc(SlotPool* pool);
void* bMalloc(SlotPool* pool, int count, void** lastSlot);
int bIsSlotPoolFull(SlotPool* pool);
int bCountFreeSlots(SlotPool* pool);
int bCountTotalSlots(SlotPool* pool);
void bFree(SlotPool* pool, void* memory);
void bFree(SlotPool* pool, void* firstSlot, void* lastSlot);

void bFlushSlotPool(SlotPool* pool);

int bGetSlotNumber(SlotPool* pool, void* slot);

void* bGetSlot(SlotPool* pool, int number);

inline int SlotPool::IsFull()
{
    return NumAllocatedSlots == TotalNumSlots;
}
