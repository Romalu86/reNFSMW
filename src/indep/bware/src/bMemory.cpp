#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
// Source owner: indep/bware/src/bMemory.cpp, direct PS2 procedure/N_SOL records.
// Bodies and every layout below derive from PC speed.exe. C++ candidates only;
// modern MSVC compilation and byte matching have not yet been performed.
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
    // Original own bMemory.cpp line201. The PC release printers use0 for
    // every allocation number; no debug-header storage is read or introduced.
    int GetAllocationNumber() { return 0; }
};

// PC-only node. Name and field names inferred from accesses; no added methods.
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
    const char* pDebugName;                         // +00
    bTList<FreeBlock> FreeBlockList;                 // +04
    bTList<AllocationHeader> AllocationHeaderList;   // +0C
    bList BorrowedMemoryBlockList;                  // +14, inferred field name
    int InitialAddress;                            // +1C
    int InitialSize;                               // +20
    int NumAllocations;                            // +24
    int TotalNumAllocations;                       // +28
    int PoolSize;                                  // +2C
    int AmountAllocated;                           // +30
    int MostAmountAllocated;                       // +34
    int AmountFree;                                // +38
    int LeastAmountFree;                           // +3C
    bool DebugFillEnabled;                         // +40
    bool DebugTracingEnabled;                      // +41
    bMutex Mutex;

    void Init(void* memory, int size, const char* name);
    void Close();
    void AddMemory(void* memory, int size);
    void RemoveMemory(void* memory, int size);
    // PC has a third debug-text parameter (RET 12). PS2 supplies name/owner only.
    void FreeMemory(void* memory, int size, const char* debugText);
    void AddFreeMemory(void* memory, int size, const char* debugText);
    void* AllocateMemory(int size, int alignment, int offset, int fromTop,
                         int bestFit, int* allocatedSize);
    int GetAmountFree();
    int GetLargestFreeBlock();
    void VerifyPoolIntegrity(bool checkFreeMemory);
    int CountAllocations(const char* pattern);
    void PrintAllocationsByAddress(int firstNumber, int lastNumber);
    void PrintAllocations(int firstNumber, int lastNumber);
    AllocationHeader* FindAllocation(int allocationNumber);
    int GetAllocations(void** allocations, int maxAllocations);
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

static_assert(sizeof(void*) == 4, "Original PC ABI is Win32");
static_assert(sizeof(FreeBlock) == 0x10, "PC free block size");
static_assert(sizeof(AllocationHeader) == 0x14, "PC allocation header size");
static_assert(sizeof(MemoryPool) == 0x64, "PC pool stride");
static_assert(sizeof(bMutex) == 32, "PC pool mutex size");
static_assert(offsetof(MemoryPool, Mutex) == 0x44, "PC pool mutex address");
static_assert(sizeof(BorrowedMemoryBlock) == 16, "PC borrowed block descriptor size");
static_assert(sizeof(MemoryPoolInfo) == 12, "PC pool information stride");
static_assert(sizeof(MemoryPoolOverrideInfo) == 32, "PC override record stride");

