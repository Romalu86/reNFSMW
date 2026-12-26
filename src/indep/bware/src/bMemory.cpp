#include "../../src/Identifiers/CommonValues.hpp"
#include "../../src/Identifiers/EngineLimits.hpp"
#include "../../src/Identifiers/MemoryFlags.hpp"
#include "../../src/Identifiers/Resources.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

#include "bware.hpp"
#include "bMemoryAllocator.hpp"
#include "bList.hpp"
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <new>
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class FreeBlock : public bTNode<FreeBlock>
{
public:
    int Size;
    unsigned int MagicNumber;
    FreeBlock* GetTop();
};

class AllocationHeader : public bTNode<AllocationHeader>
{
public:
    unsigned char PoolNum;
    unsigned char MagicNumber;
    unsigned short FrontPadding;
    int Size;
    int RequestedSize;
    void* GetBottomAddress();
    void* GetAllocAddress();
    const char* GetDebugText();

    int GetAllocationNumber() { return 0; }
};

struct BorrowedMemoryBlock : public bNode
{
    void* Address;
    int Size;
    __forceinline explicit BorrowedMemoryBlock(int size);
    __forceinline ~BorrowedMemoryBlock();
    void* GetAddress();
    int GetSize();
};

class MemoryPool
{
public:
    MemoryPool()
        : FreeBlockList(bList::DeferredInitialization),
          AllocationHeaderList(bList::DeferredInitialization),
          BorrowedMemoryBlockList(bList::DeferredInitialization) {}
    const char* pDebugName;
    bTList<FreeBlock> FreeBlockList;
    bTList<AllocationHeader> AllocationHeaderList;
    bList BorrowedMemoryBlockList;
    int InitialAddress;
    int InitialSize;
    int NumAllocations;
    int TotalNumAllocations;
    int PoolSize;
    int AmountAllocated;
    int MostAmountAllocated;
    int AmountFree;
    int LeastAmountFree;
    bool DebugFillEnabled;
    bool DebugTracingEnabled;
    bMutex Mutex;

    void Init(void* memory, int memory_size, const char* debug_name);
    void Close();
    void AddMemory(void* memory, int size);
    void RemoveMemory(void* memory, int size);

    void FreeMemory(void* memory, int size, const char* debugText);
    void AddFreeMemory(void* memory, int size, const char* debugText);
    void* AllocateMemory(int size, int alignment, int alignment_offset, int start_from_top,
                         int use_best_fit, int* new_size);
    int GetAmountFree();
    int GetLargestFreeBlock();
    void VerifyPoolIntegrity(bool verify_free_pattern);
    int CountAllocations(const char* debug_text);
    void PrintAllocationsByAddress(int from_allocation, int to_allocation);
    void PrintAllocations(int from_allocation, int to_allocation);
    AllocationHeader* FindAllocation(int allocation_num);
    int GetAllocations(void** allocations, int max_allocations);
    const char* GetName();
    bool IsInPool(int address);
    int GetPoolSize();
    bool IsEmpty();
    bool SetDebugFill(bool enabled);
    bool SetDebugTracing(bool enabled);
    void AddAllocationHeader(AllocationHeader* allocation);
    void RemoveAllocationHeader(AllocationHeader* allocation);
    void PcGetInitialMemory(int& address, int& size);
    void TraceNewPool();
    void TraceAllocateMemory(void* memory, int size);
};

struct MemoryPoolInfo
{
    bool NumberReserved;
    bool TopMeansLargerAddress;
    int OverflowPoolNumber;
    MemoryPoolOverrideInfo* OverrideInfo;
};

#pragma bss_seg(push, ".bss$M01")
int bMemoryAutomaticVerifyPoolIntegrity;
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$670")
int MemoryAddressFilterBypass;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$671")
unsigned int MemoryAddressFilterBegin;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$672")
unsigned int MemoryAddressFilterEnd;
#pragma bss_seg(pop)
int EnableCleanupBorrowedMemoryBlock = 1;
int BorrowMemoryBlockMinSize = 0x19000;
#pragma bss_seg(push, ".bss$MRF")
int bMemoryRandomFillPattern;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM1")
int bMemoryTracing;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$X70")
int bMemoryBreakOnAllocationNumber = -1;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$673")
int bMemoryAllocationNumber;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$M02")
const char* pTraceDebugText;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$M02")
int TraceDebugLine;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$674")
int MemoryInitialized;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$663")
MemoryPoolInfo MemoryPoolInfoTable[16];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM2")
MemoryPool* MemoryPools[16];
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$A26")
__declspec(align(4)) unsigned char MemoryPoolMem[16][sizeof(MemoryPool)];
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$Y97")
int bMemoryPersistentPoolNumber = -1;
#pragma data_seg(pop)

#pragma bss_seg(push, ".bss$BM3")
static bool FreeMemoryCorruptionReported;
#pragma bss_seg(pop)
extern unsigned int bTickerShift;

bool IsMemoryAddressSelected(const void* memory)
{
    if (MemoryAddressFilterBypass)
        return true;
    const unsigned int address = reinterpret_cast<unsigned int>(memory);
    if (address >= MemoryAddressFilterBegin && address < MemoryAddressFilterEnd) return true;
    return false;
}

void* BorrowedMemoryBlock::GetAddress()
{
    return Address;
}

int BorrowedMemoryBlock::GetSize()
{
    return Size;
}

int GetAlignmentAdjustTop(int address, int alignment, int alignment_offset)
{
    unsigned int sum = static_cast<unsigned int>(address) + static_cast<unsigned int>(alignment_offset);
    int masked = static_cast<int>(sum & (static_cast<unsigned int>(alignment) - 1));
    int difference = static_cast<int>(static_cast<unsigned int>(alignment) - static_cast<unsigned int>(masked));
    return difference % alignment;
}

