#include "../eagl4anim/MemoryPoolManager.h"
#include <new>
#include <cstdint>
#include "../eagl4anim/FnStatelessF3.h"
#include "../eagl4anim/FnPoseAnim.h"
namespace EAGL4Anim {
#pragma bss_seg(".bss$019")
MemoryPoolManager* MemoryPoolManager::gDefaultMemoryManager;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$020")
MemoryPoolManager* MemoryPoolManager::gMemoryManager;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$017")
char* MemoryPoolManager::gMemoryPool;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$015")
char* MemoryPoolManager::gMemoryPoolFree;
#pragma bss_seg(MW_ZERO_SECTION)
std::size_t MemoryPoolManager::gMemoryPoolSize=0;
#pragma bss_seg(".bss$133")
unsigned short MemoryPoolManager::gMaxIdx;
#pragma bss_seg(MW_ZERO_SECTION)
unsigned short MemoryPoolManager::gFreeListSize[25]={20,24,20,28,44,20,128,28,128,92,36,36,36,36,24,24,20,48,64,48,48,48,24,24,24};
#pragma bss_seg(".bss$016")
char* MemoryPoolManager::gFreeList[26];
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$014")
char* MemoryPoolManager::gSizeFreeList[256];
#pragma bss_seg(MW_ZERO_SECTION)

unsigned int MemoryPoolManager::GetMemoryPoolUsageAux()
{
    return static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(gMemoryPoolFree)-reinterpret_cast<std::uintptr_t>(gMemoryPool));
}
unsigned int MemoryPoolManager::GetFreePoolSizeAux()
{
    return gMemoryPoolSize-GetMemoryPoolUsage();
}
void MemoryPoolManager::AllocateIdxBlock(unsigned short idx)
{
    const unsigned int size=gFreeListSize[idx];
    *reinterpret_cast<char**>(gMemoryPoolFree)=gFreeList[idx];
    gFreeList[idx]=gMemoryPoolFree;
    gMemoryPoolFree+=size;
}
void* MemoryPoolManager::NewBlockByIdxAux(unsigned short idx)
{
    char* r=gFreeList[idx];
    if(!r) { AllocateIdxBlock(idx);r=gFreeList[idx]; }
    gFreeList[idx]=*reinterpret_cast<char**>(r);
    return r;
}
void* MemoryPoolManager::NewBlockAux(std::size_t size)
{
    const unsigned char idx=static_cast<unsigned char>(size>>4);
    char* r=gSizeFreeList[idx];
    if(r) { gSizeFreeList[idx]=*reinterpret_cast<char**>(r);return r; }
    *reinterpret_cast<unsigned int*>(gMemoryPoolFree)=idx;
    r=gMemoryPoolFree+4;
    gMemoryPoolFree+=static_cast<unsigned int>(idx)*16+20;
    return r;
}
void MemoryPoolManager::ResetPoolAux()
{
    gMemoryPoolFree=gMemoryPool;
    for(int i=0;i<256;++i)gSizeFreeList[i]=0;
    for(int i=0;i<26;++i)gFreeList[i]=0;
}
void MemoryPoolManager::InitAux(unsigned int poolSize)
{
    gMemoryPoolSize=poolSize;
    char* pool=static_cast<char*>(EAGL4Internal::EAGL4Malloc(poolSize,"EAGL4Anim Memory Pool"));
    MemoryPoolManager* manager=gMemoryManager;
    gMemoryPool=pool;
    gMaxIdx=0;
    manager->ResetPoolAux();
}
void MemoryPoolManager::CleanupAux()
{
    EAGL4Internal::EAGL4Free(gMemoryPool,gMemoryPoolSize);
}
void MemoryPoolManager::DeleteBlockByIdxAux(unsigned short idx,void* ptr)
{
    *reinterpret_cast<char**>(ptr)=gFreeList[idx];
    gFreeList[idx]=static_cast<char*>(ptr);
}
void MemoryPoolManager::DeleteBlockAux(void* ptr)
{
    const unsigned int idx=static_cast<unsigned int*>(ptr)[-1];
    *reinterpret_cast<char**>(ptr)=gSizeFreeList[idx];
    gSizeFreeList[idx]=static_cast<char*>(ptr);
}
void MemoryPoolManager::DeleteFnAnimAux(FnAnim* fnAnim)
{
    if(fnAnim->GetType()==AnimTypeId::ANIM_STATELESSQ||fnAnim->GetType()==AnimTypeId::ANIM_STATELESSF3||fnAnim->GetType()==AnimTypeId::ANIM_POSEANIM)return;
    fnAnim->~FnAnim();
    DeleteBlockByIdx(static_cast<unsigned short>(fnAnim->GetType()),fnAnim);
}
}

