#include "../Identifiers/MemoryFlags.hpp"
#include "AudioMemoryManager.hpp"
#include "bware.hpp"
#include <climits>

int AudioMemoryPool = -1;

AudioMemoryManager gAudioMemoryManager;

AudioMemoryManager::AudioMemoryManager()
    : m_pMemoryPoolMem(0), mUnusedInitializationState(0), m_memoryPoolSize(0)
{
    mUnusedTrailingInitializationState[0]=0;
    mUnusedTrailingInitializationState[1]=0;
}

AudioMemoryManager::~AudioMemoryManager() {}

void* AudioMemoryManager::AllocateMemory(int size, const char* debug_name , bool FromTop)
{
    if (size <= bLargestMalloc(AudioMemoryPool))
        return bMalloc(size, (AudioMemoryPool & 15) + (FromTop ? B_MEMORY_ALIGN_64_FROM_TOP : B_MEMORY_ALIGN_64));
    bMemoryPrintAllocationsByAddress(AudioMemoryPool, 0, INT_MAX);
    return bMalloc(size, FromTop ? B_MEMORY_ALIGN_64_FROM_TOP : B_MEMORY_ALIGN_64);
}

void AudioMemoryManager::FreeMemory(void* mem)
{
    if (mem)
        bFree(mem);
}

char* AudioMemoryManager::AllocateMemoryChar(int size, const char* debug_name, bool FromTop)
{
    return static_cast<char*>(AllocateMemory(size, debug_name, FromTop));
}

void AudioMemoryManager::InitMemoryPool(int pooltype,int size)
{
    if (pooltype==0) {
        m_memoryPoolSize=size;
        m_pMemoryPoolMem=bMalloc(size,B_MEMORY_ALIGN_128);
        AudioMemoryPool=bGetFreeMemoryPoolNum();
        bInitMemoryPool(AudioMemoryPool,m_pMemoryPoolMem,m_memoryPoolSize,"Audio Memory Pool");
    }
}

void AudioMemoryManager::CloseMemoryPool()
{
    if (m_pMemoryPoolMem) {
        bCloseMemoryPool(AudioMemoryPool);
        bFree(m_pMemoryPoolMem);
        m_pMemoryPoolMem=0;
        m_memoryPoolSize=0;
    }
}
