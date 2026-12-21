#include <new>
#include "../eagl4anim/eagl4supportdef.h"
#include "AnimPart.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#pragma bss_seg(".bss$092")
SlotPool* AnimPartSlotPool;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$569")
bool AnimPartSlotPoolInitialized;
#pragma bss_seg(MW_ZERO_SECTION)

void InitAnimPartSlotPool()
{
    if (!AnimPartSlotPoolInitialized) {
        AnimPartSlotPool = bNewSlotPool(20,8,"Anim_CAnimPart_SlotPool",0);
        AnimPartSlotPoolInitialized = true;
    }
}
void CloseAnimPartSlotPool()
{
    bDeleteSlotPool(AnimPartSlotPool);
    AnimPartSlotPool = 0;
    AnimPartSlotPoolInitialized = false;
}
void* CAnimPart::operator new(std::size_t,const char*)
{
    InitAnimPartSlotPool();
    return bOMalloc(AnimPartSlotPool);
}
void CAnimPart::operator delete(void* ptr) { bFree(AnimPartSlotPool,ptr); }

// Whole PC0044AAD0..0044AB0A; named Purge source operation, also used by
// CAnimPart destructor unwind tails00869A66/00869AD6. SDK Free receives64.




// Whole PC0044AB10..0044AC26. Native zeroing precedes the SQTs null test;
// preserve that order rather than inventing an allocation-failure shortcut.
int CAnimPart::Init(CAnimSkeleton* skeleton)
{
    Purge();
    m_pSkeleton=skeleton;
    m_SQTsize=static_cast<int>(static_cast<unsigned int>(skeleton->GetEAGLSkeleton()->GetNumBones())*12u);
    const int count=m_SQTsize;
    m_pSQTs=new float[count];
    for (int i=0;i<count;++i) m_pSQTs[i]=0.0f;
    if (m_pSQTs) {
        m_numGlobalMatrices=skeleton->GetEAGLSkeleton()->GetNumBones();
        m_pGlobalMatrices=static_cast<EAGL4::Transform*>(EAGL4Internal::EAGL4Malloc(m_numGlobalMatrices*sizeof(EAGL4::Transform),0));
        if (m_pGlobalMatrices) {
            skeleton->GetEAGLSkeleton()->GetStillPose(m_pSQTs,0);
            return 1;
        }
    }
    Purge();
    return 0;
}
