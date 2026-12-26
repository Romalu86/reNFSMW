#include "EAXAIUtils.hpp"
#include "SFXCTL/SFXCTL_Physics.hpp"
#include "EAXCarState.hpp"
#include <cmath>

static const float MIN_StateSustainTime[7] = {1.0f,1.0f,1.0f,1.0f,0.5f,0.5f,0.5f};

SndAITrigger::SndAITrigger()
{
    m_fThreshold = 0.0f;
    CurSustain = -1.0f;
    t_fSustain = 0.0f;
    m_fAutoTrigger = 0.0f;
    t_TriggerLength = 0.0f;
    bTrigger = false;
    CurTriggerLength = -1.0f;
    CurValue = -1.0f;
    fSign = 1.0f;
}

SndAITrigger::~SndAITrigger()
{

}

void SndAITrigger::Initialize(int AvgSize)
{
    AvgMonitor.Init(AvgSize);
    AvgMonitor.Reset(0.0f);
    CurSustain = t_fSustain;
}

void SndAITrigger::BeginTrigger()
{
    float length = t_TriggerLength;
    bTrigger = true;
    CurTriggerLength = length;
}

void SndAITrigger::EndTrigger()
{
    float sustain = t_fSustain;
    bTrigger = false;
    CurSustain = sustain;
}

void SndAITrigger::Update(float UpdateVal, float time)
{
    AvgMonitor.Record(UpdateVal);
    AvgMonitor.Recalculate();
    CurValue = AvgMonitor.GetValue();
    if (!bTrigger) {
        if (fSign * CurValue > fSign * m_fAutoTrigger) {
            BeginTrigger();
            return;
        }
        if (fSign * CurValue > fSign * m_fThreshold) {
            CurSustain -= time;
            if (CurSustain < 0.0f) BeginTrigger();
            return;
        }
        CurSustain = t_fSustain;
        return;
    }
    if (fSign * CurValue > fSign * m_fThreshold) {
        CurTriggerLength = t_TriggerLength;
    } else {
        CurTriggerLength -= time;
        if (CurTriggerLength < 0.0f) EndTrigger();
    }
}

SndAIStateManager::SndAIStateManager()
{
    bTransition = false;
    CurState = SND_AI_STATE_UNKNOWN;
    PrevState = SND_AI_STATE_UNKNOWN;
    m_tLastSwitch = 0.0f;
    m_pPhysicsCTL = 0;
}

SndAIStateManager::~SndAIStateManager()
{

}

void SndAIStateManager::Initialize(SFXCTL_Physics* control)
{
    m_pPhysicsCTL = control;
    SteeringMonitorLeft.m_fThreshold = 1.0f;
    SteeringMonitorLeft.m_fAutoTrigger = 3.0f;
    SteeringMonitorLeft.t_fSustain = 0.5f;
    SteeringMonitorLeft.t_TriggerLength = 0.5f;
    SteeringMonitorLeft.fSign = 1.0f;
    SteeringMonitorLeft.Initialize(15);
    SteeringMonitorRight.m_fThreshold = -1.0f;
    SteeringMonitorRight.m_fAutoTrigger = -3.0f;
    SteeringMonitorRight.t_fSustain = 0.5f;
    SteeringMonitorRight.t_TriggerLength = 0.5f;
    SteeringMonitorRight.fSign = -1.0f;
    SteeringMonitorRight.Initialize(15);
    AccelMonitor.m_fThreshold = 0.0f;
    AccelMonitor.m_fAutoTrigger = 1.0f;
    AccelMonitor.t_fSustain = 0.4f;
    AccelMonitor.t_TriggerLength = 0.5f;
    AccelMonitor.fSign = 1.0f;
    AccelMonitor.Initialize(3);
    DeccelMonitor.m_fThreshold = -0.1f;
    DeccelMonitor.m_fAutoTrigger = -1.0f;
    DeccelMonitor.t_fSustain = 0.1f;
    DeccelMonitor.t_TriggerLength = 0.5f;
    DeccelMonitor.fSign = -1.0f;
    DeccelMonitor.Initialize(3);
    ThrottleMonitor.m_fThreshold = 80.0f;
    ThrottleMonitor.m_fAutoTrigger = 30.0f;
    ThrottleMonitor.t_fSustain = 0.2f;
    ThrottleMonitor.t_TriggerLength = 0.5f;
    ThrottleMonitor.fSign = -1.0f;
    ThrottleMonitor.Initialize(2);
}

void SndAIStateManager::SwitchState(SND_AI_STATE NewState)
{
    SND_AI_STATE previous = CurState;
    m_tLastSwitch = SndBase::m_fRunningTime;
    PrevState = previous;
    CurState = NewState;
    bTransition = true;
}

