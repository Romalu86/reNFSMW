#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "FnAnim.h"
#include "eagl4supportdef.h"
#include <new>
namespace EAGL4Anim {

class MemoryPoolManager {
    friend struct AnimationRuntime::Bindings;
public:
    static void* operator new(std::size_t size) { return EAGL4Internal::EAGL4Malloc(size,0); }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    MemoryPoolManager() {}
    virtual ~MemoryPoolManager() {}
    static void Startup()
    {
        void* block=MemoryPoolManager::operator new(sizeof(MemoryPoolManager));
        MemoryPoolManager* manager=block?::new(block) MemoryPoolManager():0;
        gMemoryManager=manager;
        gDefaultMemoryManager=manager;
    }
    static void Shutdown() { delete gDefaultMemoryManager; }
    static void Init(unsigned int poolSize) { gMemoryManager->InitAux(poolSize); }
    static void Cleanup() { gMemoryManager->CleanupAux(); }
    static unsigned int GetMemoryPoolUsage() { return gMemoryManager->GetMemoryPoolUsageAux(); }
    static unsigned int GetFreePoolSize();
    static void* NewBlock(std::size_t size) { return gMemoryManager->NewBlockAux(size); }
    static void DeleteBlock(void* p) { gMemoryManager->DeleteBlockAux(p); }
    static void* NewBlockByIdx(unsigned short idx) { return gMemoryManager->NewBlockByIdxAux(idx); }
    static void DeleteBlockByIdx(unsigned short idx,void* ptr) { gMemoryManager->DeleteBlockByIdxAux(idx,ptr); }
    static FnAnim* NewFnAnim(AnimTypeId::Type animTypeId) { return gMemoryManager->NewFnAnimAux(animTypeId); }
    static FnAnimMemoryMap* NewFnAnim(AnimMemoryMap* anim) { return gMemoryManager->NewFnAnimAux(anim); }
    static void DeleteFnAnim(FnAnim* fnAnim) { gMemoryManager->DeleteFnAnimAux(fnAnim); }
    static void InitAnimMemoryMap(AnimMemoryMap* anim) { gMemoryManager->InitAnimMemoryMapAux(anim); }
    static void ResetPool() { gMemoryManager->ResetPoolAux(); }
    static void SetMemoryPoolManager(MemoryPoolManager& manager);
    static MemoryPoolManager* GetMemoryPoolManager();
protected:
    static void AllocateIdxBlock(unsigned short idx);
    virtual void InitAux(unsigned int poolSize);
    virtual void CleanupAux();
    virtual unsigned int GetMemoryPoolUsageAux();
    virtual unsigned int GetFreePoolSizeAux();
    virtual void* NewBlockAux(std::size_t size);
    virtual void DeleteBlockAux(void* ptr);
    virtual void* NewBlockByIdxAux(unsigned short idx);
    virtual void DeleteBlockByIdxAux(unsigned short idx,void* ptr);
    virtual FnAnim* NewFnAnimAux(AnimTypeId::Type animTypeId);
    virtual FnAnimMemoryMap* NewFnAnimAux(AnimMemoryMap* anim);
    virtual void DeleteFnAnimAux(FnAnim* fnAnim);
    virtual void InitAnimMemoryMapAux(AnimMemoryMap* memMap);
    virtual void ResetPoolAux();
protected:
    static MemoryPoolManager* gDefaultMemoryManager;
    static MemoryPoolManager* gMemoryManager;
    static char* gMemoryPool;
    static char* gMemoryPoolFree;
    static std::size_t gMemoryPoolSize;
    static unsigned short gMaxIdx;
    static unsigned short gFreeListSize[25];
    static char* gFreeList[26];
    static char* gSizeFreeList[256];
    static int gNumUsedBlocks;
};
}