int GetAlignmentAdjustBottom(int address, int alignment, int alignment_offset)
{
    unsigned int sum = static_cast<unsigned int>(address) + static_cast<unsigned int>(alignment_offset);
    int masked = static_cast<int>(sum & (static_cast<unsigned int>(alignment) - 1));
    return masked % alignment;
}

void MemoryPool::Init(void* memory, int memory_size, const char* debug_name)
{
    bNode* sentinel = &FreeBlockList.HeadNode;
    sentinel->Next = sentinel;
    sentinel->Prev = sentinel;
    sentinel = &AllocationHeaderList.HeadNode;
    sentinel->Next = sentinel;
    sentinel->Prev = sentinel;
    sentinel = &BorrowedMemoryBlockList.HeadNode;
    sentinel->Next = sentinel;
    sentinel->Prev = sentinel;
    InitialAddress = reinterpret_cast<int>(memory);
    InitialSize = memory_size;
    NumAllocations = 0;
    TotalNumAllocations = 0;
    PoolSize = 0;
    AmountAllocated = 0;
    MostAmountAllocated = 0;
    AmountFree = 0;
    LeastAmountFree = 0;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Create();
    DebugFillEnabled = true;
    DebugTracingEnabled = true;
    pDebugName = debug_name;
    if (bMemoryTracing)
        TraceNewPool();
    PoolSize += memory_size;
    AddFreeMemory(memory, memory_size, pDebugName);
}

#pragma inline_depth(1)
void MemoryPool::Close()
{
    if (NumAllocations > 0)
    {
        PrintAllocationsByAddress(0, B_MEMORY_PRINT_LAST_ALLOCATION);
        __debugbreak();
    }
    bNode* head = &BorrowedMemoryBlockList.HeadNode;
    if (head->Next != head)
    {
        do
        {
            _ReadWriteBarrier();
            BorrowedMemoryBlock* block = static_cast<BorrowedMemoryBlock*>(head->Next);
            block->Remove();
            block->~BorrowedMemoryBlock();
            std::free(block);
        } while (head->Next != head);
    }
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Destroy();
}
#pragma inline_depth()

void MemoryPool::AddMemory(void* p, int size)
{
    PoolSize += size;
    AddFreeMemory(p, size, pDebugName);
}

void MemoryPool::RemoveMemory(void* p, int size)
{
    Mutex.Lock();
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
    {
        if (listNode != p)
            continue;
        if (!listNode || static_cast<FreeBlock*>(listNode)->Size != size)
            break;
        bNode* next = listNode->Next;
        bNode* previous = listNode->Prev;
        previous->Next = next;
        next->Prev = previous;
        PoolSize -= size;
        AmountFree = PoolSize - AmountAllocated;
        Mutex.Unlock();
        return;
    }
    __debugbreak();
    _ReadWriteBarrier();
    Mutex.Unlock();
}

void MemoryPool::FreeMemory(void* memory, int size, const char* debugText)
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    AddFreeMemory(memory, size, debugText);
    AmountAllocated -= size;
    AmountFree = PoolSize - AmountAllocated;
    --NumAllocations;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
}

#pragma optimize("s", on)
void MemoryPool::AddFreeMemory(void* memory, int size, const char* debugText)
{
    (void)debugText;
    if (!size)
        return;
    Mutex.Lock();
    FreeBlock* block = ::new (memory) FreeBlock;
    block->Size = size;
    block->MagicNumber = MEMORY_MARKER_BLOCK_SIGNATURE;
    bNode* head = &FreeBlockList.HeadNode;
    bNode* next = head->Next;
    while (next != head && reinterpret_cast<unsigned int>(next) <= reinterpret_cast<unsigned int>(block))
        next = next->Next;
    block->Prev = next->Prev;
    next->Prev->Next = block;
    next->Prev = block;
    block->Next = next;
    unsigned char* fillStart = reinterpret_cast<unsigned char*>(block) + sizeof(FreeBlock);
    unsigned char* fillEnd = reinterpret_cast<unsigned char*>(block) + block->Size;
    FreeBlock* merged = block;
    if (fillEnd == reinterpret_cast<unsigned char*>(next))
    {
        block->Size += static_cast<FreeBlock*>(next)->Size;
        fillEnd = reinterpret_cast<unsigned char*>(next) + sizeof(FreeBlock);
        next->Prev->Next = next->Next;
        next->Next->Prev = next->Prev;
    }
    FreeBlock* previous = static_cast<FreeBlock*>(block->Prev);
    if (reinterpret_cast<unsigned char*>(previous) + previous->Size == reinterpret_cast<unsigned char*>(block))
    {
        previous->Size += block->Size;
        fillStart = reinterpret_cast<unsigned char*>(block);
        block->Prev->Next = block->Next;
        block->Next->Prev = block->Prev;
        merged = previous;
    }
    if (DebugFillEnabled)
    {
        unsigned char fill = B_MEMORY_FILL_PATTERN;
        if (bMemoryRandomFillPattern)
        {
            LARGE_INTEGER counter;
            QueryPerformanceCounter(&counter);
            fill = static_cast<unsigned char>(counter.QuadPart >> bTickerShift);
        }
        std::memset(fillStart, fill, static_cast<unsigned int>(fillEnd - fillStart));
    }
    if (EnableCleanupBorrowedMemoryBlock)
    {
        bNode* borrowedHead = &BorrowedMemoryBlockList.HeadNode;
        for (bNode* listNode = borrowedHead->Next; listNode != borrowedHead; listNode = listNode->Next)
        {
            BorrowedMemoryBlock* borrowed = static_cast<BorrowedMemoryBlock*>(listNode);
            if (borrowed->Address == merged && borrowed->Size == merged->Size)
            {
                PoolSize -= borrowed->Size;
                merged->Prev->Next = merged->Next;
                merged->Next->Prev = merged->Prev;
                borrowed->Prev->Next = borrowed->Next;
                borrowed->Next->Prev = borrowed->Prev;
                borrowed->~BorrowedMemoryBlock();
                std::free(borrowed);
                break;
            }
        }
    }
    Mutex.Unlock();
}
#pragma optimize("", on)

