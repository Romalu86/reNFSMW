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

class SlotPool : public bTNode<SlotPool>
{
public:
    SlotPool* NextSlotPool;
    const char* DebugName;
    SlotPoolEntry* FreeSlots;
    unsigned int Flags;
    int NumAllocatedSlots;
    int MostNumAllocatedSlots;
    int MemoryPool;
    int NumSlots;
    int SlotSize;
    int TotalNumSlots;
    SlotPoolEntry Slots[1];

    void SetFlag(SlotPoolFlags flag) { Flags |= static_cast<unsigned int>(flag); }
    void ClearFlag(SlotPoolFlags flag) { Flags &= ~static_cast<unsigned int>(flag); }
    static SlotPool* NewSlotPool(int slotSize, int numSlots, const char* name, int memoryPool);
    static void DeleteSlotPool(SlotPool* slot_pool);
    void FlushSlotPool();
    void ExpandSlotPool(int num_extra_slots);
    int GetSlotNumber(void* slot);
    bool IsInPool(void* p) { return GetSlotNumber(p) >= 0; }
    void* GetSlot(int slot_number);
    void* GetAllocatedSlot(int number);
    const char* GetName();
    int IsFull();
    int IsEmpty();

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
    int Initialized;
    bTList<SlotPool> SlotPoolList;

    SlotPoolManager();
    ~SlotPoolManager();
    SlotPool* NewSlotPool(int slotSize, int numSlots, const char* name, int memoryPool);
    void DeleteSlotPool(SlotPool* slot_pool);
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
