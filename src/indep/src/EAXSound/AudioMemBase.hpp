#pragma once
#include "AudioMemoryManager.hpp"
#include <cstddef>

class AudioMemBase
{
public:
    // Original empty virtual destructor; compiler deleting variants have no
    // separate source-function credit.
    virtual ~AudioMemBase() {}
    void* operator new(std::size_t size, const char* debug_name)
    {
        return gAudioMemoryManager.AllocateMemory(static_cast<int>(size), debug_name, false);
    }
    void* operator new(std::size_t size, const char* debug_name, bool FromTop);
    void* operator new[](std::size_t size, const char* debug_name);
    void operator delete(void* mem);
    void operator delete[](void* mem);
    void operator delete(void* mem, const char* debug_name);
    void operator delete[](void* mem, const char* debug_name);
    void operator delete(void* mem, const char* debug_name, bool FromTop);
    void* AllocateMemory(int size, const char* debug_name);
    void FreeMemory(void* mem);
};
static_assert(sizeof(AudioMemBase) == 4, "Original Win32 audio base");


inline void* AudioMemBase::operator new(std::size_t size, const char* debug_name, bool FromTop)
{
    return gAudioMemoryManager.AllocateMemory(static_cast<int>(size), debug_name, FromTop);
}


inline void AudioMemBase::operator delete(void* mem)
{
    gAudioMemoryManager.FreeMemory(mem);
}


inline void AudioMemBase::FreeMemory(void* mem)
{
    gAudioMemoryManager.FreeMemory(mem);
}


inline void* AudioMemBase::AllocateMemory(int size, const char* debug_name)
{
    return gAudioMemoryManager.AllocateMemory(size, debug_name, false);
}

// PC 004B8760..004B8770; actual constructor-failure deallocation boundary.
// The debug-name overload ignores its label, as the native body does.
inline void AudioMemBase::operator delete(void* mem, const char* debug_name )
{
    gAudioMemoryManager.FreeMemory(mem);
}

// PC 004B8770..004B8780, reached by the actual FromTop constructor-unwind maps.
inline void AudioMemBase::operator delete(void* mem, const char* debug_name , bool FromTop )
{
    gAudioMemoryManager.FreeMemory(mem);
}
