#include "../inc/bSlotPool.hpp"
#include "../inc/bware.hpp"
#include <cstring>

extern "C" __declspec(dllimport) int __stdcall IsBadReadPtr(const void* address, unsigned int sizeBytes);

int bIsSlotPoolFull(SlotPool* slot_pool)
{
    return slot_pool->NumAllocatedSlots == slot_pool->TotalNumSlots;
}

int bCountFreeSlots(SlotPool* slot_pool)
{
    return slot_pool->TotalNumSlots - slot_pool->NumAllocatedSlots;
}

int bCountTotalSlots(SlotPool* slot_pool)
{
    return slot_pool->TotalNumSlots;
}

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

void* SlotPool::GetSlot(int slot_number)
{
    for (SlotPool* pool = this; pool != 0; pool = pool->NextSlotPool) {
        if (slot_number >= 0 && slot_number < pool->NumSlots)
            return reinterpret_cast<unsigned char*>(pool->Slots) + static_cast<unsigned int>(SlotSize) * static_cast<unsigned int>(slot_number);
        slot_number -= pool->NumSlots;
    }
    return 0;
}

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

void SlotPool::Free(void* memory)
{
    int count = NumAllocatedSlots;
    SlotPoolEntry* slot = static_cast<SlotPoolEntry*>(memory);
    slot->Next = FreeSlots;
    NumAllocatedSlots = count - 1;
    FreeSlots = slot;
}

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

SlotPoolManager::SlotPoolManager()
{
    Initialized = 1;
}

SlotPoolManager::~SlotPoolManager()
{
    Initialized = 0;
    bNode* head = &SlotPoolList.HeadNode;
    head->Next = head;
    head->Prev = head;

}

void SlotPool::DeleteSlotPool(SlotPool* slot_pool)
{
    if (slot_pool != 0) bFree(slot_pool);
}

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

void SlotPoolManager::CleanupExpandedSlotPools()
{
    bNode* listNode = SlotPoolList.HeadNode.Next;
    while (listNode != &SlotPoolList.HeadNode) {
        static_cast<SlotPool*>(listNode)->CleanupExpandedSlotPools();
        listNode = listNode->Next;
    }
}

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

void SlotPool::ExpandSlotPool(int num_extra_slots)
{
    SlotPool* pool = NewSlotPool(SlotSize, num_extra_slots, DebugName, MemoryPool);
    pool->Flags = Flags;
    SlotPool* last = this;
    while (last->NextSlotPool != 0) last = last->NextSlotPool;
    last->NextSlotPool = pool;
    int offset = static_cast<int>((static_cast<unsigned int>(num_extra_slots) - 1u) * static_cast<unsigned int>(SlotSize));
    const int words = offset / static_cast<int>(sizeof(SlotPoolEntry));
    SlotPoolEntry* tail = reinterpret_cast<SlotPoolEntry*>(reinterpret_cast<unsigned char*>(pool->Slots) +
                                                         words * static_cast<int>(sizeof(SlotPoolEntry)));
    tail->Next = FreeSlots;
    FreeSlots = pool->FreeSlots;
    pool->FreeSlots = 0;
    TotalNumSlots += num_extra_slots;
}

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

void* SlotPool::Malloc(int num_slots, void** last_slot)
{
    if (num_slots == 0) return 0;
    if (TotalNumSlots - NumAllocatedSlots < num_slots) {
        if (Flags & SLOTPOOL_FLAG_OVERFLOW_IF_FULL) {
            int expand = NumSlots / 4 + 1;
            if (expand < num_slots) expand = num_slots;
            ExpandSlotPool(expand);
        } else return 0;
    }
    SlotPoolEntry* last = FreeSlots;
    SlotPoolEntry* first = last;
    int index = 0;
    while (last != 0 && index < num_slots - 1) { last = last->Next; ++index; }
    if (last == 0) return 0;
    FreeSlots = last->Next;
    last->Next = 0;
    if (last_slot != 0) *last_slot = last;
    NumAllocatedSlots += num_slots;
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

void bDeleteSlotPool(SlotPool* slot_pool)
{
    TheSlotPoolManager.DeleteSlotPool(slot_pool);
}

void* bOMalloc(SlotPool* slot_pool)
{
    return slot_pool->Malloc();
}

void* bMalloc(SlotPool* slot_pool)
{
    return slot_pool->FastMalloc();
}

void* bMalloc(SlotPool* slot_pool, int num_slots, void** last_slot)
{
    return slot_pool->Malloc(num_slots, last_slot);
}

SlotPoolManager TheSlotPoolManager;

void bFree(SlotPool* slot_pool, void* p)
{
    SlotPoolEntry* entry = static_cast<SlotPoolEntry*>(p);
    int count = slot_pool->NumAllocatedSlots;
    entry->Next = slot_pool->FreeSlots;
    slot_pool->NumAllocatedSlots = count - 1;
    slot_pool->FreeSlots = entry;
}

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

void bFlushSlotPool(SlotPool* slot_pool)
{ slot_pool->FlushSlotPool(); }

int bGetSlotNumber(SlotPool* slot_pool, void* slot)
{ return slot_pool->GetSlotNumber(slot); }

void* bGetSlot(SlotPool* slot_pool, int slot_number)
{ return slot_pool->GetSlot(slot_number); }

const char* SlotPool::GetName()
{
    return DebugName;
}

int SlotPool::IsEmpty()
{
    return NumAllocatedSlots == 0;
}

int SlotPool::CountFreeSlots()
{
    return static_cast<int>(static_cast<unsigned int>(TotalNumSlots) - static_cast<unsigned int>(NumAllocatedSlots));
}

int SlotPool::CountAllocatedSlots()
{
    return NumAllocatedSlots;
}

int SlotPool::CountTotalSlots()
{
    return TotalNumSlots;
}

int SlotPool::CountMostAllocatedSlots()
{
    return MostNumAllocatedSlots;
}

void SlotPoolManager::TraverseSlotPoolsForDiagnostics()
{
    bNode* listNode = SlotPoolList.HeadNode.Next;
    while (listNode != &SlotPoolList.HeadNode)
        listNode = listNode->Next;
}