#pragma bss_seg(push, ".bss$M01")
int bMemoryAutomaticVerifyPoolIntegrity; // PC 0090E660
#pragma bss_seg(pop)
// PC-only filter storage. These descriptive names are recorded as provisional.
#pragma bss_seg(push, ".bss$670")
int MemoryAddressFilterBypass; // PC 0090E664
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$671")
unsigned int MemoryAddressFilterBegin; // PC 0090E668
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$672")
unsigned int MemoryAddressFilterEnd; // PC 0090E66C
#pragma bss_seg(pop)
int EnableCleanupBorrowedMemoryBlock = 1; // PC 008ED3A8
int BorrowMemoryBlockMinSize = 0x19000; // PC 008ED3AC
#pragma bss_seg(push, ".bss$MRF")
int bMemoryRandomFillPattern; // PC 0090E670
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM1")
int bMemoryTracing; // PC 0090E674
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$X70")
int bMemoryBreakOnAllocationNumber = -1;
#pragma data_seg(pop) // PC 008ED3B4
#pragma bss_seg(push, ".bss$673")
int bMemoryAllocationNumber; // PC 0090E678
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$M02")
const char* pTraceDebugText; // PC 0090E680
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$M02")
int TraceDebugLine; // PC 0090E684
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$674")
int MemoryInitialized; // PC 0090E688
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$663")
MemoryPoolInfo MemoryPoolInfoTable[16]; // PC 0090DE48
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM2")
MemoryPool* MemoryPools[16]; // PC 0090DF10
#pragma bss_seg(pop)
// Pools are constructed on demand. Closing one releases borrowed blocks,
// without running an owning list destructor over the caller's storage.
#pragma bss_seg(push, ".bss$A26")
__declspec(align(4)) unsigned char MemoryPoolMem[16][sizeof(MemoryPool)]; // PC 0090DFF0
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$Y97")
int bMemoryPersistentPoolNumber = -1; // PC 008ED3C0
#pragma data_seg(pop)
// PC-only data names inferred; exact addresses and references are in evidence.
#pragma bss_seg(push, ".bss$BM3")
static bool FreeMemoryCorruptionReported; // PC 00911008
#pragma bss_seg(pop)
extern unsigned int bTickerShift; // PC 0090E63C, definition in bDebug.cpp

// PC 00460780..004607A3. The interval is unsigned and excludes its upper bound.
bool IsMemoryAddressSelected(const void* memory)
{
    if (MemoryAddressFilterBypass)
        return true;
    const unsigned int address = reinterpret_cast<unsigned int>(memory);
    if (address >= MemoryAddressFilterBegin && address < MemoryAddressFilterEnd) return true;
    return false;
}

// PC 00460870..00460874. BorrowedMemoryBlock and this name are provisional.
void* BorrowedMemoryBlock::GetAddress()
{
    return Address;
}

// PC 00460880..00460884.
int BorrowedMemoryBlock::GetSize()
{
    return Size;
}

// PC 004607C0..004607DD. PS2 GetAlignmentAdjustTop__Fiii.
int GetAlignmentAdjustTop(int address, int alignment, int alignment_offset)
{
    unsigned int sum = static_cast<unsigned int>(address) + static_cast<unsigned int>(alignment_offset);
    int masked = static_cast<int>(sum & (static_cast<unsigned int>(alignment) - 1));
    int difference = static_cast<int>(static_cast<unsigned int>(alignment) - static_cast<unsigned int>(masked));
    return difference % alignment;
}

// PC 004607E0..004607F8. PS2 GetAlignmentAdjustBottom__Fiii.
int GetAlignmentAdjustBottom(int address, int alignment, int alignment_offset)
{
    unsigned int sum = static_cast<unsigned int>(address) + static_cast<unsigned int>(alignment_offset);
    int masked = static_cast<int>(sum & (static_cast<unsigned int>(alignment) - 1));
    return masked % alignment;
}

// PC 00464D80..00464E02. PS2 Init__10MemoryPoolPviPCc.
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

