#pragma once
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

#include <cstddef>
#include <cstring>
#include <cstdlib>
#include <new>

// Retail allocation discards source diagnostics and allocates an untyped byte
// array. Keep the matching construction-failure cleanup in the same scope.
inline void* operator new(std::size_t size, const char*, int)
{ return new char[size]; }
inline void* operator new[](std::size_t size, const char*, int)
{ return new char[size]; }
inline void operator delete(void* ptr, const char*, int) noexcept
{ std::free(ptr); }
inline void operator delete[](void* ptr, const char*, int) noexcept
{ std::free(ptr); }

unsigned int bStringHashUpper(const char* text);
unsigned int bStringHash(const char* text);
unsigned int bStringHash(const char* text, int seed);
int bStrLen(const char* text);
char* bStrCpy(char* destination, const char* source);
char* bStrNCpy(char* destination, const char* source, int count);
char* bSafeStrCpy(char* destination, const char* source, int count);
int bStrCmp(const char* first, const char* second);
int bStrNCmp(const char* first, const char* second, int count);
int bStrICmp(const char* first, const char* second);
int bStrNICmp(const char* first, const char* second, int count);
char* bStrCat(char* destination, const char* first, const char* second);
const char* bStrChr(const char* text, int character);
void bToUpper(char* text);
long bStrToLong(const char* text);
float bStrToFloat(const char* text);
int bStrLen(const unsigned short* text);
unsigned short* bStrCpy(unsigned short* destination, const unsigned short* source);
unsigned short* bStrCpy(unsigned short* destination, const char* source);
unsigned short* bStrNCpy(unsigned short* destination, const unsigned short* source, int count);
unsigned short* bStrNCpy(unsigned short* destination, const char* source, int count);
int bStrCmp(const unsigned short* first, const unsigned short* second);
int bStrNCmp(const unsigned short* first, const unsigned short* second, int count);
const char* bStrStr(const char* text, const char* substring);
const char* bStrIStr(const char* text, const char* substring);
unsigned short* bStrCat(unsigned short* destination, const unsigned short* first, const unsigned short* second);
int bMatchNameWithWildcard(const char* pattern, const char* name);
unsigned int bCalculateCrc32(const void* data, int length, unsigned int crc);

// Original inline scopes in bware.hpp, lines 772, 773 and 775. These
// descriptive function spellings are provisional. PC tests signed bytes.
inline char bUpperAsciiByte(char c)
{
    if (static_cast<signed char>(c) >= 'a' && static_cast<signed char>(c) <= 'z')
        c = static_cast<char>(c & 0x5F);
    return c;
}

inline char bLowerAsciiByte(char c)
{
    if (static_cast<signed char>(c) >= 'A' && static_cast<signed char>(c) <= 'Z')
        c = static_cast<char>(c | 0x20);
    return c;
}

inline int bIsAsciiDigit(char c)
{
    return static_cast<signed char>(c) >= '0' && static_cast<signed char>(c) <= '9';
}

// Original bware.hpp:796, 798, 799, 802 and 806. The PC hash payload is
// one unsigned word; construction from an integer preserves all its bits.
class bHash32
{
public:
    bHash32() : mCRC(0) {}
    bHash32(const char*);
    bHash32(const bHash32& other) : mCRC(other.mCRC) {}
    bHash32(unsigned int value) : mCRC(value) {}

    bHash32& operator=(const bHash32& other)
    {
        mCRC = other.mCRC;
        return *this;
    }

    bHash32& operator=(const char*);
    bool operator<(const bHash32&) const;
    unsigned int GetValue() const { return mCRC; }
    void SetValue(unsigned int);
private:
    unsigned int mCRC;
};

// Original allocator dependencies; PC bodies are recovered in bMemory.cpp.
void* bWareMalloc(int size, const char* debugName, int debugLine, int allocationParams);
void* bMalloc(int size, int allocationParams);
void* bMalloc(int size, const char* debugName, int debugLine, int allocationParams);
void bFree(void* memory);

// Original public memory API. The PC override record contains a leading name
// pointer absent from the PS2 type record; offsets below are independently x86.
struct MemoryPoolOverrideInfo
{
    const char* Name; // PC +00; inferred field name
    void* Pool; // +04
    int Address; // +08
    int Size; // +0C
    void* (*Malloc)(void*, int, const char*, int, int); // +10
    void (*Free)(void*, void*); // +14
    int (*GetAmountFree)(void*); // +18
    int (*GetLargestFreeBlock)(void*); // +1C
};

