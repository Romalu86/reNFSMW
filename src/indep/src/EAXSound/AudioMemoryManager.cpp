#include "AudioMemoryManager.hpp"
#include "bware.hpp"
#include <climits>

// PC 008EE558; raw PS2 global AudioMemoryPool.
int AudioMemoryPool = -1;

// PC 00912840; static initialization stores the same five zero words as the
// complete constructor. The original global name is present in PS2 Debug.
AudioMemoryManager gAudioMemoryManager;

// PC 004ABF90..004ABFA3. The three otherwise unused words are real stores,
// retained as initialization state rather than inferred pool/counter fields.
AudioMemoryManager::AudioMemoryManager()
    : m_pMemoryPoolMem(0), mUnusedInitializationState(0), m_memoryPoolSize(0)
{
    mUnusedTrailingInitializationState[0]=0;
    mUnusedTrailingInitializationState[1]=0;
}
// Whole native4ABFB0..4ABFB1 is RET. Pool closure is a separate explicit API.
AudioMemoryManager::~AudioMemoryManager() {}


void* AudioMemoryManager::AllocateMemory(int size, const char* debug_name , bool FromTop)
{
    if (size <= bLargestMalloc(AudioMemoryPool))
        return bMalloc(size, (AudioMemoryPool & 15) + (FromTop ? 0x1040 : 0x1000));
    bMemoryPrintAllocationsByAddress(AudioMemoryPool, 0, INT_MAX);
    return bMalloc(size, FromTop ? 0x1040 : 0x1000);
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
        m_pMemoryPoolMem=bMalloc(size,0x2000);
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
