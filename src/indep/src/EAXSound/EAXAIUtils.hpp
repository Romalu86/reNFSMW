#pragma once
#include "AudioMemBase.hpp"
#include "../Misc/Table.hpp"
enum SND_AI_STATE {
    SND_AI_STATE_UNKNOWN=0, SND_AI_STATE_PRERACE=1, SND_AI_STATE_IDLE=2,
    SND_AI_STATE_ACCEL=3, SND_AI_STATE_DECEL=4, SND_AI_STATE_CORNER_LEFT=5,
    SND_AI_STATE_CORNER_RIGHT=6, MAX_NUM_SND_AI_STATE=7
};
class SndAITrigger {
public:
    SndAITrigger();
    ~SndAITrigger();
    void Initialize(int AvgSize);
    bool IsTriggering();
    void Update(float UpdateVal, float time);
    void BeginTrigger();
    void EndTrigger();
    float m_fThreshold, m_fAutoTrigger, t_fSustain, t_TriggerLength, fSign;
    Average AvgMonitor;
private:
    bool bTrigger;
    float CurSustain, CurTriggerLength, CurValue;
};
class SFXCTL_Physics;
class SndAIStateManager : public AudioMemBase {
public:
    SndAIStateManager();
    ~SndAIStateManager() ;
    SND_AI_STATE GetState();
    void Initialize(SFXCTL_Physics* control);
    void Update(float time);
    void UpdateState(float time);
    SndAITrigger SteeringMonitorLeft, SteeringMonitorRight, AccelMonitor, DeccelMonitor, ThrottleMonitor;
private:
    void SwitchState(SND_AI_STATE NewState);
    void GeneratePotentialStates(bool* ArrayList);
    SFXCTL_Physics* m_pPhysicsCTL;
    SND_AI_STATE CurState, PrevState;
    bool bTransition;
    float m_tLastSwitch;
};

inline bool SndAITrigger::IsTriggering()
{
    return bTrigger != 0;
}

inline SND_AI_STATE SndAIStateManager::GetState()
{
    return CurState;
}