BorrowedMemoryBlock::BorrowedMemoryBlock(int size)
{
    Size = size;
    Address = std::malloc(static_cast<std::size_t>(size));
}

BorrowedMemoryBlock::~BorrowedMemoryBlock()
{
    std::free(Address);
}

void* MemoryPool::AllocateMemory(int size, int alignment, int alignment_offset, int start_from_top, int use_best_fit, int* new_size)
{
    for (;;)
    {
        reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
        size = static_cast<int>((static_cast<unsigned int>(size) + 3u) & ~3u);
        if (size < 16)
            size = 16;
        FreeBlock* selected = 0;
        int selectedAdjustment = 0;
        int smallestRemainder = B_MEMORY_NO_REMAINDER_LIMIT;
        if (start_from_top)
        {
            for (bNode* node = FreeBlockList.HeadNode.Next; node != &FreeBlockList.HeadNode; node = node->Next)
            {
                FreeBlock* block = static_cast<FreeBlock*>(node);
                int adjustment = GetAlignmentAdjustTop(reinterpret_cast<int>(block), alignment, alignment_offset);
                int remaining = block->Size - adjustment - size;
                if ((remaining == 0 || remaining >= 16) && remaining < smallestRemainder)
                {
                    selected = block;
                    smallestRemainder = remaining;
                    selectedAdjustment = adjustment;
                    if (!use_best_fit)
                        break;
                }
            }
        }
        else
        {
            for (bNode* node = FreeBlockList.HeadNode.Prev; node != &FreeBlockList.HeadNode; node = node->Prev)
            {
                FreeBlock* block = static_cast<FreeBlock*>(node);
                int adjustment = GetAlignmentAdjustBottom(static_cast<int>(reinterpret_cast<unsigned int>(block) + block->Size - size), alignment, alignment_offset);
                int remaining = block->Size - adjustment - size;
                if ((remaining == 0 || remaining >= 16) && remaining < smallestRemainder)
                {
                    selected = block;
                    smallestRemainder = remaining;
                    selectedAdjustment = adjustment;
                    if (!use_best_fit)
                        break;
                }
            }
        }
        if (!selected)
        {
            reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
            int borrowSize = static_cast<int>(static_cast<unsigned int>(alignment) +
                                              static_cast<unsigned int>(size) + sizeof(FreeBlock));
            if (borrowSize < BorrowMemoryBlockMinSize)
                borrowSize = BorrowMemoryBlockMinSize;
            void* storage = std::malloc(sizeof(BorrowedMemoryBlock));
            BorrowedMemoryBlock* borrowed = storage ? ::new (storage) BorrowedMemoryBlock(borrowSize) : 0;

            void* address = borrowed->Address;
            if (!address)
            {
                borrowed->BorrowedMemoryBlock::~BorrowedMemoryBlock();
                std::free(borrowed);
                return 0;
            }
            int borrowedSize = borrowed->Size;
            PoolSize += borrowedSize;
            AddFreeMemory(address, borrowedSize, pDebugName);
            bNode* borrowedHead = &BorrowedMemoryBlockList.HeadNode;
            bNode* previous = borrowedHead->Prev;
            previous->Next = borrowed;
            borrowedHead->Prev = borrowed;
            borrowed->Prev = previous;
            borrowed->Next = borrowedHead;
            continue;
        }
        size += selectedAdjustment;
        unsigned char* result;
        if (!start_from_top)
        {
            int remainder = selected->Size - size;
            result = reinterpret_cast<unsigned char*>(selected) + remainder;
            selected->Size = remainder;
            if (!remainder)
            {
                bNode* successor = selected->Next;
                bNode* predecessor = selected->Prev;
                predecessor->Next = successor;
                successor->Prev = predecessor;
            }
        }
        else
        {
            int remainder = selected->Size - size;
            result = reinterpret_cast<unsigned char*>(selected);
            if (remainder)
            {
                FreeBlock* split = ::new (result + size) FreeBlock;
                split->Size = remainder;
                split->MagicNumber = MEMORY_MARKER_BLOCK_SIGNATURE;
                bNode* successor = selected->Next;
                selected->Next = split;
                successor->Prev = split;
                split->Prev = selected;
                split->Next = successor;
            }
            bNode* successor = selected->Next;
            bNode* predecessor = selected->Prev;
            predecessor->Next = successor;
            successor->Prev = predecessor;
        }
        if (DebugFillEnabled)
        {
            if (bMemoryRandomFillPattern)
            {
                LARGE_INTEGER counter;
                QueryPerformanceCounter(&counter);
                int fill = static_cast<int>(counter.QuadPart >> bTickerShift);
                std::memset(result, fill, static_cast<unsigned int>(size));
            }
            else
                std::memset(result, B_MEMORY_ALLOCATION_PATTERN, static_cast<unsigned int>(size));
        }
        ++NumAllocations;
        ++TotalNumAllocations;
        AmountAllocated += size;
        if (AmountAllocated > MostAmountAllocated)
            MostAmountAllocated = AmountAllocated;
        AmountFree = PoolSize - AmountAllocated;
        LeastAmountFree = PoolSize - MostAmountAllocated;
        reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
        *new_size = size;
        return result;
    }
}

int MemoryPool::GetAmountFree()
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    int freeMemory = 0;
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
        freeMemory += static_cast<FreeBlock*>(listNode)->Size;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
    return freeMemory;
}

