#pragma once
#include <cstdint>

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

    std::uint32_t mUnusedInitializationState;
    int m_memoryPoolSize;
    std::uint32_t mUnusedTrailingInitializationState[2];
};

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
