#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
// PC-derived candidates. Exact procedure names and this source owner are in PS2.
#include "bware.hpp"
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdio>
#include <cstring>
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)


#pragma bss_seg(push, ".bss$666")
int EnableReleasePrintf; // PC 0090E630
#pragma bss_seg(pop)
bool (*UserPutStringFunction)(int, const char*); // PC 0090E634
#pragma bss_seg(push, ".bss$667")
bool InUserPutStringFunction; // PC 0090E638
#pragma bss_seg(pop)
// PC-only platform globals; descriptive names are inferred, offsets are proven.
#pragma bss_seg(push, ".bss$668")
unsigned int bTickerShift; // PC 0090E63C
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W02")
float bTickerMilliseconds; // PC 0090DD40
#pragma bss_seg(pop)

// PC 0045CC20..0045CC29. PS2 bSetUserPutStringFunction__FPFiPCc_b.
void bSetUserPutStringFunction(bool (*function)(int, const char*))
{
    UserPutStringFunction = function;
}

// PC 0045CC30..0045CC63. PS2 HandleUserPutString__FiPCc.
bool HandleUserPutString(int terminal_channel, const char* s)
{
    if (UserPutStringFunction && !InUserPutStringFunction)
    {
        InUserPutStringFunction = true;
        bool result = UserPutStringFunction(terminal_channel, s);
        InUserPutStringFunction = false;
        return result;
    }
    return false;
}

// PC 0045CC70..0045CCC5. PS2 bReleasePutString__FcPCc.
void bReleasePutString(char terminal_channel, const char* s)
{
    if (!EnableReleasePrintf)
        return;
    if (UserPutStringFunction && !InUserPutStringFunction)
    {
        InUserPutStringFunction = true;
        bool handled = UserPutStringFunction(static_cast<signed char>(terminal_channel), s);
        InUserPutStringFunction = false;
        if (handled)
            return;
    }
    std::printf("%s", s); // PC CRT printf at 007C5E60, not a game replacement.
    OutputDebugStringA(s);
}

// PC 0045CD20..0045CD21. PS2 bBreak__Fv.
void bBreak()
{
    __debugbreak();
}

// PC 0045CD30..0045CD50. PS2 bIsValidPointer__FPvi.
int bIsValidPointer(void* p, int size)
{
    if (reinterpret_cast<unsigned int>(p) & (static_cast<unsigned int>(size) - 1))
        return 0;
    return !IsBadReadPtr(p, 1);
}

// PC 0045CD70..0045CDC0. PS2 bLaunchWindows__FPCc.
int bLaunchWindows(const char* command_line)
{
    STARTUPINFOA startup = {};
    PROCESS_INFORMATION process;
    startup.cb = 0x44;
    if (!CreateProcessA(0, const_cast<char*>(command_line), 0, 0,
                        FALSE, 0, 0, 0, &startup, &process))
        return static_cast<int>(GetLastError());
    return 0;
}

// PC 0045CDD0..0045CE36. PS2 bInitTicker__Ff.
void bInitTicker(float min_wraparound_time)
{
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    bTickerShift = 0;
    float scale = 1000.0f / frequency.QuadPart;
    bTickerMilliseconds = scale;
    float limit = 2147483648.0f * scale;
    unsigned int shift = 0;
    if (limit < min_wraparound_time)
    {
        do
        {
            ++shift;
            limit += limit;
            scale += scale;
        } while (limit < min_wraparound_time);
        bTickerShift = shift;
        bTickerMilliseconds = scale;
    }
}

// PC 00462430..0046249C. PS2 bGetTickerDifference__FUi.
float bGetTickerDifference(unsigned int start_ticks)
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    unsigned int end = static_cast<unsigned int>(counter.QuadPart >> bTickerShift);
    if (bTickerMilliseconds == 0.0f)
    {
        bInitTicker(60000.0f);
        return 0.0f;
    }
    const unsigned int start = static_cast<const volatile unsigned int&>(start_ticks);
    _ReadWriteBarrier();
    const unsigned int ticks = end - start;
    return ticks * bTickerMilliseconds;
}

// PC 0045CE70..0045CEBC. PS2 bGetTickerDifference__FUiUi.
float bGetTickerDifference(volatile unsigned int start_ticks, volatile unsigned int end_ticks)
{
    if (bTickerMilliseconds == 0.0f)
    {
        bInitTicker(60000.0f);
        return 0.0f;
    }
    const unsigned int start = start_ticks;
    const unsigned int ticks = end_ticks - start;
    return ticks * bTickerMilliseconds;
}

// PC 0045CEC0..0045CF24. PS2 bGetFixTickerDifference__FUiUi.
int bGetFixTickerDifference(volatile unsigned int start_ticks, volatile unsigned int end_ticks)
{
    float elapsed;
    if (bTickerMilliseconds == 0.0f)
    {
        bInitTicker(60000.0f);
        elapsed = 0.0f;
    }
    else
    {
        const unsigned int start = start_ticks;
        const unsigned int ticks = end_ticks - start;
        elapsed = ticks * bTickerMilliseconds;
    }
    // PC CRT conversion writes a signed 64-bit integer and returns its low word.
    return static_cast<int>(static_cast<long long>(elapsed * 65536.0f));
}

// PC 0045CF30..0045CFB0. PS2 bHasTickerExpired__FUif.
int bHasTickerExpired(unsigned int start_ticks, float ms)
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    unsigned int end = static_cast<unsigned int>(counter.QuadPart >> bTickerShift);
    float elapsed;
    if (bTickerMilliseconds == 0.0f)
    {
        bInitTicker(60000.0f);
        elapsed = 0.0f;
    }
    else
    {
        const unsigned int start = static_cast<const volatile unsigned int&>(start_ticks);
        _ReadWriteBarrier();
        const unsigned int ticks = end - start;
        elapsed = ticks * bTickerMilliseconds;
    }
    return elapsed > ms;
}

// PC00462420..0046242C; original InitPlatform named caller corroborates binding.
void bWareInit()
{
    bInitTicker(60000.0f);
}

// R25 complete game wrappers. The RealCore SDK method implementations add0credit.
// PC0045CFE0..0045CFE8.
bool bMutex::Create()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Create();
    return true;
}
// PC0045CFF0..0045CFF5.
void bMutex::Destroy()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Destroy();
}

// R25 complete PC reconstruction; see lane/evidence audit.
unsigned int bGetTicker()
{
    LARGE_INTEGER nativeCounter;
    QueryPerformanceCounter(&nativeCounter);
    return static_cast<unsigned int>(nativeCounter.QuadPart >> bTickerShift);
}

// PC 00464260..004642DF. Provisional name for the complete retail packet builder.
// The observed body builds local packets and makes no transport call.
void BuildCodeineStringPackets(int channel, const char* text)
{
    int length = 0;
    if (text && *text)
    {
        do { ++length; } while (text[length]);
    }
    int offset = 0;
    while (offset < length)
    {
        int count = length - offset;
        if (count > 126)
            count = 126;
        char packet[128];
        packet[0] = static_cast<char>(channel);
        std::memcpy(packet + 1, text + offset, static_cast<unsigned int>(count));
        packet[count + 1] = '\0';
        offset += count;
    }
}

// PC 004642F0..004642FA. The two other identical physical entries add no credit.
// Provisional behavior name; individual system-query names are not asserted.
int ClearSystemQueryOutput(char* output)
{
    output[0] = '\0';
    return 0;
}
