#include "../Identifiers/AnimationFlags.hpp"
#include "AnimCtrl.hpp"
#include "../eagl4anim/MemoryPoolManager.h"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>

extern unsigned int eFrameCounter;
#pragma bss_seg(".bss$091")
SlotPool* AnimCtrlSlotPool;
#pragma bss_seg(MW_ZERO_SECTION)
float world_anim_advance_time = 0.08f;
int Anim_Apply_Trans = 1;
int Anim_Apply_Rots = 1;
int Anim_Apply_Scales = 1;

CAnimCtrl::CAnimCtrl() { Clear(); }
CAnimCtrl::~CAnimCtrl() { Purge(); }
void InitAnimCtrls() { AnimCtrlSlotPool=bNewSlotPool(128,64,"AnimCtrlSlotPool",0); }
void CloseAnimCtrls() { bDeleteSlotPool(AnimCtrlSlotPool); AnimCtrlSlotPool=0; }
void* CAnimCtrl::operator new(std::size_t size,const char* allocationName) { return bOMalloc(AnimCtrlSlotPool); }
void CAnimCtrl::operator delete(void* ptr) { bFree(AnimCtrlSlotPool,ptr); }
void CAnimCtrl::Purge() { Cleanup(); Clear(); }
void CAnimCtrl::Clear()
{
    for (int i=0;i<4;++i) m_pFnAnim[i]=0;
    m_flags=0;
    m_loop_range_start=0; m_loop_range_end=0;
    m_f_loop_start=0.0f; m_f_loop_end=0.0f;
    m_fframe=0.0f; m_startTime=0; m_timeScale=1.0f;
    m_animLength=0.0f; m_evalTimeStamp=0.0f; m_eFrameCounterTimeStamp=0;
    m_evalTime=0.0f; m_masterDelayTime=0.0f; m_localDelayTime=0.0f;
    m_isAllocated=0; LocalDelayElapsed=0.0f; MasterDelayElapsed=0.0f;
    PlayDirection=eACPD_FWD; PlayState=eACPS_STOPPED; StartType=eACST_IMMEDIATE;
}
void CAnimCtrl::Cleanup()
{
    m_animPart.Purge();
    for (int i=0;i<4;++i) {
        if (m_pFnAnim[i]) {
            EAGL4Anim::AnimBank::DeleteFnAnim(m_pFnAnim[i]);
            m_pFnAnim[i]=0;
        }
    }
}
void CAnimCtrl::SetLoopRange(unsigned int loop_range_start,unsigned int loop_range_end)
{
    m_flags |= AC_PLAY_FLAG_RANGE;
    m_loop_range_start = loop_range_start;
    m_f_loop_start = static_cast<float>(m_loop_range_start)*m_timeScale;
    m_loop_range_end = loop_range_end;
    m_f_loop_end = static_cast<float>(m_loop_range_end)*m_timeScale;
}
int CAnimCtrl::CreateFnAnim(EAGL4Anim::AnimMemoryMap* memMap,int dof)
{
    m_pFnAnim[dof]=EAGL4Anim::MemoryPoolManager::NewFnAnim(memMap);
    m_pFnAnim[dof]->GetLength(m_animLength);
    if (m_pFnAnim[dof]) {
        SetAllocated();
        return 1;
    }
    return 0;
}
int CAnimCtrl::CreateFnAnimFromBank(EAGL4Anim::AnimBank* animBank,int animIndex,int dof)
{
    m_pFnAnim[dof]=animBank->NewFnAnim(animIndex);
    m_pFnAnim[dof]->GetLength(m_animLength);
    if (m_pFnAnim[dof]) {
        SetAllocated();
        return 1;
    }
    return 0;
}
int CAnimCtrl::CreateFnAnimFromNamehash(unsigned int namehash,int dof)
{
    EAGL4Anim::AnimBank* bank=0;
    int index=0;
    if (GetAnimFromBankByNamehash(namehash,&bank,&index)) {
        CreateFnAnimFromBank(bank,index,dof);
        SetAllocated();
        return 1;
    }
    return 0;
}
void CAnimCtrl::AdvanceAnim()
{
    m_evalTime += world_anim_advance_time*m_timeScale;
    if (m_evalTime>m_animLength) m_evalTime=0.0f;
}
void CAnimCtrl::GetFlagString(unsigned int flag,char* buffer,int size)
{
    std::memset(buffer,0,size);
    if (flag&8) bSPrintf(buffer,"%s%s,",buffer,"AC_PLAY_TYPE_FLAG_LINEAR");
    if (flag&AC_PLAY_TYPE_FLAG_PINGPONG) bSPrintf(buffer,"%s%s,",buffer,"AC_PLAY_TYPE_FLAG_PINGPONG");
    if (flag&AC_PLAY_FLAG_LOOP) bSPrintf(buffer,"%s%s,",buffer,"AC_PLAY_FLAG_LOOP");
    if (flag&AC_PLAY_FLAG_RANGE) bSPrintf(buffer,"%s%s,",buffer,"AC_PLAY_FLAG_RANGE");
    if (flag&AC_START_FLAG_DELAY_MASTER) bSPrintf(buffer,"%s%s,",buffer,"AC_START_FLAG_DELAY_MASTER");
    if (flag&AC_START_FLAG_DELAY_LOCAL) bSPrintf(buffer,"%s%s,",buffer,"AC_START_FLAG_DELAY_LOCAL");
    if (flag&AC_START_FLAG_RANDOM_DELAY) bSPrintf(buffer,"%s%s,",buffer,"AC_START_FLAG_RANDOM_DELAY");
    if (flag&AC_START_FLAG_RANDOM_START_FRAME) bSPrintf(buffer,"%s%s,",buffer,"AC_START_FLAG_RANDOM_START_FRAME");
    bSPrintf(buffer,"%s%s,",buffer,")");
}
int CAnimCtrl::AdvanceAnimTime(float timestep)
{
    int done=0;
    float step=(timestep*m_timeScale)*30.0f;
    float masterElapsed=(MasterDelayElapsed*m_timeScale)*30.0f;
    float masterLength=m_masterDelayTime*30.0f;
    float localElapsed=static_cast<float>(static_cast<double>(LocalDelayElapsed)*m_timeScale)*30.0f;
    float localLength=m_localDelayTime*30.0f;
    float range=(m_flags&AC_PLAY_FLAG_RANGE)?m_f_loop_end-m_f_loop_start:m_animLength;
    float begin=(m_flags&AC_PLAY_FLAG_RANGE)?m_f_loop_start:0.0f;
    float end=(m_flags&AC_PLAY_FLAG_RANGE)?m_f_loop_end:m_animLength;
    bool linear=(m_flags&8)!=0;
    bool loop=(m_flags&AC_PLAY_FLAG_LOOP)!=0;
    bool pingpong=(m_flags&AC_PLAY_TYPE_FLAG_PINGPONG)!=0;
    if (linear) {
        if (pingpong) { m_flags&=~AC_PLAY_TYPE_FLAG_PINGPONG_UINT; pingpong=false; }
    } else if (!pingpong) { m_flags|=8; linear=true; }
    bool masterDelay=(m_flags&AC_START_FLAG_DELAY_MASTER) && masterElapsed<masterLength && m_evalTime<end;
    bool localDelay=(m_flags&AC_START_FLAG_DELAY_LOCAL) && localElapsed<localLength && m_evalTime<end;
    float eval=m_evalTime;
    if (masterDelay) {
        masterElapsed+=step;
        if (masterElapsed>masterLength) eval+=bFMod(masterElapsed,masterLength);
        MasterDelayElapsed=(masterElapsed/m_timeScale)*0.0333333350718021392822265625f;
    } else if (localDelay) {
        localElapsed+=step;
        if (localElapsed>localLength) eval+=bFMod(localElapsed,localLength);
        LocalDelayElapsed=(localElapsed/m_timeScale)*0.0333333350718021392822265625f;
    } else if (linear) {
        eval+=step;
        if (eval>end) {
            if (loop) { eval-=range; LocalDelayElapsed=0.0f; }
            else { eval=end; done=1; }
        }
    } else if (pingpong) {
        switch (PlayDirection) {
        case eACPD_FWD:
            eval+=step;
            if (eval>end) { eval=end-(eval-end); PlayDirection=eACPD_REV; }
            break;
        case eACPD_REV:
            eval-=step;
            if (eval<begin) { PlayDirection=eACPD_FWD; eval=begin; LocalDelayElapsed=0.0f; }
            break;
        default: break;
        }
    }
    m_evalTime=eval;
    return done;
}
float CAnimCtrl::GetAnimLengthInSeconds() { return (m_animLength/m_timeScale)*0.0333333350718021392822265625f; }
void CAnimCtrl::UpdateAnim()
{
    EAGL4Anim::Skeleton* skeleton=m_animPart.GetSkeleton()->GetEAGLSkeleton();
    float* sqt=m_animPart.GetSQTptr();
    EAGL4::Transform* matrices=m_animPart.GetGlobalMatrices();
    float time=GetEvalTime();
    if (GetFnAnim(1)) GetFnAnim(1)->EvalSQT(time,sqt,0);
    if (GetFnAnim(2)) GetFnAnim(2)->EvalSQT(time,sqt,0);
    if (GetFnAnim(0)) GetFnAnim(0)->EvalSQT(time,sqt,0);
    skeleton->PoseSQTToGlobal(sqt,matrices,0);
}
int CAnimCtrl::UpdateAnimPose(bool force_calc)
{
    if (!force_calc && m_eFrameCounterTimeStamp==eFrameCounter) return 1;
    m_eFrameCounterTimeStamp=eFrameCounter;
    m_evalTimeStamp=m_evalTime;
    EAGL4Anim::Skeleton* skeleton=m_animPart.GetSkeleton()->GetEAGLSkeleton();
    float* sqt=m_animPart.GetSQTptr();
    EAGL4::Transform* matrices=m_animPart.GetGlobalMatrices();
    float time=GetEvalTime();
    if (Anim_Apply_Rots && GetFnAnim(1)) GetFnAnim(1)->EvalSQT(time,sqt,0);
    if (Anim_Apply_Scales && GetFnAnim(2)) GetFnAnim(2)->EvalSQT(time,sqt,0);
    if (Anim_Apply_Trans && GetFnAnim(0)) GetFnAnim(0)->EvalSQT(time,sqt,0);
    skeleton->PoseSQTToGlobal(sqt,matrices,0);
    if (m_flags&1) {
        EAGL4Anim::Skeleton* current=m_animPart.GetSkeleton()->GetEAGLSkeleton();
        int count=current->GetNumBones();
        bMatrix4* blend=reinterpret_cast<bMatrix4*>(m_animPart.GetGlobalMatrices());
        for (int bone=0;bone<count;++bone) {
            EAGL4Anim::BoneData* data=&current->GetBoneData(bone);
            bMulMatrix(&blend[bone],&blend[bone],reinterpret_cast<bMatrix4*>(&data->mInvBaseMatrix));
        }
    }
    return 0;
}