#include "../eagl4anim/RawPoseChannel.h"
#include "../eagl4anim/CompoundChannel.h"
#include "../eagl4anim/StatelessQ.h"
#include "../eagl4anim/StatelessF3.h"
#include "../eagl4anim/PoseAnim.h"
namespace EAGL4Anim {
FnAnimMemoryMap* MemoryPoolManager::NewFnAnimAux(AnimMemoryMap* anim)
{
    FnAnimMemoryMap* fnMemMap;
    switch(anim->GetType().GetType()) {
    case AnimTypeId::ANIM_STATELESSQ:
        fnMemMap=static_cast<FnAnimMemoryMap*>(static_cast<StatelessQ*>(anim)->GetFnLocation()); break;
    case AnimTypeId::ANIM_STATELESSF3:
        fnMemMap=static_cast<FnAnimMemoryMap*>(static_cast<StatelessF3*>(anim)->GetFnLocation()); break;
    case AnimTypeId::ANIM_POSEANIM:
        fnMemMap=static_cast<FnAnimMemoryMap*>(static_cast<PoseAnim*>(anim)->GetFnLocation()); break;
    default:
        fnMemMap=static_cast<FnAnimMemoryMap*>(MemoryPoolManager::NewFnAnim(anim->GetType().GetType())); break;
    }
    fnMemMap->SetAnimMemoryMap(anim);
    return fnMemMap;
}
void MemoryPoolManager::InitAnimMemoryMapAux(AnimMemoryMap* memMap)
{
    switch(memMap->GetType().GetType()) {
    case AnimTypeId::ANIM_RAWPOSE: RawPoseChannel::InitAnimMemoryMap(memMap); break;
    case AnimTypeId::ANIM_RAWEVENT: case AnimTypeId::ANIM_RAWLINEAR:
    case AnimTypeId::ANIM_DELTALERP: case AnimTypeId::ANIM_DELTAQUAT:
    case AnimTypeId::ANIM_KEYLERP: case AnimTypeId::ANIM_KEYQUAT: case AnimTypeId::ANIM_PHASE:
    case AnimTypeId::ANIM_RAWSTATE: case AnimTypeId::ANIM_DELTAQ: case AnimTypeId::ANIM_DELTAQFAST:
    case AnimTypeId::ANIM_DELTASINGLEQ: case AnimTypeId::ANIM_DELTAF3: case AnimTypeId::ANIM_DELTAF1:
    case AnimTypeId::ANIM_CSISEVENT:
        return;
    case AnimTypeId::ANIM_COMPOUND: CompoundChannel::InitAnimMemoryMap(memMap); break;
    case AnimTypeId::ANIM_STATELESSQ: StatelessQ::InitAnimMemoryMap(memMap); break;
    case AnimTypeId::ANIM_STATELESSF3:
        FnStatelessF3::PatchVtbl(static_cast<FnStatelessF3*>(static_cast<StatelessF3*>(memMap)->GetFnLocation()));
        break;
    case AnimTypeId::ANIM_POSEANIM:
        FnPoseAnim::PatchVtbl(static_cast<FnPoseAnim*>(static_cast<PoseAnim*>(memMap)->GetFnLocation()));
        break;
    default: break;
    }
}
}

