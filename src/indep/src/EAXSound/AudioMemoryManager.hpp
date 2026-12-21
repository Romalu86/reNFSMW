#pragma once
#include <cstdint>
// PC stores five initialization words. Only the pool pointer and size have
// observed uses; the untouched state words retain their native zero writes.
class AudioMemoryManager
{
public:
    AudioMemoryManager();
    ~AudioMemoryManager();
    void InitMemoryPool(int pooltype,int size);
    void CloseMemoryPool();
    void* AllocateMemory(int size, const char* debug_name, bool FromTop);
    char* AllocateMemoryChar(int size, const char* debug_name, bool FromTop);
    void FreeMemory(void* mem);
    void* GetMemoryPoolStart();
    int GetMemoryPoolSize();
private:
    void* m_pMemoryPoolMem;
    // Observed initialization state; original names and individual meaning unknown.
    std::uint32_t mUnusedInitializationState;
    int m_memoryPoolSize;
    std::uint32_t mUnusedTrailingInitializationState[2];
};
static_assert(sizeof(AudioMemoryManager) == 20, "Native audio memory manager storage");
extern AudioMemoryManager gAudioMemoryManager;
extern int AudioMemoryPool;


inline void* AudioMemoryManager::GetMemoryPoolStart()
{
    return m_pMemoryPoolMem;
}


inline int AudioMemoryManager::GetMemoryPoolSize()
{
    return m_memoryPoolSize;
}
