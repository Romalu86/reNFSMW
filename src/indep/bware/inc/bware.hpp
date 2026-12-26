#pragma once
#include "../../src/Identifiers/AsciiCodes.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

#include <cstddef>
#include <cstring>
#include <cstdlib>
#include <new>

inline void* operator new(std::size_t size, const char* sourceFile, int sourceLine)
{ return new char[size]; }
inline void* operator new[](std::size_t size, const char* sourceFile, int sourceLine)
{ return new char[size]; }
inline void operator delete(void* ptr, const char* sourceFile, int sourceLine) noexcept
{ std::free(ptr); }
inline void operator delete[](void* ptr, const char* sourceFile, int sourceLine) noexcept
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

inline char bUpperAsciiByte(char c)
{
    if (static_cast<signed char>(c) >= 'a' && static_cast<signed char>(c) <= 'z')
        c = static_cast<char>(c & ASCII_UPPERCASE_MASK);
    return c;
}

inline char bLowerAsciiByte(char c)
{
    if (static_cast<signed char>(c) >= 'A' && static_cast<signed char>(c) <= 'Z')
        c = static_cast<char>(c | ASCII_LOWERCASE_BIT);
    return c;
}

inline int bIsAsciiDigit(char c)
{
    return static_cast<signed char>(c) >= '0' && static_cast<signed char>(c) <= '9';
}

class bHash32
{
public:
    bHash32() : mCRC(0) {}
    bHash32(const char* text);
    bHash32(const bHash32& other) : mCRC(other.mCRC) {}
    bHash32(unsigned int value) : mCRC(value) {}

    bHash32& operator=(const bHash32& other)
    {
        mCRC = other.mCRC;
        return *this;
    }

    bHash32& operator=(const char* other);
    bool operator<(const bHash32& other) const;
    unsigned int GetValue() const { return mCRC; }
    void SetValue(unsigned int value);
private:
    unsigned int mCRC;
};

void* bWareMalloc(int size, const char* debugName, int debugLine, int allocationParams);
void* bMalloc(int size, int allocationParams);
void* bMalloc(int size, const char* debugName, int debugLine, int allocationParams);
void bFree(void* memory);

struct MemoryPoolOverrideInfo
{
    const char* Name;
    void* Pool;
    int Address;
    int Size;
    void* (*Malloc)(void*, int, const char*, int, int);
    void (*Free)(void*, void*);
    int (*GetAmountFree)(void*);
    int (*GetLargestFreeBlock)(void*);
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

bool PcGetMainMemoryPoolInitialRegion(int& address, int& size);
int PcIsMainMemoryPoolEmpty();
void PcCloseMainMemoryPool();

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

inline void bMemZero(void* dest, unsigned int size)
{
    std::memset(dest, 0, size);
}

void bWareInit();

class bMutex
{
    int MutexMemory[8];
public:
    bool Create();
    void Destroy();
    void Lock();
    void Unlock();
};

void* PcAllocateWithFlags(std::size_t size,unsigned int flags);

int PcGetAllocationAlignment(unsigned int allocationParams);
int PcGetAllocationOffset(unsigned int allocationParams);
int PcGetAllocationPool(unsigned int allocationParams);

bool IsMemoryAddressSelected(const void* memory);
void BuildCodeineStringPackets(int channel, const char* text);
int ClearSystemQueryOutput(char* output);

inline void bMutex::Lock()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Lock();
}

inline void bMutex::Unlock()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Unlock();
}
