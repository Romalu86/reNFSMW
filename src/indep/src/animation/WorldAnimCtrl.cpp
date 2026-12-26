#include "../Identifiers/AnimationFlags.hpp"
#include "WorldAnimCtrl.hpp"
#include "WorldAnimInstanceDirectory.hpp"
#include "../eagl4anim/MemoryPoolManager.h"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>

static int NumWorldAnimCtrls=0;
static int MaxNumWorldAnimCtrls=0;
int GetMaxNumWorldAnimCtrls() { return MaxNumWorldAnimCtrls; }
void* CWorldAnimCtrl::operator new(std::size_t size,const char* allocationName)
{
    ++NumWorldAnimCtrls;
    if (NumWorldAnimCtrls>MaxNumWorldAnimCtrls) MaxNumWorldAnimCtrls=NumWorldAnimCtrls;
    return bOMalloc(TheWorldAnimInstanceDirectory.GetWorldAnimCtrlSlotPool());
}
void CWorldAnimCtrl::operator delete(void* ptr)
{
    --NumWorldAnimCtrls;
    bFree(TheWorldAnimInstanceDirectory.GetWorldAnimCtrlSlotPool(),ptr);
}
CWorldAnimCtrl::CWorldAnimCtrl() { Clear(); }
CWorldAnimCtrl::~CWorldAnimCtrl() { Purge(); }
void CWorldAnimCtrl::Purge() { Cleanup(); Clear(); }
void CWorldAnimCtrl::Clear()
{
    for (int i=0;i<4;++i) m_pFnAnim[i]=0;
    m_flags=0; m_loop_range_start=0; m_loop_range_end=0;
    m_fframe=0.0f; m_startTime=0; m_timeScale=1.0f;
    m_animLength=0.0f; m_evalTime=0.0f; m_masterDelayTime=0.0f; m_localDelayTime=0.0f;
    m_isAllocated=0; LocalDelayElapsed=0.0f; MasterDelayElapsed=0.0f;
    PlayDirection=eACPD_FWD; PlayState=eACPS_STOPPED; StartType=eACST_IMMEDIATE;
    m_f_speed_modifier=1.0f;
}
float CWorldAnimCtrl::GetLoopRangeScaledStart() { return (static_cast<float>(m_loop_range_start)*m_timeScale)*m_f_speed_modifier; }
float CWorldAnimCtrl::GetLoopRangeScaledEnd() { return (static_cast<float>(m_loop_range_end)*m_timeScale)*m_f_speed_modifier; }
void CWorldAnimCtrl::AdvanceAnim()
{
    m_evalTime+=(m_timeScale*m_f_speed_modifier)*0.08f;
    if (m_evalTime>m_animLength) m_evalTime=0.0f;
}
bool CWorldAnimCtrl::IsCurrentlyDelayingBeforeWorldStart()
{
    float end=(m_flags&WAC_PLAY_FLAG_RANGE)?GetLoopRangeScaledEnd():m_animLength;
    if ((m_flags&WAC_START_FLAG_DELAY_MASTER) && ((m_timeScale*m_f_speed_modifier)*MasterDelayElapsed)*30.0f<m_masterDelayTime*30.0f && m_evalTime<end) return true;
    return false;
}
bool CWorldAnimCtrl::IsCurrentlyDelayingBetweenLoops()
{
    float end=(m_flags&WAC_PLAY_FLAG_RANGE)?GetLoopRangeScaledEnd():m_animLength;
    if ((m_flags&WAC_START_FLAG_DELAY_LOCAL) && ((m_timeScale*m_f_speed_modifier)*LocalDelayElapsed)*30.0f<m_localDelayTime*30.0f && m_evalTime<end) return true;
    return false;
}
void CWorldAnimCtrl::Cleanup()
{
    m_animPart.Purge();
    for (int i=0;i<4;++i) {
        if (m_pFnAnim[i]) {
            EAGL4Anim::AnimBank::DeleteFnAnim(m_pFnAnim[i]);
            m_pFnAnim[i]=0;
        }
    }
}
int CWorldAnimCtrl::CreateFnAnim(EAGL4Anim::AnimMemoryMap* memMap,int dof)
{
    m_pFnAnim[dof]=EAGL4Anim::MemoryPoolManager::NewFnAnim(memMap);
    m_pFnAnim[dof]->GetLength(m_animLength);
    if (m_pFnAnim[dof]) {
        SetAllocated();
        return 1;
    }
    return 0;
}
int CWorldAnimCtrl::CreateFnAnimFromBank(EAGL4Anim::AnimBank* animBank,int animIndex,int dof)
{
    m_pFnAnim[dof]=animBank->NewFnAnim(animIndex);
    m_pFnAnim[dof]->GetLength(m_animLength);
    if (m_pFnAnim[dof]) {
        SetAllocated();
        return 1;
    }
    return 0;
}
int CWorldAnimCtrl::CreateFnAnimFromNamehash(unsigned int namehash,int dof)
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
void CWorldAnimCtrl::UpdateAnim()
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
void CWorldAnimCtrl::GetFlagString(unsigned int flag,char* buffer,int size)
{
    std::memset(buffer,0,size);
    if (flag&8) bSPrintf(buffer,"%s%s,",buffer,"WAC_PLAY_TYPE_FLAG_LINEAR");
    if (flag&WAC_PLAY_TYPE_FLAG_PINGPONG) bSPrintf(buffer,"%s%s,",buffer,"WAC_PLAY_TYPE_FLAG_PINGPONG");
    if (flag&WAC_PLAY_FLAG_LOOP) bSPrintf(buffer,"%s%s,",buffer,"WAC_PLAY_FLAG_LOOP");
    if (flag&WAC_PLAY_FLAG_RANGE) bSPrintf(buffer,"%s%s,",buffer,"WAC_PLAY_FLAG_RANGE");
    if (flag&WAC_START_FLAG_DELAY_MASTER) bSPrintf(buffer,"%s%s,",buffer,"WAC_START_FLAG_DELAY_MASTER");
    if (flag&WAC_START_FLAG_DELAY_LOCAL) bSPrintf(buffer,"%s%s,",buffer,"WAC_START_FLAG_DELAY_LOCAL");
    if (flag&WAC_START_FLAG_RANDOM_DELAY) bSPrintf(buffer,"%s%s,",buffer,"WAC_START_FLAG_RANDOM_DELAY");
    if (flag&WAC_START_FLAG_RANDOM_START_FRAME) bSPrintf(buffer,"%s%s,",buffer,"WAC_START_FLAG_RANDOM_START_FRAME");
    bSPrintf(buffer,"%s%s,",buffer,")");
}
int CWorldAnimCtrl::UpdateAnimPose()
{
    EAGL4Anim::Skeleton* skeleton=m_animPart.GetSkeleton()->GetEAGLSkeleton();
    float* sqt=m_animPart.GetSQTptr();
    EAGL4::Transform* matrices=m_animPart.GetGlobalMatrices();
    float time=GetEvalTime();
    if (GetFnAnim(1)) GetFnAnim(1)->EvalSQT(time,sqt,0);
    if (GetFnAnim(2)) GetFnAnim(2)->EvalSQT(time,sqt,0);
    if (GetFnAnim(0)) GetFnAnim(0)->EvalSQT(time,sqt,0);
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
int CWorldAnimCtrl::AdvanceAnimTime(float timestep)
{
    int done=0;
    float scale=m_f_speed_modifier*m_timeScale;
    float step=(scale*timestep)*30.0f;
    float masterElapsed=(scale*MasterDelayElapsed)*30.0f;
    float masterLength=m_masterDelayTime*30.0f;
    float localElapsed=(scale*LocalDelayElapsed)*30.0f;
    float localLength=m_localDelayTime*30.0f;
    float range=(m_flags&WAC_PLAY_FLAG_RANGE)?
        (static_cast<float>(m_loop_range_end)*m_f_speed_modifier)*m_timeScale-
        (static_cast<float>(m_loop_range_start)*m_f_speed_modifier)*m_timeScale:m_animLength;
    float begin=(m_flags&WAC_PLAY_FLAG_RANGE)?(static_cast<float>(m_loop_range_start)*m_f_speed_modifier)*m_timeScale:0.0f;
    float end=(m_flags&WAC_PLAY_FLAG_RANGE)?(static_cast<float>(m_loop_range_end)*m_f_speed_modifier)*m_timeScale:m_animLength;
    bool triggered=(m_flags&WAC_PLAY_FLAG_TRIGGERED)!=0;
    bool linear=(m_flags&8)!=0;
    bool loop=(m_flags&WAC_PLAY_FLAG_LOOP)!=0 && !triggered;
    bool pingpong=(m_flags&WAC_PLAY_TYPE_FLAG_PINGPONG)!=0;
    if (linear) {
        if (pingpong) { m_flags&=~WAC_PLAY_TYPE_FLAG_PINGPONG_UINT; pingpong=false; }
    } else if (!pingpong) { m_flags|=8; linear=true; }
    bool masterDelay=(m_flags&WAC_START_FLAG_DELAY_MASTER) && masterElapsed<masterLength && m_evalTime<end;
    bool localDelay=(m_flags&WAC_START_FLAG_DELAY_LOCAL) && localElapsed<localLength && m_evalTime<end;
    float eval=m_evalTime;
    if (PlayState!=eACPS_PLAYING) return 0;
    if (masterDelay) {
        masterElapsed+=step;
        if (masterElapsed>masterLength) eval+=bFMod(masterElapsed,masterLength);
        MasterDelayElapsed=(masterElapsed/scale)*0.0333333350718021392822265625f;
    } else if (localDelay) {
        localElapsed+=step;
        if (localElapsed>localLength) eval+=bFMod(localElapsed,localLength);
        LocalDelayElapsed=(localElapsed/scale)*0.0333333350718021392822265625f;
    } else if (linear) {
        if (m_flags&WAC_PLAY_FLAG_REVERSE) {
            eval-=step;
            if (eval<begin) {
                if (loop) { eval+=range; LocalDelayElapsed=0.0f; }
                else { eval=begin; done=1; }
            }
        } else {
            eval+=step;
            if (eval>end) {
                if (loop) { eval-=range; LocalDelayElapsed=0.0f; }
                else { eval=end; done=1; }
            }
        }
    } else if (pingpong) {
        switch (PlayDirection) {
        case eACPD_FWD:
            eval+=step;
            if (eval>end) {
                if (triggered) PlayState=eACPS_PAUSED;
                PlayDirection=eACPD_REV; eval=end-(eval-end);
            }
            break;
        case eACPD_REV:
            eval-=step;
            if (eval<begin) {
                if (triggered) PlayState=eACPS_PAUSED;
                PlayDirection=eACPD_FWD; eval=begin; LocalDelayElapsed=0.0f;
            }
            break;
        default: break;
        }
    }
    m_evalTime=eval;
    return done;
}
