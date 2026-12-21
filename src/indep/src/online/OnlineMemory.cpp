#include "../world/TrackStreamer.hpp"
#include "../../bware/inc/bware.hpp"
void* onlineMemoryPoolStorage;


void AllocOnlineMemoryPool()
{
    TheTrackStreamer.MakeSpaceInPool(0x34800,true);
    onlineMemoryPoolStorage=TheTrackStreamer.AllocateUserMemory(0x34800,"Online Buffer",0);
    bInitMemoryPool(8,onlineMemoryPoolStorage,0x34800,"Online");
}


void FreeOnlineMemoryPool()
{
    if(onlineMemoryPoolStorage) {
        bCloseMemoryPool(8);
        bFree(onlineMemoryPoolStorage);
        onlineMemoryPoolStorage=0;
    }
}

extern "C" void* LobbyAlloc(int iSize)
{
    static int count=0;
    count=static_cast<int>(static_cast<unsigned int>(count)+1u);
    return bMalloc(iSize,0x40);
}

extern "C" void LobbyFree(void* pMem)
{
    bFree(pMem);
}

extern "C" void* NetAlloc(int iSize)
{
    static int count=0;
    count=static_cast<int>(static_cast<unsigned int>(count)+1u);
    if(iSize>256000) return bMalloc(iSize,0);
    return bMalloc(iSize,8);
}

extern "C" void NetFree(void* pMem)
{
    bFree(pMem);
}
