#pragma once
#include "AnimPart.hpp"
#include "../eagl4anim/FnAnim.h"
struct bMatrix4;
class CWorldAnimCtrl : public bTNode<CWorldAnimCtrl> {
public:
    enum eAC_PlaybackDirection { eACPD_ERROR=-1,eACPD_FWD=0,eACPD_REV=1 };
    enum eAC_StartType { eACST_ERROR=-1,eACST_IMMEDIATE=0,eACST_TRIGGERED=1 };
    enum eAC_PlayState { eACPS_ERROR=-1,eACPS_STOPPED=0,eACPS_PLAYING=1,eACPS_PAUSED=2 };
    CWorldAnimCtrl();
    ~CWorldAnimCtrl();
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
    void JumpToEndForTrigger();
    void JumpToBeginForTrigger();
    void ApplySpeedModifier(float);
    float GetLoopRangeScaledStart();
    float GetLoopRangeScaledEnd();
    float GetEffectiveTimeScale() { return m_timeScale*m_f_speed_modifier; }
    bool IsCurrentlyDelayingBeforeWorldStart();
    bool IsCurrentlyDelayingBetweenLoops();
    int UpdateAnimPose();
    void PredictPositionAtTime(float,bMatrix4*);
    CAnimPart* GetAnimPart() { return &m_animPart; }
    unsigned int GetNameHash();
    void SetNameHash(unsigned int hash) { m_NameHash=hash; }
    unsigned int GetFlags();
    int IsPlaying() { return PlayState==eACPS_PLAYING; }
    int IsStopped();
    int IsPaused();
    void SetFlags(int flags) { m_flags|=flags; }
    void ClearFlags(int flags) { m_flags&=~flags; }
    void XorFlags(int);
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
    void SetLocalDelayTime(float delay) { m_localDelayTime=delay; m_flags|=0x100; }
    float GetAnimLength() { return m_animLength; }
    float GetAnimLengthInSeconds();
    float GetEvalTime() { return m_evalTime; }
    void SetEvalTime(float);
    float GetEvalTimeInSeconds() { return (m_evalTime*0.0333333350718021392822265625f)/(m_timeScale*m_f_speed_modifier); }
    void SetEvalTimeInSeconds(float);
    void Play() { PlayState=eACPS_PLAYING; }
    void Stop() { PlayState=eACPS_STOPPED; m_evalTime=0.0f; }
    void Pause() { PlayState=eACPS_PAUSED; }
    void DoSnapshot(class ReplaySnapshot*);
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
    float m_f_speed_modifier;
    EAGL4Anim::FnAnim* m_pFnAnim[4];
    float m_fframe;
    int m_startTime;
    float m_timeScale;
    float m_animLength;
    float m_evalTime;
    float m_masterDelayTime;
    float m_localDelayTime;
    int m_isAllocated;
};
int GetMaxNumWorldAnimCtrls();

inline float CWorldAnimCtrl::GetAnimLengthInSeconds() { return (m_animLength*0.0333333350718021392822265625f)/(m_timeScale*m_f_speed_modifier); }

inline void CWorldAnimCtrl::SetEvalTimeInSeconds(float seconds) { m_evalTime=((m_timeScale*m_f_speed_modifier)*seconds)*30.0f; }

inline void CWorldAnimCtrl::ApplySpeedModifier(float speed) { m_f_speed_modifier=speed; }

inline void CWorldAnimCtrl::JumpToBeginForTrigger() { m_evalTime=0.0f; PlayState=eACPS_PAUSED; PlayDirection=eACPD_FWD; }

inline void CWorldAnimCtrl::JumpToEndForTrigger() { m_evalTime=m_animLength; PlayState=eACPS_PAUSED; PlayDirection=eACPD_REV; }

inline void CWorldAnimCtrl::SetLoopRange(unsigned int start,unsigned int end)
{
    m_flags|=0x40; m_loop_range_start=start; m_loop_range_end=end;
}
