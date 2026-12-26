#pragma once
#include "AudioMemoryManager.hpp"
#include <cstddef>

class AudioMemBase
{
public:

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

inline void AudioMemBase::operator delete(void* mem, const char* debug_name )
{
    gAudioMemoryManager.FreeMemory(mem);
}

inline void AudioMemBase::operator delete(void* mem, const char* debug_name , bool FromTop )
{
    gAudioMemoryManager.FreeMemory(mem);
}
