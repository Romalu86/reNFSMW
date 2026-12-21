#include "../OldSoundTemplates.hpp"
#include <cmath>
#include "../../animation/AnimScene.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../../world/RaceParameters.hpp"
#include "../../world/VisualTreatment.h"
#include "../EAXSound.hpp"
#include "../../../bware/inc/bMath.hpp"
#include "../States/STATE_Base.hpp"
#include "../EAXCarState.hpp"
#include "../eaxcar.hpp"
#include "SFXCTL_Shifting.hpp"
#include "SFXCTL_Physics.hpp"
#include "../../Generated/Messages/MAIEngineRev.h"
extern int GameFlowSndState[15];

// PC TypeInfo 0x8ee724; all four original fields traced.
SndBase::TypeInfo SFXCTL_Physics::s_TypeInfo = {static_cast<int>(0x20000u), const_cast<char*>("SFXCTL_Physics"), &SFXCTL::s_TypeInfo, &SFXCTL_Physics::CreateObject};


SndBase::TypeInfo* SFXCTL_Physics::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_Physics::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8ee734; all four original fields traced.
SndBase::TypeInfo SFXCTL_AIPhysics::s_TypeInfo = {static_cast<int>(0x30000u), const_cast<char*>("SFXCTL_AIPhysics"), &SFXCTL_Physics::s_TypeInfo, &SFXCTL_AIPhysics::CreateObject};


SndBase::TypeInfo* SFXCTL_AIPhysics::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_AIPhysics::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8ee744; all four original fields traced.
SndBase::TypeInfo SFXCTL_TruckPhysics::s_TypeInfo = {static_cast<int>(0xc0000u), const_cast<char*>("SFXCTL_TruckPhysics"), &SFXCTL_AIPhysics::s_TypeInfo, &SFXCTL_TruckPhysics::CreateObject};


SndBase::TypeInfo* SFXCTL_TruckPhysics::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_TruckPhysics::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_AIPhysics::GetController(int index)
{
    return index == 0 ? 2 : -1;
}


void SFXCTL_AIPhysics::Destroy()
{

}


void SFXCTL_AIPhysics::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_pShiftCtl = static_cast<SFXCTL_Shifting*>(control); break;
    }
}


void SFXCTL_Physics::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
    m_pEAXCar->SetPhysicsCTLPtr(this);
}


void SFXCTL_AIPhysics::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
    m_pEAXCar->SetPhysicsCTLPtr(this);
}


#pragma optimize("s", on)
void SFXCTL_Physics::InitSFX()
{
    SFXCTL::InitSFX();
    fMaxPhysTRQ = GetPhysCar()->GetMaxEngineTorque();
    fMaxPhysRPM = GetPhysCar()->GetMaxRPM();
    fMinPhysRPM = GetPhysCar()->GetIdleRPM();
    float redline = GetPhysCar()->GetRedlineRPM();
    m_tHoldDecel = 0.0f;
    fRedLinePhysRPM = redline;
    RedLineRPM = (redline / fMaxPhysRPM) * 10000.0f;
    if (GetPhysCar()->GetAttributes()->TruckSndFX()) SetDMIX_Input(11, 0x7fff);
}
#pragma optimize("", on)


void SFXCTL_AIPhysics::InitSFX()
{
    SFXCTL_Physics::InitSFX();
    AIStateManager.Initialize(this);
    Zero60Time = 4.5f;
}


SFXCTL_Physics::~SFXCTL_Physics()
{
    if (mMsgRevEngine) Hermes::Handler::Destroy(mMsgRevEngine);
    if (mMsgRevOff) Hermes::Handler::Destroy(mMsgRevOff);
}


SFXCTL_AIPhysics::SFXCTL_AIPhysics()
{
    m_CurGear = static_cast<Gear>(2);
    m_LastGear = static_cast<Gear>(2);
    m_pShiftCtl = 0;
    m_DeltaRPM_LFO_Offset = 0.0f;
    m_AngleDeltaRPM_LFO = 0;
    DownShiftSameGearCount = 0;
    UpShiftSameGearCount = 0;
    SteadyVelocityFactor = 0.0f;
    IsDrifting = false;
    IsCornering = false;
}


SFXCTL_AIPhysics::~SFXCTL_AIPhysics()
{

}

