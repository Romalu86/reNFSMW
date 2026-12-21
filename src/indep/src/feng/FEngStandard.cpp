#include "FEngStandard.h"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bMath.hpp"
#include <cstring>
#include <cmath>

#pragma data_seg(".data$040")
int FEngMemoryPoolNumber = -1;
#pragma data_seg()
#pragma bss_seg(".bss$257")
void* pFEngMemoryPoolMemory;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma data_seg(push, ".data$533")
int FEngMemoryPoolSize = 390000;
#pragma data_seg(pop)
int FEngMemoryPoolHighwaterWarning = 9999999;
int FEngMemoryPoolTracingEnabled = 0;

void InitFEngMemoryPool()
{
    if (FEngMemoryPoolNumber != 0)
    {
        FEngMemoryPoolNumber = bGetFreeMemoryPoolNum();
        if (!pFEngMemoryPoolMemory)
            pFEngMemoryPoolMemory = bMalloc(FEngMemoryPoolSize, 0);
        bInitMemoryPool(FEngMemoryPoolNumber, pFEngMemoryPoolMemory,
                        FEngMemoryPoolSize, "FEngMemoryPool");
        bSetMemoryPoolDebugTracing(FEngMemoryPoolNumber,
                                  FEngMemoryPoolTracingEnabled != 0);
    }
}
void CloseFEngMemoryPool()
{
    if (pFEngMemoryPoolMemory)
    {
        bCloseMemoryPool(FEngMemoryPoolNumber);
        bFree(pFEngMemoryPoolMemory);
        pFEngMemoryPoolMemory = 0;
    }
}
void* FEngMalloc(unsigned int size)
{
    int pool = 0;
    if (FEngMemoryPoolNumber != -1 &&
        bLargestMalloc(FEngMemoryPoolNumber) > static_cast<int>(size + 0x40))
        pool = FEngMemoryPoolNumber;
    return bMalloc(static_cast<int>(size), (pool & 15) | 0x400);
}
void FEngFree(void* memory) { bFree(memory); }
void FEngMemMove(void* destination, const void* source, int length)
{ std::memmove(destination, source, static_cast<unsigned int>(length)); }
void FEngStrCpy(char* destination, const char* source)
{ std::strcpy(destination, source); }
int FEngStrLen(const char* source)
{ return static_cast<int>(std::strlen(source)); }
int FEngStrCmp(const char* first, const char* second)
{
    while (*first == *second)
    {
        if (!*first) return 0;
        ++first;
        ++second;
    }
    return static_cast<unsigned char>(*first) < static_cast<unsigned char>(*second) ? -1 : 1;
}
int FEngStrICmp(const char* first, const char* second)
{ return bStrICmp(first, second); }
float FEngAbs(float value) { return std::fabs(value); }
float FEngSqrt(float value) { return std::sqrt(value); }
float FEngSin(float value) { return bSin(value); }
float FEngACos(float value)
{
    return static_cast<unsigned short>(0x4000 - bASin(value)) * 0.0000958738019107840955257415771484375f;
}
