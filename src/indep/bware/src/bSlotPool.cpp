#include "../inc/bSlotPool.hpp"
#include "../inc/bware.hpp"
#include <cstring>

static_assert(sizeof(SlotPoolEntry) == sizeof(unsigned int), "PC slot link width");
static_assert(sizeof(SlotPool) - sizeof(SlotPoolEntry) == 48, "PC fixed slot pool header");

// Original Windows import used directly by the PC integrity procedure.
extern "C" __declspec(dllimport) int __stdcall IsBadReadPtr(const void*, unsigned int);

// PC 0045F140..0045F14F. PS2 bIsSlotPoolFull__FP8SlotPool.
int bIsSlotPoolFull(SlotPool* pool)
{
    return pool->NumAllocatedSlots == pool->TotalNumSlots;
}

// PC 0045F150..0045F15A. PS2 bCountFreeSlots__FP8SlotPool.
int bCountFreeSlots(SlotPool* pool)
{
    return pool->TotalNumSlots - pool->NumAllocatedSlots;
}

// PC 0045F160..0045F167. PS2 bCountTotalSlots__FP8SlotPool.
int bCountTotalSlots(SlotPool* pool)
{
    return pool->TotalNumSlots;
}

// PC 0045F170..0045F1BA. PS2 FlushSlotPool__8SlotPool.
void SlotPool::FlushSlotPool()
{
    for (SlotPool* pool = this; pool != 0; pool = pool->NextSlotPool) {
        pool->FreeSlots = 0;
        int count = pool->NumSlots;
        int stride = pool->SlotSize;
        if (count != 0) {
            SlotPoolEntry* slot = pool->Slots;
            pool->FreeSlots = slot;
            for (int i = count - 1; i > 0; --i) {
                SlotPoolEntry* next = reinterpret_cast<SlotPoolEntry*>(reinterpret_cast<char*>(slot) + stride);
                slot->Next = next;
                slot = next;
            }
            slot->Next = 0;
        }
    }
    NumAllocatedSlots = 0;
}

// PC 0045F1C0..0045F200. PS2 GetSlotNumber__8SlotPoolPv.
int SlotPool::GetSlotNumber(void* p)
{
    int offset = 0;
    SlotPool* pool = this;
    if (pool) {
        int stride = pool->SlotSize;
        do {
            unsigned int distance = reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(pool->Slots);
            int index = static_cast<int>(distance / static_cast<unsigned int>(stride));
            if (index >= 0 && index < pool->NumSlots) return offset + index;
            offset += pool->NumSlots;
            pool = pool->NextSlotPool;
        } while (pool);
    }
    return -1;
}

// PC 0045F210..0045F248. PS2 GetSlot__8SlotPooli.
void* SlotPool::GetSlot(int number)
{
    for (SlotPool* pool = this; pool != 0; pool = pool->NextSlotPool) {
        if (number >= 0 && number < pool->NumSlots)
            return reinterpret_cast<unsigned char*>(pool->Slots) + static_cast<unsigned int>(SlotSize) * static_cast<unsigned int>(number);
        number -= pool->NumSlots;
    }
    return 0;
}

// PC 0045F250..0045F2B5. PS2 VerifyPoolIntegrity__8SlotPool (debug sentinel name).
void SlotPool::VerifyPoolIntegrity()
{
    for (SlotPoolEntry* slot = FreeSlots; slot; slot = slot->Next)
    {
        if ((reinterpret_cast<unsigned int>(slot) & 3u) == 0)
        {
            volatile int readable;
            if ((readable = IsBadReadPtr(slot, 1) == 0) != 0)
            {
                int number = -1;
                int offset = 0;
                SlotPool* scan = this;
                const unsigned int stride = static_cast<unsigned int>(scan->SlotSize);
                do
                {
                    const unsigned int distance = reinterpret_cast<unsigned int>(slot) - reinterpret_cast<unsigned int>(scan->Slots);
                    const int position = static_cast<int>(distance / stride);
                    if (position >= 0 && position < scan->NumSlots)
                    {
                        number = offset + position;
                        break;
                    }
                    offset += scan->NumSlots;
                    scan = scan->NextSlotPool;
                } while (scan);
                if (number != -1)
                    continue;
            }
        }
        __debugbreak();
    }
}