extern RaceParameters TheRaceParameters;
static const float SND_AI_RPM_Lengths_FINE[9]={40.0f,40.0f,40.5f,21.0f,12.0f,6.5f,3.5999999046325684f,2.0f,1.0f};
static const float SND_AI_SHORT_TRACK_RPM_Lengths_FINE[9]={40.0f,40.0f,30.5f,12.5f,6.0f,3.5f,2.5999999046325684f,1.5f,1.0f};
static const float SND_AI_DRIFT_RPM_Lengths_FINE[9]={40.0f,40.0f,40.5f,21.0f,12.0f,7.5f,3.5999999046325684f,2.0f,1.0f};
static const float SND_AI_DOWNSHIFT_RPMS[9]={6000.0f,6000.0f,5700.0f,6200.0f,6650.0f,7000.0f,7300.0f,7400.0f,7500.0f};


float SFXCTL_AIPhysics::GenDeltaRPM()
{
    float RPM_LengthScale;
    if (TheRaceParameters.IsDriftRace()) {
        RPM_LengthScale=static_cast<float>(SND_AI_DRIFT_RPM_Lengths_FINE[static_cast<int>(m_CurGear)])*3.0f;
        RPM_LengthScale*=IsAccelerating?1.0f:1.5f;
    } else if (TheRaceParameters.IsShortTrackRace()) {
        RPM_LengthScale=static_cast<float>(SND_AI_SHORT_TRACK_RPM_Lengths_FINE[static_cast<int>(m_CurGear)])*4.0f;
        RPM_LengthScale*=IsAccelerating?1.0f:1.5f;
    } else {
        RPM_LengthScale=static_cast<float>(SND_AI_RPM_Lengths_FINE[static_cast<int>(m_CurGear)])*3.02f;
        RPM_LengthScale*=IsAccelerating?1.0f:2.5f;
    }
    float storedScale=static_cast<float>(RPM_LengthScale);
    if (static_cast<int>(m_CurGear)<=4) {
        const volatile float lfoFrequency=0.6666666865348816f;
        int angleDelta=static_cast<int>(static_cast<float>(SndBase::m_fDeltaTime)*lfoFrequency*-65535.0f);
        unsigned short wrapped=static_cast<unsigned short>(m_AngleDeltaRPM_LFO-angleDelta);
        m_AngleDeltaRPM_LFO=static_cast<unsigned short>(wrapped%65535);
        m_DeltaRPM_LFO_Offset=bSin(m_AngleDeltaRPM_LFO)*15.0f;
        RPM_LengthScale=(storedScale)*SteadyVelocityFactor;
    }
    return static_cast<float>(RPM_LengthScale*(static_cast<float>(SndBase::m_fDeltaTime)*33.333335876464844f));
}


void SFXCTL_AIPhysics::UpdateAccel(float t )
{
    float liveFactor=std::fabs(static_cast<float>(AIStateManager.AccelMonitor.AvgMonitor.GetValue()))*5.55555534362793f;
    float factor=static_cast<float>(liveFactor);
    if (!(liveFactor>0.1f)) factor=0.1f;
    else if (factor>=1.0f) factor=1.0f;
    SteadyVelocityFactor=factor;
    if (m_pShiftCtl->IsActive()) return;
    if (GetPhysCar()->GetNitroFlag()) { IsAccelerating=true; return; }
    IsAccelerating=AIStateManager.GetState()==SND_AI_STATE_ACCEL;
}


void SFXCTL_AIPhysics::UpdateTorque(float t )
{
    if (IsAccelerating)
        PhysicsTRQ = smooth(PhysicsTRQ, 100.0f, 50.0f);
    else
        PhysicsTRQ = smooth(PhysicsTRQ, 0.0f, 50.0f);
}


Gear SFXCTL_AIPhysics::SuggestGear()
{
    float PercentOfMaxSpeed=GetPhysCar()->GetVelocityMagnitude();
    PercentOfMaxSpeed*=0.01f;
    int GearNumber=static_cast<int>(PercentOfMaxSpeed*9.760000228881836f);
    int topGear=GetPhysCar()->GetTopGear();
    if (GearNumber<=2) GearNumber=2;
    if (topGear<GearNumber) GearNumber=topGear;
    return static_cast<Gear>(GearNumber);
}