void SndAIStateManager::GeneratePotentialStates(bool* ArrayList)
{
    ArrayList[SND_AI_STATE_PRERACE] = false;
    ArrayList[SND_AI_STATE_IDLE] = m_pPhysicsCTL->GetPhysCar()->GetVelocityMagnitudeMPH() < 5.0f;
    ArrayList[SND_AI_STATE_ACCEL] = AccelMonitor.IsTriggering();
    ArrayList[SND_AI_STATE_DECEL] = DeccelMonitor.IsTriggering();
    ArrayList[SND_AI_STATE_CORNER_LEFT] = DeccelMonitor.IsTriggering() && SteeringMonitorLeft.IsTriggering();
    ArrayList[SND_AI_STATE_CORNER_RIGHT] = DeccelMonitor.IsTriggering() && SteeringMonitorRight.IsTriggering();
}

void SndAIStateManager::UpdateState(float time )
{
    bool possible[MAX_NUM_SND_AI_STATE];
    bTransition = false;
    GeneratePotentialStates(possible);
    switch (CurState) {
    case SND_AI_STATE_UNKNOWN:
        SwitchState(possible[SND_AI_STATE_PRERACE] ? SND_AI_STATE_PRERACE : SND_AI_STATE_ACCEL);
        break;
    case SND_AI_STATE_PRERACE:
        if (!possible[SND_AI_STATE_PRERACE]) SwitchState(SND_AI_STATE_ACCEL);
        break;
    case SND_AI_STATE_IDLE:
        if (possible[SND_AI_STATE_ACCEL]) SwitchState(SND_AI_STATE_ACCEL);
        break;
    case SND_AI_STATE_ACCEL:
        if (m_tLastSwitch > SndBase::m_fRunningTime - MIN_StateSustainTime[CurState]) break;
        if (possible[SND_AI_STATE_CORNER_LEFT]) SwitchState(SND_AI_STATE_CORNER_LEFT);
        else if (possible[SND_AI_STATE_CORNER_RIGHT]) SwitchState(SND_AI_STATE_CORNER_RIGHT);
        else if (possible[SND_AI_STATE_DECEL]) SwitchState(SND_AI_STATE_DECEL);
        else if (possible[SND_AI_STATE_IDLE]) SwitchState(SND_AI_STATE_IDLE);
        break;
    case SND_AI_STATE_DECEL:
        if (m_tLastSwitch > SndBase::m_fRunningTime - MIN_StateSustainTime[CurState]) break;
        if (possible[SND_AI_STATE_CORNER_LEFT]) SwitchState(SND_AI_STATE_CORNER_LEFT);
        else if (possible[SND_AI_STATE_CORNER_RIGHT]) SwitchState(SND_AI_STATE_CORNER_RIGHT);
        else if (possible[SND_AI_STATE_ACCEL] && !possible[SND_AI_STATE_DECEL]) SwitchState(SND_AI_STATE_ACCEL);
        break;
    case SND_AI_STATE_CORNER_LEFT:
    case SND_AI_STATE_CORNER_RIGHT:
        if (m_tLastSwitch > SndBase::m_fRunningTime - MIN_StateSustainTime[CurState]) break;
        if (possible[SND_AI_STATE_ACCEL] && !possible[SND_AI_STATE_DECEL]) SwitchState(SND_AI_STATE_ACCEL);
        else if (possible[SND_AI_STATE_DECEL]) SwitchState(SND_AI_STATE_DECEL);
        break;
    default:
        break;
    }
}

void SndAIStateManager::Update(float time)
{
    float steering = static_cast<float>(m_pPhysicsCTL->GetPhysCar()->mSteering) * 0.005493248f;
    if (steering > 180.0f) steering -= 360.0f;
    SteeringMonitorLeft.Update(steering, time);
    SteeringMonitorRight.Update(steering, time);
    EAX_CarState* car = m_pPhysicsCTL->GetPhysCar();
    float oldX = car->mVel1.x;
    float oldY = car->mVel1.y;
    float oldZ = car->mVel1.z;
    AccelMonitor.Update(car->GetVelocityMagnitude() - std::sqrt((oldY * oldY + oldZ * oldZ) + oldX * oldX), time);
    car = m_pPhysicsCTL->GetPhysCar();
    oldX = car->mVel1.x;
    oldY = car->mVel1.y;
    oldZ = car->mVel1.z;
    DeccelMonitor.Update(car->GetVelocityMagnitude() - std::sqrt((oldX * oldX + oldY * oldY) + oldZ * oldZ), time);
    ThrottleMonitor.Update(m_pPhysicsCTL->m_fThrottle, time);
    UpdateState(time);
}