int MemoryPool::GetLargestFreeBlock()
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    int largest = 0;
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
        if (static_cast<FreeBlock*>(listNode)->Size > largest)
            largest = static_cast<FreeBlock*>(listNode)->Size;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
    return largest;
}

void MemoryPool::VerifyPoolIntegrity(bool verify_free_pattern)
{
    Mutex.Lock();
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
    {
        if (IsBadReadPtr(listNode, 1))
            goto damagedFreeBlock;
        if (IsBadReadPtr(listNode->GetNext(), 1))
            goto damagedFreeBlock;
        if (IsBadReadPtr(listNode->GetPrev(), 1))
            goto damagedFreeBlock;
        if (static_cast<FreeBlock*>(listNode)->MagicNumber != MEMORY_MARKER_BLOCK_SIGNATURE)
            goto damagedFreeBlock;
        if (FreeMemoryCorruptionReported)
            break;
        if (verify_free_pattern && DebugFillEnabled && !bMemoryRandomFillPattern)
        {
            unsigned int* cursor = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(listNode) + sizeof(FreeBlock));
            unsigned int* end = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(listNode) + static_cast<FreeBlock*>(listNode)->Size);
            while (cursor != end)
            {
                if (*cursor != MEMORY_MARKER_FREED_BLOCK)
                    goto damagedFill;
                ++cursor;
            }
        }
    }
    head = &AllocationHeaderList.HeadNode;
    for (bNode* allocation = head->Next; allocation != head; allocation = allocation->Next)
    {
        if (IsBadReadPtr(allocation, 1))
            goto damagedAllocation;
        if (IsBadReadPtr(allocation->GetNext(), 1))
            goto damagedAllocation;
        if (IsBadReadPtr(allocation->GetPrev(), 1))
            goto damagedAllocation;
        if (static_cast<AllocationHeader*>(allocation)->MagicNumber != MEMORY_HEADER_ALLOCATION_MAGIC)
            goto damagedAllocation;
    }
    Mutex.Unlock();
    return;
damagedFill:
    FreeMemoryCorruptionReported = true;
damagedFreeBlock:
    __debugbreak();
    _ReadWriteBarrier();
    PrintAllocationsByAddress(0, B_MEMORY_PRINT_LAST_ALLOCATION);
    Mutex.Unlock();
    return;
damagedAllocation:
    __debugbreak();
    Mutex.Unlock();
}

int MemoryPool::CountAllocations(const char* debug_text)
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    int total = 0;
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
        if (bMatchNameWithWildcard(debug_text, static_cast<AllocationHeader*>(listNode)->GetDebugText()))
            total += static_cast<AllocationHeader*>(listNode)->Size;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
    return total;
}

int CheckFlipMemoryByAddress(AllocationHeader* first, AllocationHeader* second)
{
    unsigned int a = reinterpret_cast<unsigned int>(first) - first->FrontPadding;
    unsigned int b = reinterpret_cast<unsigned int>(second) - second->FrontPadding;
    return a <= b;
}

int CheckFlipMemoryByAllocationNumber(AllocationHeader* first, AllocationHeader* second)
{
    (void)first;
    (void)second;
    return 1;
}

void MemoryPool::PrintAllocationsByAddress(int from_allocation, int to_allocation)
{
    AllocationHeaderList.Sort(reinterpret_cast<int (*)(bNode*, bNode*)>(CheckFlipMemoryByAddress));
    bReleasePrintf("\nMemoryPool: \"%s\"\n", pDebugName);
    bReleasePrintf("AllocationNumber Address      Size    Debug Text (& Line)\n");
    bReleasePrintf("=========================================================\n");
    AllocationHeader* previous = 0;
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
    {
        AllocationHeader* header = static_cast<AllocationHeader*>(listNode);
        if (from_allocation <= header->GetAllocationNumber() && to_allocation > header->GetAllocationNumber())
        {
            if (previous)
            {
                const unsigned int address = reinterpret_cast<unsigned int>(header) - header->FrontPadding;
                int gap = static_cast<int>(address - (reinterpret_cast<unsigned int>(previous) - previous->FrontPadding) - previous->Size);
                if (gap)
                    bReleasePrintf("     *************** FREE    %6d **************\n", gap);
            }
            const unsigned int address = reinterpret_cast<unsigned int>(header) - header->FrontPadding;
            bReleasePrintf("    %5d        0x%08x %7d   %s", header->GetAllocationNumber(), address, header->Size, "");
            bReleasePrintf("\n");
            previous = header;
        }
        else
            previous = 0;
    }
}

void MemoryPool::PrintAllocations(int from_allocation, int to_allocation)
{
    AllocationHeaderList.Sort(reinterpret_cast<int (*)(bNode*, bNode*)>(CheckFlipMemoryByAllocationNumber));
    bReleasePrintf("\nMemoryPool: \"%s\"\n", pDebugName);
    bReleasePrintf("AllocationNumber Address      Size    Debug Text (& Line)\n");
    bReleasePrintf("=========================================================\n");
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
    {
        AllocationHeader* header = static_cast<AllocationHeader*>(listNode);
        if (from_allocation <= header->GetAllocationNumber() && to_allocation > header->GetAllocationNumber())
        {
            bReleasePrintf("    %5d        0x%08x %7d   %s", header->GetAllocationNumber(),
                           reinterpret_cast<unsigned int>(header) - header->FrontPadding, header->Size, "");
            bReleasePrintf("\n");
        }
    }
}

AllocationHeader* MemoryPool::FindAllocation(int allocation_num)
{
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
        if (!allocation_num)
            return static_cast<AllocationHeader*>(listNode);
    return 0;
}

