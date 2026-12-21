#pragma once
#include <windows.h>
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
// Original OnlineMutex API/type32:19CC7A8. The PC platform base uses the
// existing28-byte RealSystem SDK mutex. PS2 NetworkMutex is an empty platform
// implementation; this explicit PC alias is a provisional binding, not its code.
typedef RealSystem::Mutex NetworkMutex;
// Partial PC class prefix: SDK base+0, original long lockCount+1C. PS2-only
// logTextEnabled/mutexName have no PC placement here. No allocating use/sizeof.
class OnlineMutex : public NetworkMutex {
    friend class LobbyCore;
    long lockCount;
public:
    explicit OnlineMutex(const char*);
    void Lock(const char*);
    void Unlock(const char*);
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