// PC 0045F2C0..0045F2DD. PS2 FastMalloc__8SlotPool.
void* SlotPool::FastMalloc()
{
    int count = NumAllocatedSlots + 1;
    SlotPoolEntry* slot = FreeSlots;
    if (slot != 0) {
        SlotPoolEntry* next = slot->Next;
        if (count > MostNumAllocatedSlots) MostNumAllocatedSlots = count;
        FreeSlots = next;
        NumAllocatedSlots = count;
    }
    return slot;
}

// PC 0045F2E0..0045F2F7. PS2 Free__8SlotPoolPv.
void SlotPool::Free(void* memory)
{
    int count = NumAllocatedSlots;
    SlotPoolEntry* slot = static_cast<SlotPoolEntry*>(memory);
    slot->Next = FreeSlots;
    NumAllocatedSlots = count - 1;
    FreeSlots = slot;
}

// PC 0045F300..0045F32E. PS2 Free__8SlotPoolPvT1.
void SlotPool::Free(void* first_slot, void* last_slot)
{
    SlotPoolEntry* first = static_cast<SlotPoolEntry*>(first_slot);
    SlotPoolEntry* last = static_cast<SlotPoolEntry*>(last_slot);
    last->Next = 0;
    int count = 0;
    for (SlotPoolEntry* slot = first; slot != 0; slot = slot->Next) ++count;
    NumAllocatedSlots -= count;
    last->Next = FreeSlots;
    FreeSlots = first;
}

// PC 00464D30..00464D40. PS2 __15SlotPoolManager.
SlotPoolManager::SlotPoolManager()
{
    Initialized = 1;
}

// PC 00464D50..00464D7F. PS2 _$_15SlotPoolManager.
SlotPoolManager::~SlotPoolManager()
{
    Initialized = 0;
    bNode* head = &SlotPoolList.HeadNode;
    head->Next = head;
    head->Prev = head;
    // The following emitted PC list-destructor loop is unreachable after reset.
}

// PC 004658E0..004658F1. PS2 DeleteSlotPool__8SlotPoolP8SlotPool.
void SlotPool::DeleteSlotPool(SlotPool* slot_pool)
{
    if (slot_pool != 0) bFree(slot_pool);
}

// PC 00465900..00465A4E. PS2 CleanupExpandedSlotPools__8SlotPool.
void SlotPool::CleanupExpandedSlotPools()
{
    if (NextSlotPool == 0) return;
    for (SlotPool* slot_pool = NextSlotPool; slot_pool != 0; slot_pool = slot_pool->NextSlotPool)
        slot_pool->NumAllocatedSlots = slot_pool->NumSlots;

    for (SlotPoolEntry* slot = FreeSlots; slot != 0; slot = slot->Next) {
        for (SlotPool* slot_pool = NextSlotPool; slot_pool != 0; slot_pool = slot_pool->NextSlotPool) {
            int slot_number = slot_pool->GetSlotNumber(slot);
            if (slot_number >= 0 && slot_number < slot_pool->NumSlots) {
                --slot_pool->NumAllocatedSlots;
                break;
            }
        }
    }

    SlotPool* previous_slot_pool = this;
    SlotPool* slot_pool = NextSlotPool;
    while (slot_pool != 0) {
        SlotPool* next_slot_pool = slot_pool->NextSlotPool;
        if (slot_pool->NumAllocatedSlots == 0) {
            SlotPoolEntry** previousLink = &FreeSlots;
            SlotPoolEntry* slot = FreeSlots;
            while (slot != 0) {
                SlotPoolEntry* next = slot->Next;
                int slot_number = slot_pool->GetSlotNumber(slot);
                if (slot_number >= 0 && slot_number < slot_pool->NumSlots) *previousLink = next;
                else previousLink = &slot->Next;
                slot = next;
            }
            TotalNumSlots -= slot_pool->NumSlots;
            previous_slot_pool->NextSlotPool = next_slot_pool;
            bFree(slot_pool);
            slot_pool = previous_slot_pool;
        }
        previous_slot_pool = slot_pool;
        slot_pool = next_slot_pool;
    }
}