int MemoryPool::GetAllocations(void** allocations, int max_allocations)
{
    AllocationHeaderList.Sort(reinterpret_cast<int (*)(bNode*, bNode*)>(CheckFlipMemoryByAddress));
    int count = 0;
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* listNode = head->Next; listNode != head; listNode = listNode->Next)
        if (count < max_allocations)
            allocations[count++] = static_cast<AllocationHeader*>(listNode) + 1;
    return count;
}

__declspec(noinline) void MemoryPool::TraceNewPool()
{
    struct { MemoryPool* volatile Pool; char Name[32]; } packet;
    volatile unsigned int* words = reinterpret_cast<volatile unsigned int*>(packet.Name);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    words[6] = 0;
    packet.Pool = this;
    words[7] = 0;
    const char* source = pDebugName;
    if (source)
    {
        char* dest = packet.Name;
        unsigned int left = sizeof(packet.Name) - 1;
        do
        {
            const char ch = *source++;
            --left;
            *dest = ch;
            if (!ch)
                break;
            ++dest;
        } while (left);
    }
}

void MemoryPool::TraceAllocateMemory(void* p, int size)
{
    const char* source = pTraceDebugText;

    struct { MemoryPool* Pool; void* Memory; int Size; int Line; int Number; char Text[48]; } packet;
    packet.Pool = this;
    packet.Memory = p;
    packet.Size = size;
    packet.Line = TraceDebugLine;
    packet.Number = bMemoryAllocationNumber;
    std::memset(packet.Text, 0, sizeof(packet.Text));
    std::memset(packet.Text, 0, sizeof(packet.Text));
    if (source)
    {
        unsigned int i = 0;
        unsigned int left = sizeof(packet.Text) - 1;
        while (left-- && (packet.Text[i] = source[i]) != 0)
            ++i;
    }
    if (*packet.Text)
    {
        const char* cursor = packet.Text;
        while (*++cursor) {}
    }
    pTraceDebugText = 0;
    TraceDebugLine = 0;
}

__declspec(noinline) int bGetFreeMemoryPoolNum()
{
    int index = 0;
    MemoryPoolInfo* info = MemoryPoolInfoTable;
    while (reinterpret_cast<int>(info) < reinterpret_cast<int>(MemoryPoolInfoTable + 16))
    {
        if (!info->NumberReserved && !MemoryPools[index] && !info->OverrideInfo)
            return index;
        ++info;
        ++index;
    }
    return -1;
}

void bReserveMemoryPool(int pool_num)
{
    MemoryPoolInfoTable[pool_num].NumberReserved = true;
}

void bSetMemoryPoolOverrideInfo(int pool_num, MemoryPoolOverrideInfo* override_info)
{ MemoryPoolInfo* info = &MemoryPoolInfoTable[pool_num]; info->OverrideInfo = override_info; info->OverflowPoolNumber = -1; }

void bInitMemoryPool(int pool_num, void* mem, int mem_size, const char* debug_name)
{
    MemoryPoolInfo* info=&MemoryPoolInfoTable[pool_num];
    info->TopMeansLargerAddress=false;
    info->OverflowPoolNumber=-1;
    MemoryPools[pool_num]=reinterpret_cast<MemoryPool*>(MemoryPoolMem[pool_num]);
    ::new (MemoryPools[pool_num]) MemoryPool;
    MemoryPools[pool_num]->Init(mem,mem_size,debug_name);
}

void bCloseMemoryPool(int pool_num)
{
    MemoryPools[pool_num]->Close();
    MemoryPools[pool_num] = 0;
}

bool bSetMemoryPoolDebugFill(int pool_num, bool on_off)
{
    bool previous = MemoryPools[pool_num]->DebugFillEnabled;
    MemoryPools[pool_num]->DebugFillEnabled = on_off;
    return previous;
}

void bAddToMemoryPool(int pool_num, void* mem, int mem_size)
{
    MemoryPool* pool = MemoryPools[pool_num];
    pool->PoolSize += mem_size;
    pool->AddFreeMemory(mem, mem_size, pool->pDebugName);
}

void bRemoveFromMemoryPool(int pool_num, void* mem, int mem_size)
{
    MemoryPools[pool_num]->RemoveMemory(mem, mem_size);
}

bool bSetMemoryPoolDebugTracing(int pool_num, bool on_off)
{
    if (!on_off)
    {
        void* temporaryAllocation = bWareMalloc(16, 0, 0, (pool_num & 15) | B_MEMORY_FROM_TOP);
        bool previous = MemoryPools[pool_num]->DebugTracingEnabled;
        MemoryPools[pool_num]->DebugTracingEnabled = false;
        bFree(temporaryAllocation);
        return previous;
    }
    bool previous = MemoryPools[pool_num]->DebugTracingEnabled;
    MemoryPools[pool_num]->DebugTracingEnabled = on_off;
    return previous;
}

void bSetMemoryPoolTopDirection(int pool_num, bool top_means_larger_address)
{
    MemoryPoolInfoTable[pool_num].TopMeansLargerAddress = top_means_larger_address;
}

void bMemorySetOverflowPoolNumber(int pool_num, int overflow_pool_number)
{
    MemoryPoolInfoTable[pool_num].OverflowPoolNumber = overflow_pool_number;
}

void bMemoryInit()
{
    if (!MemoryInitialized)
    {
        MemoryPoolInfoTable[0].TopMeansLargerAddress = false;
        MemoryPoolInfoTable[0].OverflowPoolNumber = -1;
        MemoryPools[0] = ::new (MemoryPoolMem[0]) MemoryPool;
        MemoryPools[0]->Init(0, 0, "Main Pool");
        MemoryInitialized = 1;
    }
}

void* bMalloc(int size, int allocation_params)
{
    return bWareMalloc(size, 0, 0, allocation_params);
}

