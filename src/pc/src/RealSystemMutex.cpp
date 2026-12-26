#include "../../indep/libs/realcore/6.24.00/include/common/realcore/system.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdint>

void FillMemoryPatternScalar(void* destination, unsigned int pattern, int count)
{
    unsigned char* cursor = static_cast<unsigned char*>(destination);
    unsigned int remaining = static_cast<unsigned int>(count);
    if (reinterpret_cast<std::uintptr_t>(cursor) & 3u)
    {
        if ((reinterpret_cast<std::uintptr_t>(cursor) & 1u) &&
            static_cast<int>(remaining) >= 1)
        {
            *cursor++ = static_cast<unsigned char>(pattern);
            --remaining;
        }
        if ((reinterpret_cast<std::uintptr_t>(cursor) & 2u) &&
            static_cast<int>(remaining) >= 2)
        {
            *reinterpret_cast<unsigned short*>(cursor) = static_cast<unsigned short>(pattern);
            cursor += 2;
            remaining -= 2;
        }
        if ((reinterpret_cast<std::uintptr_t>(cursor) & 4u) &&
            static_cast<int>(remaining) >= 4)
        {
            *reinterpret_cast<unsigned int*>(cursor) = pattern;
            cursor += 4;
            remaining -= 4;
        }
    }
    remaining -= 32;
    while (static_cast<int>(remaining) >= 0)
    {
        remaining -= 32;
        unsigned int* words = reinterpret_cast<unsigned int*>(cursor);
        words[0] = pattern;
        words[1] = pattern;
        words[2] = pattern;
        words[3] = pattern;
        words[4] = pattern;
        words[5] = pattern;
        words[6] = pattern;
        words[7] = pattern;
        cursor += 32;
    }
    remaining += 24;
    while (static_cast<int>(remaining) >= 0)
    {
        *reinterpret_cast<unsigned int*>(cursor) = pattern;
        *reinterpret_cast<unsigned int*>(cursor + 4) = pattern;
        cursor += 8;
        remaining -= 8;
    }
    remaining += 8;
    if (!remaining)
        return;
    if (remaining >= 4)
    {
        *reinterpret_cast<unsigned int*>(cursor) = pattern;
        cursor += 4;
        remaining -= 4;
    }
    if (remaining >= 2)
    {
        *reinterpret_cast<unsigned short*>(cursor) = static_cast<unsigned short>(pattern);
        cursor += 2;
        remaining -= 2;
    }
    if (remaining >= 1)
        *cursor = static_cast<unsigned char>(pattern);
}

void (*RealCoreMemoryFill)(void*, unsigned int, int) = FillMemoryPatternScalar;

#pragma optimize("s", on)
#pragma optimize("y", off)
void MEM_clear(void* dest, int count)
{
    RealCoreMemoryFill(dest, 0, count);
}
#pragma optimize("", on)

void MEM_fill(void* dest, unsigned int pattern, int count)
{
    RealCoreMemoryFill(dest, pattern, count);
}

void CopyMemoryScalar(void* destination, const void* source, int count)
{
    unsigned char* output = static_cast<unsigned char*>(destination);
    const unsigned char* input = static_cast<const unsigned char*>(source);
    unsigned int remaining = static_cast<unsigned int>(count);
    if (reinterpret_cast<std::uintptr_t>(output) & 3u)
    {
        if ((reinterpret_cast<std::uintptr_t>(output) & 1u) &&
            static_cast<int>(remaining) >= 1)
        {
            *output++ = *input++;
            --remaining;
        }
        if ((reinterpret_cast<std::uintptr_t>(output) & 2u) &&
            static_cast<int>(remaining) >= 2)
        {
            *reinterpret_cast<unsigned short*>(output) = *reinterpret_cast<const unsigned short*>(input);
            output += 2;
            input += 2;
            remaining -= 2;
        }
        if ((reinterpret_cast<std::uintptr_t>(output) & 4u) &&
            static_cast<int>(remaining) >= 4)
        {
            *reinterpret_cast<unsigned int*>(output) = *reinterpret_cast<const unsigned int*>(input);
            output += 4;
            input += 4;
            remaining -= 4;
        }
    }
    remaining -= 32;
    while (static_cast<int>(remaining) >= 0)
    {
        for (unsigned int offset = 0; offset < 32; offset += 4)
            *reinterpret_cast<unsigned int*>(output + offset) =
                *reinterpret_cast<const unsigned int*>(input + offset);
        input += 32;
        output += 32;
        remaining -= 32;
    }
    remaining += 24;
    while (static_cast<int>(remaining) >= 0)
    {
        *reinterpret_cast<unsigned int*>(output) = *reinterpret_cast<const unsigned int*>(input);
        *reinterpret_cast<unsigned int*>(output + 4) = *reinterpret_cast<const unsigned int*>(input + 4);
        input += 8;
        output += 8;
        remaining -= 8;
    }
    remaining += 8;
    if (!remaining) return;
    if (remaining >= 4)
    {
        *reinterpret_cast<unsigned int*>(output) = *reinterpret_cast<const unsigned int*>(input);
        input += 4;
        output += 4;
        remaining -= 4;
    }
    if (remaining >= 2)
    {
        *reinterpret_cast<unsigned short*>(output) = *reinterpret_cast<const unsigned short*>(input);
        input += 2;
        output += 2;
        remaining -= 2;
    }
    if (remaining >= 1) *output = *input;
}

void (*RealCoreMemoryCopy)(void*, const void*, int) = CopyMemoryScalar;

#pragma optimize("s", on)
#pragma optimize("y", off)
void MEM_copy(void* destination, const void* source, int bytes)
{
    RealCoreMemoryCopy(destination, source, bytes);
}
#pragma optimize("", on)

#pragma inline_depth(0)
RealSystem::Mutex::Mutex()
{
    MEM_clear(mBuf, sizeof(mBuf));
}
#pragma inline_depth()

#pragma optimize("s", on)
void RealSystem::Mutex::Create()
{
    InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(mBuf + 4));
}

void RealSystem::Mutex::Destroy()
{
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(mBuf + 4));
}

void RealSystem::Mutex::Lock()
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(mBuf + 4));
}

void RealSystem::Mutex::Unlock()
{
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(mBuf + 4));
}
#pragma optimize("", on)

bool HasThreadExited(THREAD* thread);
#pragma optimize("s", on)
#pragma optimize("y", off)
bool THREAD_waitexit(THREAD* thread, int ticks) {
    const int limit = static_cast<int>(static_cast<unsigned int>(TIMER_gettick()) +
        static_cast<unsigned int>(ticks));
    bool finished;
    do {
        finished = HasThreadExited(thread);
        if (finished)
            break;
    } while (!ticks || limit >= TIMER_gettick());
    return finished;
}
#pragma optimize("", on)