void SFXCTL_AIPhysics::UpdateGear()
{
    if (static_cast<int>(GetPhysCar()->GetGear())==0) { m_CurGear=static_cast<Gear>(2); return; }
    Gear SuggestedGear=SuggestGear();
    int GearDiff=static_cast<int>(m_CurGear)-static_cast<int>(SuggestedGear);
    if (GearDiff>=2 || GearDiff<=-2) {
        m_CurGear=SuggestGear();
        m_LastGear=m_CurGear;
    }
    if (PhysicsRPM>9300.0f) {
        int gear=static_cast<int>(SuggestGear());
        if (gear<=3) gear=3; else if (gear>7) gear=7;
        m_CurGear=static_cast<Gear>(gear);
        TargetRPMOffset=g_pEAXSound->Random(700.0f);
        UpShiftSameGearCount=0;
        m_LastGear=static_cast<Gear>(static_cast<int>(m_CurGear)-1);
    } else {
        if (!(PhysicsRPM<SND_AI_DOWNSHIFT_RPMS[static_cast<int>(m_CurGear)])) return;
        if (static_cast<int>(m_CurGear)<=2) return;
        m_CurGear=SuggestGear();
        if (m_CurGear==m_LastGear) ++DownShiftSameGearCount;
        else DownShiftSameGearCount=0;
        if (static_cast<int>(m_CurGear)==2 && m_pEAXCar->GetVelocityMagnitudeMPH()>10.0f) m_CurGear=static_cast<Gear>(3);
        m_LastGear=static_cast<Gear>(static_cast<int>(m_CurGear)+1);
    }
}


void SFXCTL_AIPhysics::UpdateParams(float t)
{
    SFXCTL::UpdateParams(t);
    AIStateManager.Update(t);
    IsCornering=AIStateManager.GetState()==SND_AI_STATE_CORNER_LEFT || AIStateManager.GetState()==SND_AI_STATE_CORNER_RIGHT;
    m_fDeltaDesiredSpeed.Record(GetPhysCar()->GetDriver()->GetThrottle()*100.0f);
    m_fDeltaDesiredSpeed.Recalculate();
    m_OldThrottle=m_fThrottle;
    m_fDeltaRPM=GenDeltaRPM();
    UpdateAccel(t);
    m_fThrottle=static_cast<int>(IsAccelerating)*100.0f;
    UpdateRPM(t);
    UpdateTorque(t);
    m_LastGear=m_CurGear;
    UpdateGear();
    m_LastGear=m_CurGear;
    UpdateGear();
    if (INIS::Get() && INIS::Get()->IsPlaying()) {
        if (INIS::Get()->GetAnimScene()) {
            UpdateNIS(INIS::Get()->GetAnimScene()->GetTimeElapsed(),0.0f);
            return;
        }
    } else if (GameFlowSndState[3]) {
        UpdateNIS(0.0f,t);
        return;
    }
    m_pEAXCar->SetPhysTRQ(PhysicsTRQ);
    m_pEAXCar->SetPhysRPM(PhysicsRPM);
    m_pEAXCar->SetIsAccelerating(static_cast<float>(IsAccelerating));
    m_pEAXCar->SetCurGear(m_CurGear);
    m_pEAXCar->SetThrottle(m_fThrottle);
    GetPhysCar()->SetVisualRPM(m_pEAXCar->GetFinalAudioRPM());
}


