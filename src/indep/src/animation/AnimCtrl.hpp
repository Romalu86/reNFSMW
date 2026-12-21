#pragma once
#include "AnimPart.hpp"
#include "../eagl4anim/FnAnim.h"
struct bMatrix4;
class CAnimCtrl : public bTNode<CAnimCtrl> {
public:
    enum eAC_PlaybackDirection { eACPD_ERROR=-1,eACPD_FWD=0,eACPD_REV=1 };
    enum eAC_StartType { eACST_ERROR=-1,eACST_IMMEDIATE=0,eACST_TRIGGERED=1 };
    enum eAC_PlayState { eACPS_ERROR=-1,eACPS_STOPPED=0,eACPS_PLAYING=1,eACPS_PAUSED=2 };
    CAnimCtrl();
    ~CAnimCtrl();
    static void* operator new(std::size_t,const char*);
    static void operator delete(void*);
    static void operator delete(void* memory, const char*) noexcept { operator delete(memory); }
    void Init();
    void Purge();
    void Clear();
    void Cleanup();
    void SetLoopRange(unsigned int,unsigned int);
    EAGL4Anim::FnAnim* GetFnAnim(int dof) { return m_pFnAnim[dof]; }
    int CreateFnAnim(EAGL4Anim::AnimMemoryMap*,int);
    int CreateFnAnimFromBank(EAGL4Anim::AnimBank*,int,int);
    int CreateFnAnimFromNamehash(unsigned int,int);
    void UpdateAnim();
    void AdvanceAnim();
    int AdvanceAnimTime(float);
    void JumpToEnd();
    int UpdateAnimPose(bool);
    void PredictPositionAtTime(float,bMatrix4*);
    CAnimPart* GetAnimPart() { return &m_animPart; }
    unsigned int GetNameHash();
    void SetNameHash(unsigned int hash) { m_NameHash=hash; }
    unsigned int GetFlags() { return m_flags; }
    unsigned int IsCyclic();
    unsigned int IsHalted();
    int IsPlaying() { return PlayState==eACPS_PLAYING; }
    int IsStopped();
    int IsPaused();
    int IsDone();
    void SetDone();
    int IsMirror();
    void SetFlags(int flags) { m_flags|=flags; }
    void ClearFlags(int);
    void XorFlags(int);
    void HaltAnim() { m_flags|=8; }
    int GetCurIntFrame();
    float GetCurFloatFrame();
    float GetLength();
    int GetNumFrames();
    int GetStartTime();
    void SetStartTime(int);
    float GetTimeScale() { return m_timeScale; }
    void SetTimeScale(float scale) { m_timeScale=scale; }
    float GetMasterDelayTime();
    void SetMasterDelayTime(float delay) { m_masterDelayTime=delay; m_flags|=0x80; }
    float GetLocalDelayTime();
    void SetLocalDelayTime(float);
    float GetAnimLength() { return m_animLength; }
    float GetAnimLengthInSeconds();
    float GetEvalTime() { return m_evalTime; }
    void SetEvalTime(float time) { m_evalTime=time; }
    float GetEvalTimeInSeconds() { return (m_evalTime/m_timeScale)*0.0333333350718021392822265625f; }
    void SetEvalTimeInSeconds(float);
    void SetPlay();
    int GetAllocated() { return m_isAllocated; }
    void SetAllocated() { m_isAllocated=1; }
    void GetFlagString(unsigned int,char*,int);
    eAC_PlaybackDirection PlayDirection;
    eAC_StartType StartType;
    eAC_PlayState PlayState;
    float MasterDelayElapsed;
    float LocalDelayElapsed;
private:
    unsigned int m_NameHash;
    CAnimPart m_animPart;
    unsigned int m_flags;
    int m_loop_range_start;
    int m_loop_range_end;
    float m_f_loop_start;
    float m_f_loop_end;
    EAGL4Anim::FnAnim* m_pFnAnim[4];
    float m_fframe;
    int m_startTime;
    float m_timeScale;
    float m_animLength;
    float m_evalTime;
    float m_masterDelayTime;
    float m_localDelayTime;
    float m_evalTimeStamp;
    unsigned int m_eFrameCounterTimeStamp;
    int m_isAllocated;
};
void InitAnimCtrls();
void CloseAnimCtrls();

inline void CAnimCtrl::SetEvalTimeInSeconds(float seconds) { m_evalTime=(seconds*m_timeScale)*30.0f; }

#include "../../bware/inc/bSlotPool.hpp"

extern SlotPool* AnimCtrlSlotPool;

enum AnimCtrlAllocation { AllocateAnimCtrl };
inline void* operator new(std::size_t,AnimCtrlAllocation)
{
    return bOMalloc(AnimCtrlSlotPool);
}

__forceinline void DestroyAnimCtrl(CAnimCtrl* controller)
{
    if (controller) {
        controller->~CAnimCtrl();
        bFree(AnimCtrlSlotPool,controller);
    }
}
