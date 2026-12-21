#include "AnimSkeleton.hpp"
#include "../eagl4anim/eagl4supportdef.h"
#include <new>
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"

#pragma bss_seg(".bss$093")
SlotPool* AnimSkelSlotPool;
#pragma bss_seg()
#pragma bss_seg(".bss$146")
bool AnimSkelSlotPoolInitialized;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$X00")
bTList<CAnimSkeleton> g_loadedSkeletonList;
#pragma bss_seg(pop)

__declspec(noinline) CAnimSkeleton::CAnimSkeleton()
{
    m_loaded = 0;
    m_pName = 0;
    m_NameHash = 0;
    mAssocChunk = 0;
    m_internalDynLoader = 0;
    m_pDynLoader = 0;
    m_pSkeleton = 0;
}
void InitAnimSkelSlotPool()
{
    if (!AnimSkelSlotPoolInitialized)
    {
        AnimSkelSlotPool = bNewSlotPool(40,8,"Anim_CAnimSkeleton_SlotPool",0);
        AnimSkelSlotPoolInitialized = true;
    }
}
void CloseAnimSkelSlotPool()
{
    bDeleteSlotPool(AnimSkelSlotPool);
    AnimSkelSlotPool = 0;
    AnimSkelSlotPoolInitialized = false;
}
void* CAnimSkeleton::operator new(std::size_t,const char*)
{
    if (!AnimSkelSlotPoolInitialized)
        InitAnimSkelSlotPool();
    return bOMalloc(AnimSkelSlotPool);
}
__declspec(noinline) void CAnimSkeleton::operator delete(void* memory)
{
    bFree(AnimSkelSlotPool,memory);
    const int total = bCountTotalSlots(AnimSkelSlotPool);
    const int free = bCountFreeSlots(AnimSkelSlotPool);
    if (free == total)
        CloseAnimSkelSlotPool();
}
int CAnimSkeleton::Initialize(char* data,int size)
{
    if (data)
    {
        m_pDynLoader=new ("EAGL4::DynamicLoader") EAGL4::DynamicLoader(data,size,0);
        m_DynLoaderSize = size;
        m_internalDynLoader = 1;
        DynamicLoadResolve();
    }
    return 0;
}
void CAnimSkeleton::Cleanup()
{
    m_loaded = 0;
    m_pName = 0;
    m_NameHash = 0;
    m_internalDynLoader = 0;
    if (m_pDynLoader)
    {
        delete m_pDynLoader;
        m_pDynLoader = 0;
    }
    m_pSkeleton = 0;
}
void CAnimSkeleton::DynamicLoadResolve()
{
    if (m_pDynLoader)
    {
        EAGL4::DynamicLoader::Symbol symbol;
        int index = 0;
        if (m_pDynLoader->GetNextSymbol(EAGL4::DynamicLoader::SkeletonType,index,symbol))
        {
            EAGL4Anim::Skeleton* skeleton = static_cast<EAGL4Anim::Skeleton*>(symbol.data);
            m_pName = symbol.name;
            m_NameHash = bStringHash(symbol.name);
            m_pSkeleton = skeleton;
            m_loaded = skeleton != 0;
        }
        else
            m_pSkeleton = 0;
    }
}
CAnimSkeleton* GetSkeletonFromList(unsigned int nameHash)
{
    for (CAnimSkeleton* skeleton = g_loadedSkeletonList.GetHead();
         skeleton != g_loadedSkeletonList.EndOfList(); skeleton = skeleton->GetNext())
        if (skeleton->GetSkeletonName() && bStringHash(skeleton->GetSkeletonName()) == nameHash)
            return skeleton;
    return 0;
}
int LoaderEAGLSkeletons(bChunk* chunk)
{
    if (chunk->GetID() == 0x00E34009u) {
        CAnimSkeleton* skeleton = new ("NFS CAnimSkeleton") CAnimSkeleton();
        skeleton->Initialize(chunk->GetAlignedData(16),chunk->GetAlignedSize(16));
        skeleton->SetAssociatedChunk(chunk);
        g_loadedSkeletonList.AddTail(skeleton);
        return 1;
    }
    return 0;
}
int UnloaderEAGLSkeletons(bChunk* chunk)
{
    if (chunk->GetID() == 0x00E34009u) {
        CAnimSkeleton* skeleton = g_loadedSkeletonList.GetHead();
        while (skeleton != g_loadedSkeletonList.EndOfList())
        {
            CAnimSkeleton* next = skeleton->GetNext();
            if (skeleton->GetAssociatedChunk() == chunk)
            {
                skeleton->Remove();
                skeleton->Cleanup();
                delete skeleton;
            }
            skeleton = next;
        }
        return 1;
    }
    return 0;
}

// Own PS2 destructor0086A698 only destroys its bTNode base; PC unloader
// already performs Cleanup before the slot-pool free. No second cleanup.
CAnimSkeleton::~CAnimSkeleton() {}
