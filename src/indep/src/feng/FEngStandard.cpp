#include "../Identifiers/InterfaceValues.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/MenuFlags.hpp"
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
        bLargestMalloc(FEngMemoryPoolNumber) > static_cast<int>(size + FENG_MALLOC_RESERVE_BYTES))
        pool = FEngMemoryPoolNumber;
    return bMalloc(static_cast<int>(size), (pool & 15) | B_MEMORY_ALIGN_16);
}
void FEngFree(void* pMemPtr) { bFree(pMemPtr); }
void FEngMemMove(void* destination, const void* source, int Len)
{ std::memmove(destination, source, static_cast<unsigned int>(Len)); }
void FEngStrCpy(char* destination, const char* source)
{ std::strcpy(destination, source); }
int FEngStrLen(const char* source)
{ return static_cast<int>(std::strlen(source)); }
int FEngStrCmp(const char* pStr1, const char* pStr2)
{
    while (*pStr1 == *pStr2)
    {
        if (!*pStr1) return 0;
        ++pStr1;
        ++pStr2;
    }
    return static_cast<unsigned char>(*pStr1) < static_cast<unsigned char>(*pStr2) ? -1 : 1;
}
int FEngStrICmp(const char* pStr1, const char* pStr2)
{ return bStrICmp(pStr1, pStr2); }
float FEngAbs(float x) { return std::fabs(x); }
float FEngSqrt(float x) { return std::sqrt(x); }
float FEngSin(float x) { return bSin(x); }
float FEngACos(float x)
{
    return static_cast<unsigned short>(FE_ANGLE_QUARTER_TURN - bASin(x)) * 0.0000958738019107840955257415771484375f;
}