int bGetFreeMemoryPoolNum();
void bReserveMemoryPool(int poolNumber);
void bSetMemoryPoolOverrideInfo(int poolNumber, MemoryPoolOverrideInfo* info);
void bInitMemoryPool(int poolNumber, void* memory, int size, const char* name);
void bCloseMemoryPool(int poolNumber);
bool bSetMemoryPoolDebugFill(int poolNumber, bool enabled);
void bAddToMemoryPool(int poolNumber, void* memory, int size);
void bRemoveFromMemoryPool(int poolNumber, void* memory, int size);
bool bSetMemoryPoolDebugTracing(int poolNumber, bool enabled);
void bSetMemoryPoolTopDirection(int poolNumber, bool topMeansLargerAddress);
void bMemorySetOverflowPoolNumber(int poolNumber, int overflowPoolNumber);
void bMemoryInit();
int bGetMallocSize(const void* memory);
int bGetMallocPool(void* memory);
int bGetMallocNumber(void* memory);
const char* bGetMallocName(void* memory);
int bCountFreeMemory(int poolNumber);
int bGetPoolSize(int poolNumber);
int bLargestMalloc(int allocationParams);
void bVerifyPoolIntegrity(int poolNumber);
const char* bGetMemoryPoolName(int poolNumber);
int bGetMemoryPoolNum(const char* name);
int bMemoryCountAllocations(const char* pattern, int poolNumber);
int bMemoryGetAllocationNumber();
void bMemoryPrintAllocations(int poolNumber, int firstNumber, int lastNumber);
void bMemoryPrintAllocationsByAddress(int poolNumber, int firstNumber, int lastNumber);
void* bMemoryFindAllocation(int poolNumber, int allocationNumber);
int bMemoryGetAllocations(int poolNumber, void** allocations, int maxAllocations);
void bMemoryCreatePersistentPool(int size);

// R26 complete native main-pool boundaries; original names remain provisional.
bool PcGetMainMemoryPoolInitialRegion(int& address, int& size);
int PcIsMainMemoryPoolEmpty();
void PcCloseMainMemoryPool();

// Original dependency, defined in bPrintf.cpp when that body is recovered.
int bReleasePrintf(const char* format, ...);

void bInitSharedStringPool(int size);
void bCloseSharedStringPool();
const char* bAllocateSharedString(const char* text);
void bFreeSharedString(const char* text);
void bDumpSharedStrings();
int bGetSharedStringIndex(const char* text);
const char* bGetSharedString(int index);

extern int EnableReleasePrintf;
void bSetUserPutStringFunction(bool (*function)(int, const char*));
bool HandleUserPutString(int channel, const char* text);
void bReleasePutString(char channel, const char* text);
void bBreak();
int bIsValidPointer(void* pointer, int alignment);
int bLaunchWindows(const char* commandLine);
void bInitTicker(float maximumDifference);
// Name preserved in the PS2 testhook ASSERT at NFS.ELF file offset 0x470938.
// PC 0045CE40 is the QPC caller; its original definition owner is unresolved.
// R25 complete PC body in bDebug.cpp; original definition owner remains provisional.
unsigned int bGetTicker();
float bGetTickerDifference(unsigned int start);
float bGetTickerDifference(unsigned int start, unsigned int end);
int bGetFixTickerDifference(unsigned int start, unsigned int end);
int bHasTickerExpired(unsigned int start, float milliseconds);

void bPrintfSetLocaleInfo(char decimal, char grouping, char groupLength);
void bFlushBufferedPutChar();
void bBufferedPutChar(char character);
int bVPrintf(const char* format, char* arguments);
int bVPrintf(char channel, const char* format, char* arguments);
int bSPrintf(char* destination, const char* format, ...);
int bSNPrintf(char* destination, int count, const char* format, ...);
int bVSPrintf(char* destination, const char* format, char* arguments);
int bVSNPrintf(char* destination, int count, const char* format, char* arguments);
extern "C" void bMemCpy(void* destination, const void* source, unsigned int size);
extern "C" void bMemSet(void* destination, unsigned char pattern, unsigned int size);

// Original bware.hpp line 427 and parameter names; native zero fill in FastMem::Alloc.
inline void bMemZero(void* dest, unsigned int size)
{
    std::memset(dest, 0, size);
}

void bWareInit();

// Original named bMutex storage declaration (PS2 raw type bMutex:Tt67).
// PC wrappers use the original buffer as a RealCore Mutex receiver. No new
// PC object allocation/sizeof claim is made by this partial platform binding.
class bMutex
{
    int MutexMemory[8];
public:
    bool Create(); // PC returns AL=1; original PS2 declaration returned void.
    void Destroy();
    void Lock();
    void Unlock();
};

// R25 provisional standalone PC652AF0 allocation boundary; flags are unused.
void* PcAllocateWithFlags(std::size_t size,unsigned int flags);

// R26 complete native allocation-parameter decoders; provisional spellings.
int PcGetAllocationAlignment(unsigned int allocationParams);
int PcGetAllocationOffset(unsigned int allocationParams);
int PcGetAllocationPool(unsigned int allocationParams);

// PC-only native boundaries; descriptive names have a separate uncertainty record.
bool IsMemoryAddressSelected(const void* memory);
void BuildCodeineStringPackets(int channel, const char* text);
int ClearSystemQueryOutput(char* output);

// PC0045D000..0045D005.
inline void bMutex::Lock()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Lock();
}

// PC0045D010..0045D015.
inline void bMutex::Unlock()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Unlock();
}