// PC 00464E10..00464E5F. PS2 Close__10MemoryPool.
#pragma inline_depth(1)
void MemoryPool::Close()
{
    if (NumAllocations > 0)
    {
        PrintAllocationsByAddress(0, 0x7FFFFFFF);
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

// PC 00464830..00464847. PS2 AddMemory__10MemoryPoolPvi.
void MemoryPool::AddMemory(void* p, int size)
{
    PoolSize += size;
    AddFreeMemory(p, size, pDebugName);
}

// PC 004644A0..00464509. PS2 RemoveMemory__10MemoryPoolPvi.
void MemoryPool::RemoveMemory(void* p, int size)
{
    Mutex.Lock();
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
    {
        if (node != p)
            continue;
        if (!node || static_cast<FreeBlock*>(node)->Size != size)
            break;
        bNode* next = node->Next;
        bNode* previous = node->Prev;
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

// PC 00464850..0046489A. PS2 FreeMemory__10MemoryPoolPvi.
void MemoryPool::FreeMemory(void* memory, int size, const char* debugText)
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    AddFreeMemory(memory, size, debugText);
    AmountAllocated -= size;
    AmountFree = PoolSize - AmountAllocated;
    --NumAllocations;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
}

// PC 00464510..00464685. PS2 AddFreeMemory__10MemoryPoolPvi.
#pragma optimize("s", on)
void MemoryPool::AddFreeMemory(void* memory, int size, const char* debugText)
{
    (void)debugText; // The PC release body receives but never reads this argument.
    if (!size)
        return;
    Mutex.Lock();
    FreeBlock* block = ::new (memory) FreeBlock;
    block->Size = size;
    block->MagicNumber = 0x44443333;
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
        unsigned char fill = 0xEE;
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
        for (bNode* node = borrowedHead->Next; node != borrowedHead; node = node->Next)
        {
            BorrowedMemoryBlock* borrowed = static_cast<BorrowedMemoryBlock*>(node);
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

// R26 full PC 00463D80..00463D9C.
BorrowedMemoryBlock::BorrowedMemoryBlock(int size)
{
    Size = size;
    Address = std::malloc(static_cast<std::size_t>(size));
}

// R26 full PC 00463DA0..00463DAB.
BorrowedMemoryBlock::~BorrowedMemoryBlock()
{
    std::free(Address);
}

// PC 00464E60..00465101. PS2 AllocateMemory__10MemoryPooliiiiiPi.
void* MemoryPool::AllocateMemory(int size, int alignment, int offset, int fromTop, int bestFit, int* allocatedSize)
{
    for (;;)
    {
        reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
        size = static_cast<int>((static_cast<unsigned int>(size) + 3u) & ~3u);
        if (size < 16)
            size = 16;
        FreeBlock* selected = 0;
        int selectedAdjustment = 0;
        int smallestRemainder = 0x7FFFFFFF;
        if (fromTop)
        {
            for (bNode* node = FreeBlockList.HeadNode.Next; node != &FreeBlockList.HeadNode; node = node->Next)
            {
                FreeBlock* block = static_cast<FreeBlock*>(node);
                int adjustment = GetAlignmentAdjustTop(reinterpret_cast<int>(block), alignment, offset);
                int remaining = block->Size - adjustment - size;
                if ((remaining == 0 || remaining >= 16) && remaining < smallestRemainder)
                {
                    selected = block;
                    smallestRemainder = remaining;
                    selectedAdjustment = adjustment;
                    if (!bestFit)
                        break;
                }
            }
        }
        else
        {
            for (bNode* node = FreeBlockList.HeadNode.Prev; node != &FreeBlockList.HeadNode; node = node->Prev)
            {
                FreeBlock* block = static_cast<FreeBlock*>(node);
                int adjustment = GetAlignmentAdjustBottom(static_cast<int>(reinterpret_cast<unsigned int>(block) + block->Size - size), alignment, offset);
                int remaining = block->Size - adjustment - size;
                if ((remaining == 0 || remaining >= 16) && remaining < smallestRemainder)
                {
                    selected = block;
                    smallestRemainder = remaining;
                    selectedAdjustment = adjustment;
                    if (!bestFit)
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
            // The PC reads borrowed->Address even after a null node allocation.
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
        if (!fromTop)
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
                split->MagicNumber = 0x44443333;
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
                std::memset(result, 0xAA, static_cast<unsigned int>(size));
        }
        ++NumAllocations;
        ++TotalNumAllocations;
        AmountAllocated += size;
        if (AmountAllocated > MostAmountAllocated)
            MostAmountAllocated = AmountAllocated;
        AmountFree = PoolSize - AmountAllocated;
        LeastAmountFree = PoolSize - MostAmountAllocated;
        reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
        *allocatedSize = size;
        return result;
    }
}

// PC 00463E10..00463E47. PS2 GetAmountFree__10MemoryPool.
int MemoryPool::GetAmountFree()
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    int freeMemory = 0;
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
        freeMemory += static_cast<FreeBlock*>(node)->Size;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
    return freeMemory;
}

// PC 00463E50..00463E8B. PS2 GetLargestFreeBlock__10MemoryPool.
int MemoryPool::GetLargestFreeBlock()
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    int largest = 0;
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
        if (static_cast<FreeBlock*>(node)->Size > largest)
            largest = static_cast<FreeBlock*>(node)->Size;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
    return largest;
}

// PC 00465110..00465239. PS2 VerifyPoolIntegrity__10MemoryPoolb.
void MemoryPool::VerifyPoolIntegrity(bool verify_free_pattern)
{
    Mutex.Lock();
    bNode* head = &FreeBlockList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
    {
        if (IsBadReadPtr(node, 1))
            goto damagedFreeBlock;
        if (IsBadReadPtr(node->GetNext(), 1))
            goto damagedFreeBlock;
        if (IsBadReadPtr(node->GetPrev(), 1))
            goto damagedFreeBlock;
        if (static_cast<FreeBlock*>(node)->MagicNumber != 0x44443333)
            goto damagedFreeBlock;
        if (FreeMemoryCorruptionReported)
            break;
        if (verify_free_pattern && DebugFillEnabled && !bMemoryRandomFillPattern)
        {
            unsigned int* cursor = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(node) + sizeof(FreeBlock));
            unsigned int* end = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(node) + static_cast<FreeBlock*>(node)->Size);
            while (cursor != end)
            {
                if (*cursor != 0xEEEEEEEE)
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
        if (static_cast<AllocationHeader*>(allocation)->MagicNumber != 0x22)
            goto damagedAllocation;
    }
    Mutex.Unlock();
    return;
damagedFill:
    FreeMemoryCorruptionReported = true;
damagedFreeBlock:
    __debugbreak();
    _ReadWriteBarrier();
    PrintAllocationsByAddress(0, 0x7FFFFFFF);
    Mutex.Unlock();
    return;
damagedAllocation:
    __debugbreak();
    Mutex.Unlock();
}

// PC 00463E90..00463EDE. PS2 CountAllocations__10MemoryPoolPCc.
int MemoryPool::CountAllocations(const char* pattern)
{
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Lock();
    int total = 0;
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
        if (bMatchNameWithWildcard(pattern, static_cast<AllocationHeader*>(node)->GetDebugText()))
            total += static_cast<AllocationHeader*>(node)->Size;
    reinterpret_cast<RealSystem::Mutex*>(&Mutex)->Unlock();
    return total;
}

// PC 00460930..00460949. PS2 CheckFlipMemoryByAddress__FP16AllocationHeaderT0.
int CheckFlipMemoryByAddress(AllocationHeader* first, AllocationHeader* second)
{
    unsigned int a = reinterpret_cast<unsigned int>(first) - first->FrontPadding;
    unsigned int b = reinterpret_cast<unsigned int>(second) - second->FrontPadding;
    return a <= b;
}

// PC 00460950..00460955. PS2 CheckFlipMemoryByAllocationNumber__FP16AllocationHeaderT0.
int CheckFlipMemoryByAllocationNumber(AllocationHeader* first, AllocationHeader* second)
{
    (void)first;
    (void)second;
    return 1; // Actual PC release body; allocation-number metadata was removed.
}

// PC 004648A0..0046495A. PS2 PrintAllocationsByAddress__10MemoryPoolii.
void MemoryPool::PrintAllocationsByAddress(int from_allocation, int to_allocation)
{
    AllocationHeaderList.Sort(reinterpret_cast<int (*)(bNode*, bNode*)>(CheckFlipMemoryByAddress));
    bReleasePrintf("\nMemoryPool: \"%s\"\n", pDebugName);
    bReleasePrintf("AllocationNumber Address      Size    Debug Text (& Line)\n");
    bReleasePrintf("=========================================================\n");
    AllocationHeader* previous = 0;
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
    {
        AllocationHeader* header = static_cast<AllocationHeader*>(node);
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

// PC 00464960..004649E6. PS2 PrintAllocations__10MemoryPoolii.
void MemoryPool::PrintAllocations(int from_allocation, int to_allocation)
{
    AllocationHeaderList.Sort(reinterpret_cast<int (*)(bNode*, bNode*)>(CheckFlipMemoryByAllocationNumber));
    bReleasePrintf("\nMemoryPool: \"%s\"\n", pDebugName);
    bReleasePrintf("AllocationNumber Address      Size    Debug Text (& Line)\n");
    bReleasePrintf("=========================================================\n");
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
    {
        AllocationHeader* header = static_cast<AllocationHeader*>(node);
        if (from_allocation <= header->GetAllocationNumber() && to_allocation > header->GetAllocationNumber())
        {
            bReleasePrintf("    %5d        0x%08x %7d   %s", header->GetAllocationNumber(),
                           reinterpret_cast<unsigned int>(header) - header->FrontPadding, header->Size, "");
            bReleasePrintf("\n");
        }
    }
}

// PC 00463EE0..00463EFE. PS2 FindAllocation__10MemoryPooli.
AllocationHeader* MemoryPool::FindAllocation(int allocation_num)
{
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
        if (!allocation_num)
            return static_cast<AllocationHeader*>(node);
    return 0;
}

// PC 00464690..004646C8. PS2 GetAllocations__10MemoryPoolPPvi.
int MemoryPool::GetAllocations(void** allocations, int max_allocations)
{
    AllocationHeaderList.Sort(reinterpret_cast<int (*)(bNode*, bNode*)>(CheckFlipMemoryByAddress));
    int count = 0;
    bNode* head = &AllocationHeaderList.HeadNode;
    for (bNode* node = head->Next; node != head; node = node->Next)
        if (count < max_allocations)
            allocations[count++] = static_cast<AllocationHeader*>(node) + 1;
    return count;
}

// PC 00463F00..00463F53. PS2 TraceNewPool__10MemoryPool.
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

// PC 00463F90..0046402C. PS2 TraceAllocateMemory__10MemoryPoolPvi.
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

// PC 00460A10..00460A3D. PS2 bGetFreeMemoryPoolNum__Fv.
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

// PC 00460A40..00460A4F. PS2 bReserveMemoryPool__Fi.
void bReserveMemoryPool(int pool_num)
{
    MemoryPoolInfoTable[pool_num].NumberReserved = true;
}

// PC 00460A50..00460A6C. PS2 bSetMemoryPoolOverrideInfo__FiP22MemoryPoolOverrideInfo.
void bSetMemoryPoolOverrideInfo(int pool_num, MemoryPoolOverrideInfo* override_info)
{ MemoryPoolInfo* info = &MemoryPoolInfoTable[pool_num]; info->OverrideInfo = override_info; info->OverflowPoolNumber = -1; }

// PC 00465240..0046527F. PS2 bInitMemoryPool__FiPviPCc.
void bInitMemoryPool(int pool_num, void* mem, int mem_size, const char* debug_name)
{
    MemoryPoolInfo* info=&MemoryPoolInfoTable[pool_num];
    info->TopMeansLargerAddress=false;
    info->OverflowPoolNumber=-1;
    MemoryPools[pool_num]=reinterpret_cast<MemoryPool*>(MemoryPoolMem[pool_num]);
    ::new (MemoryPools[pool_num]) MemoryPool;
    MemoryPools[pool_num]->Init(mem,mem_size,debug_name);
}

// PC 00465280..0046529D. PS2 bCloseMemoryPool__Fi.
void bCloseMemoryPool(int pool_num)
{
    MemoryPools[pool_num]->Close();
    MemoryPools[pool_num] = 0;
}

// PC 00460A70..00460A85. PS2 bSetMemoryPoolDebugFill__Fib.
bool bSetMemoryPoolDebugFill(int pool_num, bool on_off)
{
    bool previous = MemoryPools[pool_num]->DebugFillEnabled;
    MemoryPools[pool_num]->DebugFillEnabled = on_off;
    return previous;
}

// PC 00464A00..00464A20. PS2 bAddToMemoryPool__FiPvi.
void bAddToMemoryPool(int pool_num, void* mem, int mem_size)
{
    MemoryPool* pool = MemoryPools[pool_num];
    pool->PoolSize += mem_size;
    pool->AddFreeMemory(mem, mem_size, pool->pDebugName);
}

// PC 004646D0..004646EA. PS2 bRemoveFromMemoryPool__FiPvi.
void bRemoveFromMemoryPool(int pool_num, void* mem, int mem_size)
{
    MemoryPools[pool_num]->RemoveMemory(mem, mem_size);
}

// PC 00466140..0046618F. PS2 bSetMemoryPoolDebugTracing__Fib.
bool bSetMemoryPoolDebugTracing(int pool_num, bool on_off)
{
    if (!on_off)
    {
        void* temporaryAllocation = bWareMalloc(16, 0, 0, (pool_num & 15) | 0x40);
        bool previous = MemoryPools[pool_num]->DebugTracingEnabled;
        MemoryPools[pool_num]->DebugTracingEnabled = false;
        bFree(temporaryAllocation);
        return previous;
    }
    bool previous = MemoryPools[pool_num]->DebugTracingEnabled;
    MemoryPools[pool_num]->DebugTracingEnabled = on_off;
    return previous;
}

// PC 00460A90..00460AA2. PS2 bSetMemoryPoolTopDirection__Fib.
void bSetMemoryPoolTopDirection(int pool_num, bool top_means_larger_address)
{
    MemoryPoolInfoTable[pool_num].TopMeansLargerAddress = top_means_larger_address;
}

// PC 00460AB0..00460AC2. PS2 bMemorySetOverflowPoolNumber__Fii.
void bMemorySetOverflowPoolNumber(int pool_num, int overflow_pool_number)
{
    MemoryPoolInfoTable[pool_num].OverflowPoolNumber = overflow_pool_number;
}

// PC 004652A0..004652DD. PS2 bMemoryInit__Fv.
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

// PC 00465A70..00465A86. PS2 bMalloc__Fii.
void* bMalloc(int size, int allocation_params)
{
    return bWareMalloc(size, 0, 0, allocation_params);
}

// PC 004653D0..004655EE. PS2 bWareMalloc__FiPCcii.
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
        allocation_params ^= 0x40;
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
    int alignment = (allocation_params >> 6) & 0x1FFC;
    if (!alignment)
        alignment = 16;
    int alignment_offset = ((allocation_params >> 17) & 0x1FFC) + static_cast<int>(sizeof(AllocationHeader));
    int fromTop = allocation_params & 0x40;
    int bestFit = allocation_params & 0x80;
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
        header->MagicNumber = 0x22;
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
        MemoryPools[pool_num]->PrintAllocationsByAddress(0, 0x7FFFFFFF);
    __debugbreak();
    return 0;
}

// PC 004655F0..004657F6. PS2 bFree__FPv.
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
            // Pools 1..15 are searched in groups of five, in ascending order.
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
    if (header->MagicNumber != 0x22)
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

// PC 00460AF0..00460AFE. PS2 bGetMallocSize__FPCv.
int bGetMallocSize(const void* memory)
{
    return memory ? (static_cast<const AllocationHeader*>(memory) - 1)->RequestedSize : 0;
}

// PC 00460B00..00460B0F. PS2 bGetMallocPool__FPv.
int bGetMallocPool(void* memory)
{
    return memory ? (static_cast<AllocationHeader*>(memory) - 1)->PoolNum : 0;
}

// PC 00460B10..00460B12. PS2 bGetMallocNumber__FPv.
int bGetMallocNumber(void* ptr)
{
    (void)ptr;
    return 0; // Actual PC release body.
}

// PC 00460B20..00460B2D. PS2 bGetMallocName__FPv.
const char* bGetMallocName(void* ptr)
{
    return ptr ? "" : 0;
}

// PC 00464050..0046407E. PS2 bCountFreeMemory__Fi.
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

// PC 00460B30..00460B43. PS2 bGetPoolSize__Fi.
int bGetPoolSize(int pool)
{
    if (!MemoryPools[pool]) return 0;
    return MemoryPools[pool]->PoolSize;
}

// PC 00464080..004640E7. PS2 bLargestMalloc__Fi.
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
        return 0x06300000;
    freeSize = pool->GetLargestFreeBlock() - 0x5C;
    alignment = (allocation_params >> 6) & 0x1FFC;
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

// PC 00465310..00465326. PS2 bVerifyPoolIntegrity__Fi.
void bVerifyPoolIntegrity(int pool)
{
    if (MemoryPools[pool])
        MemoryPools[pool]->VerifyPoolIntegrity(true);
}

// PC 00460B50..00460B75. PS2 bGetMemoryPoolName__Fi.
const char* bGetMemoryPoolName(int pool_num)
{
    if (MemoryPools[pool_num])
        return MemoryPools[pool_num]->pDebugName;
    MemoryPoolOverrideInfo* info = MemoryPoolInfoTable[pool_num].OverrideInfo;
    return info ? info->Name : 0;
}

// PC 004640F0..00464146. PS2 bGetMemoryPoolNum__FPCc.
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

// PC 00464150..0046416C. PS2 bMemoryCountAllocations__FPCci.
int bMemoryCountAllocations(const char* debug_text, int pool_num)
{
    return MemoryPools[pool_num] ? MemoryPools[pool_num]->CountAllocations(debug_text) : 0;
}

// PC 00460B80..00460B85. PS2 bMemoryGetAllocationNumber__Fv.
int bMemoryGetAllocationNumber()
{
    return bMemoryAllocationNumber;
}

// PC 00464A30..00464A4A. PS2 bMemoryPrintAllocations__Fiii.
void bMemoryPrintAllocations(int pool_num, int from_allocation, int to_allocation)
{
    MemoryPools[pool_num]->PrintAllocations(from_allocation, to_allocation);
}

// PC 00464A50..00464A6E. PS2 bMemoryPrintAllocationsByAddress__Fiii.
void bMemoryPrintAllocationsByAddress(int pool_num, int from_allocation, int to_allocation)
{
    if (MemoryPools[pool_num])
        MemoryPools[pool_num]->PrintAllocationsByAddress(from_allocation, to_allocation);
}

// PC 00464170..004641A4. PS2 bMemoryFindAllocation__Fii.
void* bMemoryFindAllocation(int pool_num, int allocation_num)
{
    if (!MemoryPools[pool_num])
        return 0;
    AllocationHeader* header = MemoryPools[pool_num]->FindAllocation(allocation_num);
    return header ? header + 1 : 0;
}

// PC 004646F0..00464711. PS2 bMemoryGetAllocations__FiPPvi.
int bMemoryGetAllocations(int pool_num, void** allocations, int max_allocations)
{
    return MemoryPools[pool_num] ? MemoryPools[pool_num]->GetAllocations(allocations, max_allocations) : 0;
}


static_assert(sizeof(EA::TagValuePair) == 12, "PC linked-tag stride");
static_assert(sizeof(bMemoryAllocator) == 12, "PC allocator object size");

// The PC translation unit initializes these interface pointers dynamically,
// after constructing the corresponding typed allocator object.
static inline EA::Allocator::IAllocator* InitialMemoryAllocator(bMemoryAllocator& allocator)
{
    return &allocator;
}
#pragma bss_seg(push, ".bss$BM4")
bMemoryAllocator TheMemoryAllocator; // PC 00910EE8
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM6")
EA::Allocator::IAllocator* gMemoryAllocator = InitialMemoryAllocator(TheMemoryAllocator); // PC 00910EF4
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM5")
bMemoryAllocator TheMemoryPersistentAllocator; // PC 00910ED4
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BM7")
EA::Allocator::IAllocator* gMemoryPersistentAllocator = InitialMemoryAllocator(TheMemoryPersistentAllocator); // PC 00910ED0
#pragma bss_seg(pop)

// PC 00460B90..00460B97. PS2 AddRef__16bMemoryAllocator.
int bMemoryAllocator::AddRef()
{
    mRefcount = static_cast<int>(static_cast<unsigned int>(mRefcount) + 1u);
    return mRefcount;
}

// PC 00460BA0..00460BB4. PS2 Release__16bMemoryAllocator.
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

// PC 00465A90..00465AA5. PS2 Alloc__16bMemoryAllocatorUi.
void* bMemoryAllocator::Alloc(unsigned int size)
{
    return bWareMalloc(static_cast<int>(size), 0, 0, 0);
}

// PC 00466190..004661ED. PS2 Alloc__16bMemoryAllocatorUiRCQ22EA12TagValuePair.
void* bMemoryAllocator::Alloc(unsigned int size, const EA::TagValuePair& flags)
{
    unsigned int allocation_params = 0x40;
    const EA::TagValuePair* p = &flags;
    while (p)
    {
        switch (p->mTag)
        {
        case 1:
            p = p->mNext;
            continue;
        case 2:
            allocation_params |= (p->mValue.mSize & 0x1FFC) << 6;
            break;
        case 3:
            allocation_params |= (p->mValue.mSize & 0x1FFC) << 17;
            break;
        case 4:
            allocation_params &= ~0x40u;
            break;
        }
        p = p->mNext;
    }
    return bWareMalloc(static_cast<int>(size), 0, 0, static_cast<int>(allocation_params));
}

// PC 00465800..0046580D. PS2 Free__16bMemoryAllocatorPvUi.
void bMemoryAllocator::Free(void* pBlock, unsigned int size)
{
    (void)size;
    bFree(pBlock);
}

// PC 00466200..00466264. PS2 bMemoryCreatePersistentPool__Fi.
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

// R26 complete native body 004607B0..004607B6.
FreeBlock* FreeBlock::GetTop()
{
    return reinterpret_cast<FreeBlock*>(reinterpret_cast<unsigned char*>(this) + Size);
}

// R26 complete native body 00460800..00460809.
void* AllocationHeader::GetBottomAddress()
{
    return reinterpret_cast<unsigned char*>(this) - FrontPadding;
}

// R26 complete native body 00460810..00460814.
void* AllocationHeader::GetAllocAddress()
{
    return this + 1;
}

// Native release implementation 00460820..00460826 returns the shared empty text.
const char* AllocationHeader::GetDebugText()
{
    return "";
}

// R26 complete native body 00460890..00460893.
const char* MemoryPool::GetName()
{
    return pDebugName;
}

// R26 complete native body 004608A0..004608C1.
bool MemoryPool::IsInPool(int address)
{
    return address >= InitialAddress && address < static_cast<int>(static_cast<unsigned int>(InitialAddress) + static_cast<unsigned int>(InitialSize));
}

// R26 complete native body 004608D0..004608D4.
int MemoryPool::GetPoolSize()
{
    return PoolSize;
}

// R26 complete native body 004608E0..004608EB.
bool MemoryPool::IsEmpty()
{
    return NumAllocations == 0;
}

// R26 complete native body 004608F0..004608FD.
bool MemoryPool::SetDebugFill(bool enabled)
{
    const bool previous = DebugFillEnabled;
    DebugFillEnabled = enabled;
    return previous;
}

// R26 complete native body 00460900..0046090D.
bool MemoryPool::SetDebugTracing(bool enabled)
{
    const bool previous = DebugTracingEnabled;
    DebugTracingEnabled = enabled;
    return previous;
}

// R26 complete native body 00460910..00460925.
void MemoryPool::PcGetInitialMemory(int& address, int& size)
{
    address = InitialAddress;
    size = InitialSize;
}

// R26 complete native body 00463DB0..00463DC7.
void MemoryPool::AddAllocationHeader(AllocationHeader* allocation)
{
    AllocationHeaderList.AddTail(allocation);
}

// R26 complete native body 00463DD0..00463DE1.
void MemoryPool::RemoveAllocationHeader(AllocationHeader* allocation)
{
    allocation->Remove();
}

// R26 complete native body 004609E0..00460A0A.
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

// R26 complete native body 00460AD0..00460AEE.
int PcIsMainMemoryPoolEmpty()
{
    if (MemoryInitialized && MemoryPools[0]->NumAllocations != 0) return 0;
    return 1;
}

// R26 complete native body 004652E0..00465309.
void PcCloseMainMemoryPool()
{
    if (MemoryInitialized)
    {
        MemoryPools[0]->Close();
        MemoryPools[0] = 0;
        MemoryInitialized = 0;
    }
}

// R26 full PC 0045C790..0045C7A4.
int PcGetAllocationAlignment(unsigned int allocationParams)
{
    const unsigned int alignment = (static_cast<int>(allocationParams) >> 6) & 0x1FFC;
    return alignment ? static_cast<int>(alignment) : 16;
}

// R26 full PC 0045C7B0..0045C7BD.
int PcGetAllocationOffset(unsigned int allocationParams)
{
    return (static_cast<int>(allocationParams) >> 17) & 0x1FFC;
}

// R26 full PC 0045C7C0..0045C7C8.
int PcGetAllocationPool(unsigned int allocationParams)
{
    return static_cast<int>(allocationParams & 15u);
}

// R26 native460960..4609C1. Three stack arguments, RET12; ECX input unused.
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

static_assert(__alignof(MemoryPool) == 4, "Preserve source alignment");