void SFXCTL_Physics::UpdateMixerOutputs()
{
    const volatile float mixerScale=32767.0f;
    int TargeVal;
    TargeVal=static_cast<int>(std::fabs(static_cast<float>(GetPhysCar()->GetVelocityMagnitudeMPH()))*0.03333333507180214f*mixerScale);
    if (TargeVal<=0) TargeVal=0; else if (TargeVal>32767) TargeVal=32767;
    SetDMIX_Input(0,TargeVal);
    TargeVal=static_cast<int>(std::fabs(static_cast<float>(GetPhysCar()->GetVelocityMagnitudeMPH()))*0.01666666753590107f*mixerScale);
    if (TargeVal<=0) TargeVal=0; else if (TargeVal>32767) TargeVal=32767;
    SetDMIX_Input(1,TargeVal);
    TargeVal=static_cast<int>(std::fabs(static_cast<float>(GetPhysCar()->GetVelocityMagnitudeMPH()))*0.009999999776482582f*mixerScale);
    if (TargeVal<=0) TargeVal=0; else if (TargeVal>32767) TargeVal=32767;
    SetDMIX_Input(2,TargeVal);
    TargeVal=static_cast<int>(std::fabs(static_cast<float>(GetPhysCar()->GetVelocityMagnitudeMPH()))*0.0071428571827709675f*mixerScale);
    if (TargeVal<=0) TargeVal=0; else if (TargeVal>32767) TargeVal=32767;
    SetDMIX_Input(3,TargeVal);
    TargeVal=static_cast<int>((10000.0f-m_pEAXCar->GetPhysRPM())*0.00011111111234640703f*mixerScale);
    if (TargeVal<=0) TargeVal=0; else if (TargeVal>32767) TargeVal=32767;
    SetDMIX_Input(4,TargeVal);
    SetDMIX_Input(10,IsAccelerating?32767:0);
    SetDMIX_Input(5,static_cast<int>(static_cast<float>(GetPhysCar()->GetWheelsOnGround())*32767.0f));
    switch (m_pEAXCar->GetPOV()) {
    case 1: TargeVal=4000; break;
    case 2: case 3: case 4: case 5: case 6: TargeVal=32767; break;
    default: TargeVal=0; break;
    }
    int previous=GetDMIX_InputValue(6);
    if (TargeVal>previous+16383) TargeVal=previous+16383;
    else if (TargeVal<previous-16383) TargeVal=previous-16383;
    SetDMIX_Input(6,TargeVal);
    SetDMIX_Input(8,0);
    SetDMIX_Input(7,0);
}


void SFXCTL_AIPhysics::UpdateRPM(float t )
{
    if (!m_pShiftCtl->IsActive()) {
        if (IsAccelerating) {
            if (AIStateManager.AccelMonitor.AvgMonitor.GetValue() < 1.0f &&
                m_pEAXCar->GetVelocityMagnitudeMPH() < 5.0f) {
                PhysicsRPM = smooth(PhysicsRPM, 9000.0f, m_fDeltaRPM);
                return;
            }
            PhysicsRPM = smooth(PhysicsRPM, 10000.0f, m_fDeltaRPM);
            return;
        }
        if (m_pEAXCar->GetVelocityMagnitudeMPH() < 3.0f) {
            PhysicsRPM = smooth(PhysicsRPM, 1000.0f, 50.0f);
            return;
        }
        PhysicsRPM = smooth(PhysicsRPM, 4000.0f, m_fDeltaRPM);
        return;
    }
    const int shiftState = static_cast<int>(m_pShiftCtl->eShiftState);
    if (shiftState == 4 || shiftState == 5 || shiftState == 6 || shiftState == 7) {
        PhysicsRPM = 8000.0f;
        return;
    }
    if (fMaxPhysRPM != 0.0f) {
        PhysicsRPM = static_cast<float>((static_cast<float>(3000.0f) / fMaxPhysRPM *
                      10000.0f + TargetRPMOffset) + 100.0f);
    }
}