void* bWareMalloc(int size, const char* debug_text, int debug_line, int allocation_params)
{
    MemoryPoolInfo* info = &MemoryPoolInfoTable[allocation_params & 15];
    if (info->OverflowPoolNumber != -1)
    {
        int overflow_allocation_params = (allocation_params & ~15) | (info->OverflowPoolNumber & 15);
        if (bLargestMalloc(overflow_allocation_params) > size)
        {
            info = &MemoryPoolInfoTable[info->OverflowPoolNumber];
            allocation_params = overflow_allocation_params;
        }
    }
    if (info->TopMeansLargerAddress)
        allocation_params ^= B_MEMORY_FROM_TOP;
    if (info->OverrideInfo)
    {
        MemoryPoolOverrideInfo* override_info = info->OverrideInfo;
        return override_info->Malloc(override_info->Pool, size, debug_text, debug_line, allocation_params);
    }
    pTraceDebugText = debug_text;
    TraceDebugLine = debug_line;
    if (!MemoryInitialized)
        bMemoryInit();
    if (bMemoryAutomaticVerifyPoolIntegrity && !(bMemoryAllocationNumber % bMemoryAutomaticVerifyPoolIntegrity))
        if (MemoryPools[allocation_params & 15])
            MemoryPools[allocation_params & 15]->VerifyPoolIntegrity(true);
    int alignment = (allocation_params >> 6) & B_MEMORY_ALIGNMENT_MASK;
    if (!alignment)
        alignment = 16;
    int alignment_offset = ((allocation_params >> 17) & B_MEMORY_ALIGNMENT_MASK) + static_cast<int>(sizeof(AllocationHeader));
    int fromTop = allocation_params & B_MEMORY_FROM_TOP;
    int bestFit = allocation_params & B_MEMORY_BEST_FIT;
    int pool_num = allocation_params & 15;
    MemoryPool* pool = MemoryPools[pool_num];
    int new_size;
    void* memory = pool->AllocateMemory(static_cast<int>(static_cast<unsigned int>(size) + sizeof(AllocationHeader)), alignment, alignment_offset, fromTop, bestFit, &new_size);
    if (memory)
    {
        int front_padding = fromTop ? GetAlignmentAdjustTop(reinterpret_cast<int>(memory), alignment, alignment_offset) : 0;
        AllocationHeader* header = ::new (static_cast<unsigned char*>(memory) + front_padding) AllocationHeader;
        bNode* insert_point = &pool->AllocationHeaderList.HeadNode;
        bNode* new_prev = insert_point->Prev;
        new_prev->Next = header;
        insert_point->Prev = header;
        header->Prev = new_prev;
        header->Next = insert_point;
        header->FrontPadding = static_cast<unsigned short>(front_padding);
        header->PoolNum = static_cast<unsigned char>(allocation_params & 15);
        header->MagicNumber = MEMORY_HEADER_ALLOCATION_MAGIC;
        header->Size = new_size;
        header->RequestedSize = size;
        if (bMemoryAllocationNumber == bMemoryBreakOnAllocationNumber)
            __debugbreak();
        ++bMemoryAllocationNumber;
        return header + 1;
    }
    int freeMemory = bCountFreeMemory(pool_num);
    int largest = bLargestMalloc(allocation_params);
    bReleasePrintf("ERROR:  Out of memory in pool %s allocating %s (size = %d).  Largest possible = %d  Total = %d\n",
                   pool->pDebugName, debug_text, size, largest, freeMemory);
    __debugbreak();
    if (MemoryPools[pool_num])
        MemoryPools[pool_num]->PrintAllocationsByAddress(0, B_MEMORY_PRINT_LAST_ALLOCATION);
    __debugbreak();
    return 0;
}

void bFree(void* ptr)
{
    if (!ptr)
        return;
    for (int n = 0; n != 16; ++n)
    {
        MemoryPoolOverrideInfo* override_info = MemoryPoolInfoTable[n].OverrideInfo;
        int address = reinterpret_cast<int>(ptr);
        if (override_info && address >= override_info->Address && address < static_cast<int>(static_cast<unsigned int>(override_info->Address) + static_cast<unsigned int>(override_info->Size)))
        {
            int pool_num = 1;

            for (; pool_num < 16; pool_num += 5)
            {
                MemoryPool* pool = MemoryPools[pool_num];
                if (pool && pool->IsInPool(address)) break;
                pool = MemoryPools[pool_num + 1];
                if (pool && pool->IsInPool(address)) { ++pool_num; break; }
                pool = MemoryPools[pool_num + 2];
                if (pool && pool->IsInPool(address)) { pool_num += 2; break; }
                pool = MemoryPools[pool_num + 3];
                if (pool && pool->IsInPool(address)) { pool_num += 3; break; }
                pool = MemoryPools[pool_num + 4];
                if (pool && pool->IsInPool(address)) { pool_num += 4; break; }
            }
            if (pool_num == 16)
            {
                override_info->Free(override_info->Pool, ptr);
                return;
            }
        }
    }
    AllocationHeader* header = static_cast<AllocationHeader*>(ptr) - 1;
    MemoryPool* pool = MemoryPools[header->PoolNum];
    char s[32] = {0};
    if (bMemoryAutomaticVerifyPoolIntegrity && !(bMemoryAllocationNumber % bMemoryAutomaticVerifyPoolIntegrity) && pool)
        pool->VerifyPoolIntegrity(true);
    if (header->MagicNumber != MEMORY_HEADER_ALLOCATION_MAGIC)
    {
        __debugbreak();
        return;
    }
    void* bottom = reinterpret_cast<unsigned char*>(header) - header->FrontPadding;
    header->MagicNumber = 0;
    header->Prev->Next = header->Next;
    header->Next->Prev = header->Prev;
    int size = header->Size;
    pool->Mutex.Lock();
    pool->AddFreeMemory(bottom, size, s);
    pool->AmountAllocated -= size;
    pool->AmountFree = pool->PoolSize - pool->AmountAllocated;
    --pool->NumAllocations;
    pool->Mutex.Unlock();
    if (MemoryInitialized && !MemoryPools[0]->NumAllocations)
    {
        MemoryPools[0]->Close();
        MemoryPools[0] = 0;
        MemoryInitialized = 0;
    }
}