// PC 00465A50..00465A6F. PS2 CleanupExpandedSlotPools__15SlotPoolManager.
void SlotPoolManager::CleanupExpandedSlotPools()
{
    bNode* node = SlotPoolList.HeadNode.Next;
    while (node != &SlotPoolList.HeadNode) {
        static_cast<SlotPool*>(node)->CleanupExpandedSlotPools();
        node = node->Next;
    }
}

// PC 00465D80..00465DDD. PS2 NewSlotPool__8SlotPooliiPCci.
SlotPool* SlotPool::NewSlotPool(int slot_size, int num_slots, const char* debug_name, int memory_pool)
{
    int bytes = static_cast<int>(static_cast<unsigned int>(slot_size) * static_cast<unsigned int>(num_slots) +
                                 sizeof(SlotPool) - sizeof(SlotPoolEntry));
    SlotPool* pool = static_cast<SlotPool*>(bWareMalloc(bytes, 0, 0, memory_pool));
    if (pool != 0) {
        pool->NumSlots = num_slots;
        pool->SlotSize = slot_size;
        pool->Flags = SLOTPOOL_FLAG_OVERFLOW_IF_FULL | SLOTPOOL_FLAG_ZERO_ALLOCATED_MEMORY |
                      SLOTPOOL_FLAG_WARN_IF_NONEMPTY_DELETE;
        pool->FreeSlots = 0;
        pool->NextSlotPool = 0;
        pool->MemoryPool = memory_pool;
        pool->DebugName = debug_name;
        pool->TotalNumSlots = num_slots;
        pool->NumAllocatedSlots = 0;
        pool->MostNumAllocatedSlots = 0;
        pool->FlushSlotPool();
    }
    return pool;
}

// PC 00465DE0..00465E52. PS2 ExpandSlotPool__8SlotPooli.
void SlotPool::ExpandSlotPool(int numSlots)
{
    SlotPool* pool = NewSlotPool(SlotSize, numSlots, DebugName, MemoryPool);
    pool->Flags = Flags;
    SlotPool* last = this;
    while (last->NextSlotPool != 0) last = last->NextSlotPool;
    last->NextSlotPool = pool;
    int offset = static_cast<int>((static_cast<unsigned int>(numSlots) - 1u) * static_cast<unsigned int>(SlotSize));
    const int words = offset / static_cast<int>(sizeof(SlotPoolEntry));
    SlotPoolEntry* tail = reinterpret_cast<SlotPoolEntry*>(reinterpret_cast<unsigned char*>(pool->Slots) +
                                                         words * static_cast<int>(sizeof(SlotPoolEntry)));
    tail->Next = FreeSlots;
    FreeSlots = pool->FreeSlots;
    pool->FreeSlots = 0;
    TotalNumSlots += numSlots;
}

// PC 00465E60..00465F66. PS2 GetAllocatedSlot__8SlotPooli.
void* SlotPool::GetAllocatedSlot(int n)
{
    unsigned char* allocated = static_cast<unsigned char*>(bWareMalloc(TotalNumSlots, 0, 0, 0));
    std::memset(allocated, 1, static_cast<unsigned int>(TotalNumSlots));
    for (SlotPoolEntry* slot = FreeSlots; slot != 0; slot = slot->Next)
        allocated[GetSlotNumber(slot)] = 0;
    void* result = 0;
    for (int i = 0; i < TotalNumSlots; ++i) {
        if (allocated[i] != 0) {
            if (n == 0) { result = GetSlot(i); break; }
            --n;
        }
    }
    bFree(allocated);
    return result;
}