#include "../eagl4anim/CompoundChannel.h"
#include "../eagl4anim/DeltaChan.h"
#include "../eagl4anim/FnCsisEventChannel.h"
#include "../eagl4anim/FnCycle.h"
#include "../eagl4anim/FnDeltaF1.h"
#include "../eagl4anim/FnDeltaF3.h"
#include "../eagl4anim/FnDeltaQ.h"
#include "../eagl4anim/FnDeltaQFast.h"
#include "../eagl4anim/FnDeltaSingleQ.h"
#include "../eagl4anim/FnEventBlender.h"
#include "../eagl4anim/FnGraft.h"
#include "../eagl4anim/FnPoseBlender.h"
#include "../eagl4anim/FnPoseMirror.h"
#include "../eagl4anim/FnRawEventChannel.h"
#include "../eagl4anim/FnRawLinearChannel.h"
#include "../eagl4anim/FnRawPoseChannel.h"
#include "../eagl4anim/FnRunBlender.h"
#include "../eagl4anim/FnTurnBlender.h"
#include "../eagl4anim/PhaseChan.h"
#include "../eagl4anim/RawStateChan.h"

namespace EAGL4Anim {
FnAnim* MemoryPoolManager::NewFnAnimAux(AnimTypeId::Type animTypeId)
{
    void* fnAnim=MemoryPoolManager::NewBlockByIdx(static_cast<unsigned short>(animTypeId));
    switch (animTypeId) {
    case AnimTypeId::ANIM_RAWPOSE: if (fnAnim) return ::new (fnAnim) FnRawPoseChannel(); break;
    case AnimTypeId::ANIM_RAWEVENT: if (fnAnim) return ::new (fnAnim) FnRawEventChannel(); break;
    case AnimTypeId::ANIM_RAWLINEAR: if (fnAnim) return ::new (fnAnim) FnRawLinearChannel(); break;
    case AnimTypeId::ANIM_CYCLE: if (fnAnim) return ::new (fnAnim) FnCycle(); break;
    case AnimTypeId::ANIM_EVENTBLENDER: if (fnAnim) return ::new (fnAnim) FnEventBlender(); break;
    case AnimTypeId::ANIM_GRAFT: if (fnAnim) return ::new (fnAnim) FnGraft(); break;
    case AnimTypeId::ANIM_POSEBLENDER: if (fnAnim) return ::new (fnAnim) FnPoseBlender(); break;
    case AnimTypeId::ANIM_POSEMIRROR: if (fnAnim) return ::new (fnAnim) FnPoseMirror(); break;
    case AnimTypeId::ANIM_RUNBLENDER: if (fnAnim) return ::new (fnAnim) FnRunBlender(); break;
    case AnimTypeId::ANIM_TURNBLENDER: if (fnAnim) return ::new (fnAnim) FnTurnBlender(); break;
    case AnimTypeId::ANIM_DELTALERP: if (fnAnim) return ::new (fnAnim) FnDeltaLerpChan(); break;
    case AnimTypeId::ANIM_DELTAQUAT: if (fnAnim) return ::new (fnAnim) FnDeltaQuatChan(); break;
    case AnimTypeId::ANIM_KEYLERP: if (fnAnim) return ::new (fnAnim) FnKeyLerpChan(); break;
    case AnimTypeId::ANIM_KEYQUAT: if (fnAnim) return ::new (fnAnim) FnKeyQuatChan(); break;
    case AnimTypeId::ANIM_PHASE: if (fnAnim) return ::new (fnAnim) FnPhaseChan(); break;
    case AnimTypeId::ANIM_COMPOUND: if (fnAnim) return ::new (fnAnim) FnCompoundChannel(); break;
    case AnimTypeId::ANIM_RAWSTATE: if (fnAnim) return ::new (fnAnim) FnRawStateChan(); break;
    case AnimTypeId::ANIM_DELTAQ: if (fnAnim) return ::new (fnAnim) FnDeltaQ(); break;
    case AnimTypeId::ANIM_DELTAQFAST: if (fnAnim) return ::new (fnAnim) FnDeltaQFast(); break;
    case AnimTypeId::ANIM_DELTASINGLEQ: if (fnAnim) return ::new (fnAnim) FnDeltaSingleQ(); break;
    case AnimTypeId::ANIM_DELTAF3: if (fnAnim) return ::new (fnAnim) FnDeltaF3(); break;
    case AnimTypeId::ANIM_DELTAF1: if (fnAnim) return ::new (fnAnim) FnDeltaF1(); break;
    case AnimTypeId::ANIM_CSISEVENT: if (fnAnim) return ::new (fnAnim) FnCsisEventChannel(); break;
    default: break;
    }
    return static_cast<FnAnim*>(fnAnim);
}
}