int bGetMallocSize(const void* memory)
{
    return memory ? (static_cast<const AllocationHeader*>(memory) - 1)->RequestedSize : 0;
}

int bGetMallocPool(void* memory)
{
    return memory ? (static_cast<AllocationHeader*>(memory) - 1)->PoolNum : 0;
}

int bGetMallocNumber(void* ptr)
{
    (void)ptr;
    return 0;
}

const char* bGetMallocName(void* ptr)
{
    return ptr ? "" : 0;
}

int bCountFreeMemory(int pool)
{
    MemoryPool* memoryPool = MemoryPools[pool];
    if (!memoryPool)
    {
        MemoryPoolOverrideInfo* info = MemoryPoolInfoTable[pool].OverrideInfo;
        return info ? info->GetAmountFree(info->Pool) : 0;
    }
    return memoryPool->GetAmountFree();
}

int bGetPoolSize(int pool)
{
    if (!MemoryPools[pool]) return 0;
    return MemoryPools[pool]->PoolSize;
}

int bLargestMalloc(int allocation_params)
{
    int poolNumber = allocation_params & 15;
    MemoryPool* pool = MemoryPools[poolNumber];
    int freeSize, alignment, reserve;
    if (!pool)
    {
        MemoryPoolOverrideInfo* info = MemoryPoolInfoTable[poolNumber].OverrideInfo;
        if (!info)
            goto empty;
        return info->GetLargestFreeBlock(info->Pool);
    }
    if (!poolNumber)
        return B_MEMORY_DEFAULT_POOL_MAX_BLOCK;
    freeSize = pool->GetLargestFreeBlock() - B_MEMORY_BLOCK_OVERHEAD;
    alignment = (allocation_params >> 6) & B_MEMORY_ALIGNMENT_MASK;
    if (!alignment)
        alignment = 16;
    reserve = alignment;
    if (alignment < 128)
        reserve = 128;
    freeSize -= reserve;
    if (freeSize >= 0)
        return freeSize;
empty:
    return 0;
}

void bVerifyPoolIntegrity(int pool)
{
    if (MemoryPools[pool])
        MemoryPools[pool]->VerifyPoolIntegrity(true);
}

const char* bGetMemoryPoolName(int pool_num)
{
    if (MemoryPools[pool_num])
        return MemoryPools[pool_num]->pDebugName;
    MemoryPoolOverrideInfo* info = MemoryPoolInfoTable[pool_num].OverrideInfo;
    return info ? info->Name : 0;
}

int bGetMemoryPoolNum(const char* memory_pool_name)
{
    for (int i = 0; i < 16; ++i)
    {
        if (MemoryPools[i] && !bStrICmp(MemoryPools[i]->pDebugName, memory_pool_name))
            return i;
        MemoryPoolOverrideInfo* info = MemoryPoolInfoTable[i].OverrideInfo;
        if (info && !bStrICmp(info->Name, memory_pool_name))
            return i;
    }
    return -1;
}

int bMemoryCountAllocations(const char* debug_text, int pool_num)
{
    return MemoryPools[pool_num] ? MemoryPools[pool_num]->CountAllocations(debug_text) : 0;
}

int bMemoryGetAllocationNumber()
{
    return bMemoryAllocationNumber;
}

void bMemoryPrintAllocations(int pool_num, int from_allocation, int to_allocation)
{
    MemoryPools[pool_num]->PrintAllocations(from_allocation, to_allocation);
}

void bMemoryPrintAllocationsByAddress(int pool_num, int from_allocation, int to_allocation)
{
    if (MemoryPools[pool_num])
        MemoryPools[pool_num]->PrintAllocationsByAddress(from_allocation, to_allocation);
}

void* bMemoryFindAllocation(int pool_num, int allocation_num)
{
    if (!MemoryPools[pool_num])
        return 0;
    AllocationHeader* header = MemoryPools[pool_num]->FindAllocation(allocation_num);
    return header ? header + 1 : 0;
}

int bMemoryGetAllocations(int pool_num, void** allocations, int max_allocations)
{
    return MemoryPools[pool_num] ? MemoryPools[pool_num]->GetAllocations(allocations, max_allocations) : 0;
}

static inline EA::Allocator::IAllocator* InitialMemoryAllocator(bMemoryAllocator& allocator)
{
    return &allocator;
}
#pragma bss_seg(push, ".bss$BM4")
bMemoryAllocator TheMemoryAllocator;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM6")
EA::Allocator::IAllocator* gMemoryAllocator = InitialMemoryAllocator(TheMemoryAllocator);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM5")
bMemoryAllocator TheMemoryPersistentAllocator;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM7")
EA::Allocator::IAllocator* gMemoryPersistentAllocator = InitialMemoryAllocator(TheMemoryPersistentAllocator);
#pragma bss_seg(pop)

int bMemoryAllocator::AddRef()
{
    mRefcount = static_cast<int>(static_cast<unsigned int>(mRefcount) + 1u);
    return mRefcount;
}

int bMemoryAllocator::Release()
{
    int result = static_cast<int>(static_cast<unsigned int>(mRefcount) - 1u);
    mRefcount = result;
    if (result <= 0)
    {
        delete this;
        result = 0;
    }
    return result;
}