// PC 00465F70..00465FC9. PS2 Malloc__8SlotPool.
void* SlotPool::Malloc()
{
    if (FreeSlots == 0 && (Flags & SLOTPOOL_FLAG_OVERFLOW_IF_FULL) != 0) ExpandSlotPool(NumSlots / 4 + 1);
    int count = NumAllocatedSlots + 1;
    SlotPoolEntry* slot = FreeSlots;
    if (!slot) return FreeSlots;
    SlotPoolEntry* next = slot->Next;
    if (count > MostNumAllocatedSlots) MostNumAllocatedSlots = count;
    NumAllocatedSlots = count;
    FreeSlots = next;
    if ((Flags & SLOTPOOL_FLAG_ZERO_ALLOCATED_MEMORY) != 0) {
        int words = SlotSize >> 2;
        if (words > 0)
            std::memset(slot, 0, static_cast<unsigned int>(words) * sizeof(unsigned int));
    }
    return slot;
}

// PC 00465FD0..00466092. PS2 Malloc__8SlotPooliPPv.
void* SlotPool::Malloc(int count, void** lastSlot)
{
    if (count == 0) return 0;
    if (TotalNumSlots - NumAllocatedSlots < count) {
        if (Flags & SLOTPOOL_FLAG_OVERFLOW_IF_FULL) {
            int expand = NumSlots / 4 + 1;
            if (expand < count) expand = count;
            ExpandSlotPool(expand);
        } else return 0;
    }
    SlotPoolEntry* last = FreeSlots;
    SlotPoolEntry* first = last;
    int index = 0;
    while (last != 0 && index < count - 1) { last = last->Next; ++index; }
    if (last == 0) return 0;
    FreeSlots = last->Next;
    last->Next = 0;
    if (lastSlot != 0) *lastSlot = last;
    NumAllocatedSlots += count;
    if (NumAllocatedSlots > MostNumAllocatedSlots) MostNumAllocatedSlots = NumAllocatedSlots;
    if ((Flags & SLOTPOOL_FLAG_ZERO_ALLOCATED_MEMORY) != 0) {
        for (SlotPoolEntry* slot = first; slot != 0; slot = slot->Next) {
            int words = SlotSize >> 2;
            for (int i = 1; i < words; ++i)
                reinterpret_cast<unsigned int*>(slot)[i] = 0;
        }
    }
    return first;
}

// PC 004660A0..004660E5. PS2 NewSlotPool__15SlotPoolManageriiPCci.
SlotPool* SlotPoolManager::NewSlotPool(int slot_size, int num_slots, const char* debug_name, int memory_pool)
{
    int alignedSize = static_cast<int>((static_cast<unsigned int>(slot_size) + 3u) & ~3u);
    SlotPool* pool = SlotPool::NewSlotPool(alignedSize, num_slots, debug_name, memory_pool);
    if (!pool)
        return 0;
    if (Initialized == 1)
    {
        bNode* head = &SlotPoolList.HeadNode;
        bNode* tail = head->Prev;
        tail->Next = pool;
        head->Prev = pool;
        pool->Prev = tail;
        pool->Next = head;
    }
    return pool;
}

// PC 004660F0..00466136. PS2 DeleteSlotPool__15SlotPoolManagerP8SlotPool.
void SlotPoolManager::DeleteSlotPool(SlotPool* slot_pool)
{
    if (slot_pool == 0) return;
    if (Initialized != 0) {
        bNode* next = slot_pool->Next;
        bNode* previous = slot_pool->Prev;
        previous->Next = next;
        next->Prev = previous;
    }
    if ((slot_pool->Flags & SLOTPOOL_FLAG_WARN_IF_NONEMPTY_DELETE) != 0 && slot_pool->NumAllocatedSlots > 0) slot_pool->GetAllocatedSlot(0);
    do {
        SlotPool* next = slot_pool->NextSlotPool;
        bFree(slot_pool);
        slot_pool = next;
    } while (slot_pool != 0);
}

// PC 004662E0..00466326. PS2 bNewSlotPool__FiiPCci.
SlotPool* bNewSlotPool(int slot_size, int num_slots, const char* debug_name, int memory_pool)
{
    slot_size = static_cast<int>((static_cast<unsigned int>(slot_size) + 3u) & ~3u);
    SlotPool* pool = SlotPool::NewSlotPool(slot_size, num_slots, debug_name, memory_pool);
    if (pool == 0) return pool;
    if (TheSlotPoolManager.Initialized == 1) {
        bNode* tail = TheSlotPoolManager.SlotPoolList.HeadNode.Prev;
        tail->Next = pool;
        TheSlotPoolManager.SlotPoolList.HeadNode.Prev = pool;
        pool->Prev = tail;
        pool->Next = &TheSlotPoolManager.SlotPoolList.HeadNode;
    }
    return pool;
}

