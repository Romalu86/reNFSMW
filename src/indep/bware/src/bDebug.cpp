#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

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
int EnableReleasePrintf;
#pragma bss_seg(pop)
bool (*UserPutStringFunction)(int, const char*);
#pragma bss_seg(push, ".bss$667")
bool InUserPutStringFunction;
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$668")
unsigned int bTickerShift;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W02")
float bTickerMilliseconds;
#pragma bss_seg(pop)

void bSetUserPutStringFunction(bool (*function)(int, const char*))
{
    UserPutStringFunction = function;
}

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
    std::printf("%s", s);
    OutputDebugStringA(s);
}

void bBreak()
{
    __debugbreak();
}

int bIsValidPointer(void* p, int size)
{
    if (reinterpret_cast<unsigned int>(p) & (static_cast<unsigned int>(size) - 1))
        return 0;
    return !IsBadReadPtr(p, 1);
}

int bLaunchWindows(const char* command_line)
{
    STARTUPINFOA startup = {};
    PROCESS_INFORMATION process;
    startup.cb = sizeof(startup);
    if (!CreateProcessA(0, const_cast<char*>(command_line), 0, 0,
                        FALSE, 0, 0, 0, &startup, &process))
        return static_cast<int>(GetLastError());
    return 0;
}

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

    return static_cast<int>(static_cast<long long>(elapsed * 65536.0f));
}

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

void bWareInit()
{
    bInitTicker(60000.0f);
}

bool bMutex::Create()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Create();
    return true;
}

void bMutex::Destroy()
{
    reinterpret_cast<RealSystem::Mutex*>(MutexMemory)->Destroy();
}

unsigned int bGetTicker()
{
    LARGE_INTEGER nativeCounter;
    QueryPerformanceCounter(&nativeCounter);
    return static_cast<unsigned int>(nativeCounter.QuadPart >> bTickerShift);
}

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

int ClearSystemQueryOutput(char* output)
{
    output[0] = '\0';
    return 0;
}