void* bMemoryAllocator::Alloc(unsigned int size)
{
    return bWareMalloc(static_cast<int>(size), 0, 0, 0);
}

void* bMemoryAllocator::Alloc(unsigned int size, const EA::TagValuePair& flags)
{
    unsigned int allocation_params = B_MEMORY_FROM_TOP;
    const EA::TagValuePair* p = &flags;
    while (p)
    {
        switch (p->mTag)
        {
        case 1:
            p = p->mNext;
            continue;
        case 2:
            allocation_params |= (p->mValue.mSize & B_MEMORY_ALIGNMENT_MASK) << 6;
            break;
        case 3:
            allocation_params |= (p->mValue.mSize & B_MEMORY_ALIGNMENT_MASK) << 17;
            break;
        case 4:
            allocation_params &= ~B_MEMORY_FROM_TOP_UINT;
            break;
        }
        p = p->mNext;
    }
    return bWareMalloc(static_cast<int>(size), 0, 0, static_cast<int>(allocation_params));
}

void bMemoryAllocator::Free(void* pBlock, unsigned int size)
{
    (void)size;
    bFree(pBlock);
}

void bMemoryCreatePersistentPool(int size)
{
    bMemoryPersistentPoolNumber = bGetFreeMemoryPoolNum();
    void* memory = bWareMalloc(size, 0, 0, 0);
    const int index = bMemoryPersistentPoolNumber;
    MemoryPoolInfo* info = &MemoryPoolInfoTable[index];
    info->TopMeansLargerAddress = false;
    info->OverflowPoolNumber = -1;
    MemoryPools[index] = reinterpret_cast<MemoryPool*>(MemoryPoolMem[index]);
    ::new (MemoryPools[index]) MemoryPool;
    MemoryPools[index]->Init(memory, size, "Persistent Pool");
    TheMemoryPersistentAllocator.PoolNumber = bMemoryPersistentPoolNumber;
}

FreeBlock* FreeBlock::GetTop()
{
    return reinterpret_cast<FreeBlock*>(reinterpret_cast<unsigned char*>(this) + Size);
}

void* AllocationHeader::GetBottomAddress()
{
    return reinterpret_cast<unsigned char*>(this) - FrontPadding;
}

void* AllocationHeader::GetAllocAddress()
{
    return this + 1;
}

const char* AllocationHeader::GetDebugText()
{
    return "";
}

const char* MemoryPool::GetName()
{
    return pDebugName;
}

bool MemoryPool::IsInPool(int address)
{
    return address >= InitialAddress && address < static_cast<int>(static_cast<unsigned int>(InitialAddress) + static_cast<unsigned int>(InitialSize));
}

int MemoryPool::GetPoolSize()
{
    return PoolSize;
}

bool MemoryPool::IsEmpty()
{
    return NumAllocations == 0;
}

bool MemoryPool::SetDebugFill(bool enabled)
{
    const bool previous = DebugFillEnabled;
    DebugFillEnabled = enabled;
    return previous;
}

bool MemoryPool::SetDebugTracing(bool enabled)
{
    const bool previous = DebugTracingEnabled;
    DebugTracingEnabled = enabled;
    return previous;
}

void MemoryPool::PcGetInitialMemory(int& address, int& size)
{
    address = InitialAddress;
    size = InitialSize;
}

void MemoryPool::AddAllocationHeader(AllocationHeader* allocation)
{
    AllocationHeaderList.AddTail(allocation);
}

void MemoryPool::RemoveAllocationHeader(AllocationHeader* allocation)
{
    allocation->Remove();
}

bool PcGetMainMemoryPoolInitialRegion(int& address, int& size)
{
    if (MemoryInitialized)
    {
        MemoryPool* pool = MemoryPools[0];
        if (pool)
        {
            address = pool->InitialAddress;
            size = pool->InitialSize;
            return true;
        }
    }
    return false;
}

int PcIsMainMemoryPoolEmpty()
{
    if (MemoryInitialized && MemoryPools[0]->NumAllocations != 0) return 0;
    return 1;
}

void PcCloseMainMemoryPool()
{
    if (MemoryInitialized)
    {
        MemoryPools[0]->Close();
        MemoryPools[0] = 0;
        MemoryInitialized = 0;
    }
}

int PcGetAllocationAlignment(unsigned int allocationParams)
{
    const unsigned int alignment = (static_cast<int>(allocationParams) >> 6) & B_MEMORY_ALIGNMENT_MASK;
    return alignment ? static_cast<int>(alignment) : 16;
}

int PcGetAllocationOffset(unsigned int allocationParams)
{
    return (static_cast<int>(allocationParams) >> 17) & B_MEMORY_ALIGNMENT_MASK;
}

int PcGetAllocationPool(unsigned int allocationParams)
{
    return static_cast<int>(allocationParams & 15u);
}

void __stdcall PcFillMemoryWithText(void* destination, int size, const char* text)
{
    if (!text) text = "NULL";
    unsigned int textIndex = 0;
    if (size <= 0) return;
    unsigned char* output = static_cast<unsigned char*>(destination) + 2;
    unsigned int groups = (static_cast<unsigned int>(size) - 1u) / 4u + 1u;
    do
    {
        const unsigned char first = static_cast<unsigned char>(text[textIndex++]);
        if (!first) textIndex = 0;
        const unsigned char second = static_cast<unsigned char>(text[textIndex++]);
        if (!second) textIndex = 0;
        const unsigned char third = static_cast<unsigned char>(text[textIndex++]);
        if (!third) textIndex = 0;
        output[0] = third;
        unsigned char check = static_cast<unsigned char>(third + second + first);
        output[-2] = first;
        output[-1] = second;
        output[1] = check;
        output += 4;
    } while (--groups);
}