// PC 004C8740; R24 independent native audit in evidence.
void SFXCTL_Physics::UpdateParams(float t)
{
    SFXCTL::UpdateParams(t);
    m_LastGear = m_CurGear;
    m_CurGear = GetPhysCar()->GetGear();
    m_OldThrottle = m_fThrottle;
    if (GetPhysCar()->mControlSource == Sound::CONTROL_AI) {
        m_fDeltaDesiredSpeed.Record(GetPhysCar()->mDesiredSpeed - m_OldDesiredSpeed);
        m_OldDesiredSpeed = GetPhysCar()->mDesiredSpeed;
        m_fDeltaDesiredSpeed.Recalculate();
        if (m_fDeltaDesiredSpeed.GetValue() > -1.0f && m_tHoldDecel < 0.0f) {
            m_fThrottle = smooth(m_fThrottle, 100.0f, 50.0f);
        } else {
            if (m_fDeltaDesiredSpeed.GetValue() < 0.0f) m_tHoldDecel = 0.5f;
            m_tHoldDecel = static_cast<float>(static_cast<long double>(m_tHoldDecel) - t);
            const long double nativeThrottleUp = static_cast<long double>(m_fThrottle) + 50.0f;
            if (0.0f > nativeThrottleUp) m_fThrottle = static_cast<float>(nativeThrottleUp);
            else {
                const long double nativeThrottleDown = static_cast<long double>(m_fThrottle) - 50.0f;
                if (0.0f < nativeThrottleDown) m_fThrottle = static_cast<float>(nativeThrottleDown);
                else m_fThrottle = 0.0f;
            }
        }
    } else {
        m_fThrottle = GetPhysCar()->GetDriver()->GetThrottle() * 100.0f;
    }
    if (m_fThrottle > 30.0f) {
        if (!IsCarAccelerating()) {
            IsAccelerating = true;
            t_Last_Accel = m_pEAXCar->GetCurTime();
        }
    } else if (IsCarAccelerating()) {
        IsAccelerating = false;
        t_Last_Deccel = m_pEAXCar->GetCurTime();
    }
    const long double nativeTorqueUp = static_cast<long double>(PhysicsTRQ) + 100.0f;
    if (m_fThrottle > nativeTorqueUp) PhysicsTRQ = static_cast<float>(nativeTorqueUp);
    else {
        const long double nativeTorqueDown = static_cast<long double>(PhysicsTRQ) - 100.0f;
        if (m_fThrottle < nativeTorqueDown) PhysicsTRQ = static_cast<float>(nativeTorqueDown);
        else PhysicsTRQ = m_fThrottle;
    }
    const float nativeRPMInput = GetPhysCar()->mEngine.mRPMPct;
    float remapped_rpm = nativeRPMInput;
    if (m_pStateBase->m_eStateType == eMM_PLAYERCAR) {
        mRPMCurve = reinterpret_cast<bMatrix4*>(&m_pEAXCar->GetAttributes().PhysicsRPM_Map());
        if (mRPMCurve) remapped_rpm = GetValueFromSpline(nativeRPMInput, mRPMCurve);
    }
    PhysicsRPM = static_cast<float>((remapped_rpm) * 9000.0f + 1000.0f);
    if (INIS::Get() && INIS::Get()->IsPlaying()) {
        if (INIS::Get()->GetAnimScene()) {
            UpdateNIS(INIS::Get()->GetAnimScene()->GetTimeElapsed(), 0.0f);
            return;
        }
    } else if (GameFlowSndState[3] && m_pStateBase->m_eStateType == eMM_AIRACECAR) {
        UpdateNIS(0.0f, t);
        return;
    }
    m_pEAXCar->SetPhysTRQ(PhysicsTRQ);
    m_pEAXCar->SetPhysRPM(PhysicsRPM);
    m_pEAXCar->SetIsAccelerating(static_cast<float>(IsAccelerating));
    m_pEAXCar->SetCurGear(m_CurGear);
    m_pEAXCar->SetThrottle(m_fThrottle);
}

// R25 complete PC reconstruction; see lane/evidence audit.
SFXCTL_Physics::SFXCTL_Physics()
    : m_fDeltaDesiredSpeed(2),
      mMsgRevEngine(Hermes::Handler::PcCreateMember<MAIEngineRev>(this, &SFXCTL_Physics::MsgRevEngine, UCrc32("QRev"), 0)),
      mMsgRevOff(Hermes::Handler::PcCreateMember<MAIEngineRev>(this, &SFXCTL_Physics::MsgRevOff, UCrc32("RevOFF"), 0))
{
    m_fDeltaDesiredSpeed.Flush(0.0f);
    m_CurGear = static_cast<Gear>(1);
    m_LastGear = static_cast<Gear>(1);
    eCurNisRevingState = static_cast<NIS_ENGINE_REVING_STATE>(1);
    m_OldThrottle = 0.0f;
    m_fThrottle = 0.0f;
    IsAccelerating = false;
    PhysicsRPM = 1000.0f;
    PhysicsTRQ = 0.0f;
    fMaxPhysTRQ = 0.0f;
    bPlayerEngEnable = false;
    NISRevingEnabled = false;
    RevFramesRemaining = 0;
    NISRPM = 1000.0f;
    NISTRQ = 0.0f;
    mRPMCurve = 0;
    PattternPlay = false;
    PatternNumber = 0;
    TimeIntoRev = 0.0f;
    fMaxPhysRPM = 10000.0f;
    CarID = -1;
}

// R25 complete PC reconstruction; see lane/evidence audit.
SndBase* SFXCTL_Physics::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_Physics;
}

SndBase* SFXCTL_AIPhysics::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_AIPhysics;
}

SndBase* SFXCTL_TruckPhysics::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_TruckPhysics;
}