// PC 00466330..0046633F. PS2 bDeleteSlotPool__FP8SlotPool.
void bDeleteSlotPool(SlotPool* slot_pool)
{
    TheSlotPoolManager.DeleteSlotPool(slot_pool);
}

// PC 00466340..00466349. Original bOMalloc__FP8SlotPool: expanding allocation.
// The previous bMalloc label was corrected from the original named call graph.
void* bOMalloc(SlotPool* slot_pool)
{
    return slot_pool->Malloc();
}

// PC 00463C70..00463C92. Original bMalloc__FP8SlotPool: fast allocation.
void* bMalloc(SlotPool* pool)
{
    return pool->FastMalloc();
}

// PC 00466350..00466363. PS2 bMalloc__FP8SlotPooliPPv.
void* bMalloc(SlotPool* slot_pool, int num_slots, void** last_slot)
{
    return slot_pool->Malloc(num_slots, last_slot);
}

// Original global at PC 00910EF8; startup initializer calls 00464D30.
SlotPoolManager TheSlotPoolManager;

// PC 00463CA0..00463CBA. PS2 bFree__FP8SlotPoolPv.
void bFree(SlotPool* slot_pool, void* p)
{
    SlotPoolEntry* entry = static_cast<SlotPoolEntry*>(p);
    int count = slot_pool->NumAllocatedSlots;
    entry->Next = slot_pool->FreeSlots;
    slot_pool->NumAllocatedSlots = count - 1;
    slot_pool->FreeSlots = entry;
}

// PC 00463CC0..00463CF6. PS2 bFree__FP8SlotPoolPvT1.
void bFree(SlotPool* slot_pool, void* first_slot, void* last_slot)
{
    SlotPoolEntry* first = static_cast<SlotPoolEntry*>(first_slot);
    SlotPoolEntry* last = static_cast<SlotPoolEntry*>(last_slot);
    last->Next = 0;
    int count = 0;
    for (SlotPoolEntry* slot = first; slot; slot = slot->Next)
        ++count;
    slot_pool->NumAllocatedSlots -= count;
    last->Next = slot_pool->FreeSlots;
    slot_pool->FreeSlots = first;
}

// PC00463C60..00463C69; original-name binding provisional.
void bFlushSlotPool(SlotPool* pool)
{ pool->FlushSlotPool(); }

int bGetSlotNumber(SlotPool* pool, void* slot)
{ return pool->GetSlotNumber(slot); }

void* bGetSlot(SlotPool* pool, int number)
{ return pool->GetSlot(number); }

// R26 complete native body 0045D310..0045D314.
const char* SlotPool::GetName()
{
    return DebugName;
}

// R26 complete native body 0045D320..0045D32C.

// R26 complete native body 0045D330..0045D33B.
int SlotPool::IsEmpty()
{
    return NumAllocatedSlots == 0;
}

// R26 complete native body 0045D340..0045D347.
int SlotPool::CountFreeSlots()
{
    return static_cast<int>(static_cast<unsigned int>(TotalNumSlots) - static_cast<unsigned int>(NumAllocatedSlots));
}

// R26 complete native body 0045D350..0045D354.
int SlotPool::CountAllocatedSlots()
{
    return NumAllocatedSlots;
}

// R26 complete native body 0045D360..0045D364.
int SlotPool::CountTotalSlots()
{
    return TotalNumSlots;
}

// R26 complete native body 0045D370..0045D374.
int SlotPool::CountMostAllocatedSlots()
{
    return MostNumAllocatedSlots;
}

// PC 00463D20..00463D37. Provisional name: the retail body only traverses the list.
// The PS2 PrintAllSlotPools declaration is a lead, not a promoted PC identity.
void SlotPoolManager::TraverseSlotPoolsForDiagnostics()
{
    bNode* node = SlotPoolList.HeadNode.Next;
    while (node != &SlotPoolList.HeadNode)
        node = node->Next;
}
