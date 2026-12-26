#pragma once
#include <windows.h>
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

typedef RealSystem::Mutex NetworkMutex;

class OnlineMutex : public NetworkMutex {
    friend class LobbyCore;
    long lockCount;
public:
    explicit OnlineMutex(const char* mutexname);
    void Lock(const char* logtext);
    void Unlock(const char* logtext);
    bool IsLocked() const;
};

inline void OnlineMutex::Lock(const char* logtext)
{
    (void)logtext;
    NetworkMutex::Lock();
    InterlockedIncrement(&lockCount);
}

inline void OnlineMutex::Unlock(const char* logtext)
{
    (void)logtext;
    InterlockedDecrement(&lockCount);
    NetworkMutex::Unlock();
}
