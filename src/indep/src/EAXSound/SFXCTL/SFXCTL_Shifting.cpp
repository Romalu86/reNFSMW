#include "../../Misc/Table.hpp"
#include "../eaxcar.hpp"
#include "SFXCTL_Physics.hpp"
#include "SFXCTL_Engine.hpp"
#include "SFXCTL_Shifting.hpp"
#include "../EAXCarState.hpp"
#include <cmath>

// Original global record, FDR9/0x00A9C028. Its header placement remains
// unproved; this consumer declaration retains the original name and fields.
struct stShiftPair { short RPM; short Time; };
static_assert(sizeof(stShiftPair) == 4, "PC shift pair");

// PC TypeInfo 0x8ee6c8; all four original fields traced.
SndBase::TypeInfo SFXCTL_Shifting::s_TypeInfo = {static_cast<int>(0x20020u), const_cast<char*>("SFXCTL_Shifting"), &SFXCTL::s_TypeInfo, &SFXCTL_Shifting::CreateObject};


SndBase::TypeInfo* SFXCTL_Shifting::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_Shifting::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8ee6d8; all four original fields traced.
SndBase::TypeInfo SFXCTL_AIShifting::s_TypeInfo = {static_cast<int>(0x30020u), const_cast<char*>("SFXCTL_AIShifting"), &SFXCTL_Shifting::s_TypeInfo, &SFXCTL_AIShifting::CreateObject};


SndBase::TypeInfo* SFXCTL_AIShifting::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_AIShifting::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_Shifting::GetController(int index)
{
    return index == 0 ? 4 : -1;
}


void SFXCTL_Shifting::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 4: m_pEngineCtl = static_cast<SFXCTL_Engine*>(control); break;
    }
}


float SFXCTL_Shifting::GetShiftingRPM()
{
    return m_InterpShiftRPM.GetValue();
}


float SFXCTL_Shifting::GetShiftingTRQ()
{
    return m_InterpShiftTorque.GetValue();
}


float SFXCTL_Shifting::GetShiftingVOL()
{
    return m_InterpShiftVol.GetValue();
}


Gear SFXCTL_Shifting::GetCurGear()
{
    return m_pEngineCtl->m_pPhysicsCtl->m_CurGear;
}


Gear SFXCTL_Shifting::GetLastGear()
{
    return m_pEngineCtl->m_pPhysicsCtl->m_LastGear;
}


void SFXCTL_Shifting::SetupGraph(int rpm )
{

}


void SFXCTL_Shifting::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
    m_UGL = m_pEAXCar->m_TransmissionUGL;
    m_pShiftingPatternData = &m_pEAXCar->GetShiftInfo();
    m_nPostShiftFXLevel = static_cast<int>(m_UGL) % 2;
}


void SFXCTL_Shifting::InitSFX()
{
    m_VOL_LFO_AMP = 0;
    m_VOL_LFO_FRQ = 0;
    m_TRQ_LFO_AMP = 0;
    m_TRQ_LFO_FRQ = 0;
    m_RPM_LFO_AMP = 0;
    m_RPM_LFO_FRQ = 0;
    eShiftState = static_cast<SHIFT_STAGE>(0);
    eShiftStageChanged = static_cast<SHIFT_STAGE>(0);
    eShift_LFO = static_cast<FX_POST_SHIFT_LFO>(0);
    m_bPendingNeedShiftSound = false;
    m_bShouldBeWhining = false;
    m_bBrakePedalMashed = false;
    ShiftType = static_cast<AEMS_SHIFTING_SAMPLES>(1);
    tShiftDelay = 0.0f;
    t_Last_Shift = 0.0f;
    m_nPostShiftFXLevel = 0;
    m_bNeed_DeccelSnd = false;
    m_bNeed_AccelSnd = false;
    m_timeBrakeLastMashed = Timer(0);
}


void SFXCTL_Shifting::UpdateMixerOutputs()
{
    GetOutputBlockPtr()[0]=(eShiftState==static_cast<SHIFT_STAGE>(1)) ? 32767 : 0;
    GetOutputBlockPtr()[1]=(eShiftStageChanged==static_cast<SHIFT_STAGE>(2)) ? 32767 : 0;
    GetOutputBlockPtr()[2]=IsDownShifting() ? 32767 : 0;
}


void SFXCTL_Shifting::UpdateParams(float t)
{
    m_bNeed_DeccelSnd=false;
    m_bNeed_AccelSnd=false;
    m_bNeed_ShiftGearSnd=false;
    m_bNeed_DisengageSnd=false;
    m_bNeed_EngageSnd=false;
    if (GetCurGear()>GetLastGear()) BeginUpShift();
    else if (GetCurGear()<GetLastGear()) BeginDownShift();
    UpdateGearShiftState(t);
}


#pragma auto_inline(off)
SFXCTL_Shifting::SFXCTL_Shifting() : m_RPMGraph(m_RPMPoints,7)
{
    m_pShiftingPatternData=0;
}
#pragma auto_inline(on)


void SFXCTL_Shifting::PostShiftFX_End()
{
    eShift_LFO=static_cast<FX_POST_SHIFT_LFO>(0);
    m_VOL_LFO_AMP=0;
    m_VOL_LFO_FRQ=0;
    m_TRQ_LFO_AMP=0;
    m_TRQ_LFO_FRQ=0;
    m_RPM_LFO_AMP=0;
    m_RPM_LFO_FRQ=0;
}


void SFXCTL_Shifting::CleanUpShiftFX()
{
    PostShiftFX_End();
    eShiftState=static_cast<SHIFT_STAGE>(0);
    eShiftStageChanged=static_cast<SHIFT_STAGE>(0);
}


#pragma optimize("y", off)
#pragma inline_depth(0)
void SFXCTL_Shifting::UpdateTorque(float t)
{
    switch (static_cast<int>(eShiftState)) {
    case static_cast<SHIFT_STAGE>(1):
    case static_cast<SHIFT_STAGE>(4):
    case static_cast<SHIFT_STAGE>(5):
    case static_cast<SHIFT_STAGE>(6): m_InterpShiftTorque.Update(t); break;
    case static_cast<SHIFT_STAGE>(2):
    case static_cast<SHIFT_STAGE>(3):
    case static_cast<SHIFT_STAGE>(7): m_InterpShiftTorque.Update(t,m_pEngineCtl->m_pPhysicsCtl->GetPhysTRQ()); break;
    default: break;
    }
}
#pragma inline_depth()
#pragma optimize("", on)


void SFXCTL_Shifting::UpdateRPM(float t)
{
    if (!m_VisualRPM.IsFinished()) m_VisualRPM.Update(t,m_pEngineCtl->m_pPhysicsCtl->PhysicsRPM);
    switch (static_cast<int>(eShiftState)) {
    case static_cast<SHIFT_STAGE>(1):
    case static_cast<SHIFT_STAGE>(2):
    case static_cast<SHIFT_STAGE>(4):
    case static_cast<SHIFT_STAGE>(5):
    case static_cast<SHIFT_STAGE>(6): m_InterpShiftRPM.Update(t); break;
    case static_cast<SHIFT_STAGE>(3):
    case static_cast<SHIFT_STAGE>(7): m_InterpShiftRPM.Update(t,m_pEngineCtl->m_pPhysicsCtl->PhysicsRPM); break;
    default: break;
    }
}


void SFXCTL_Shifting::PostShiftFX_Update(float t)
{
    if (eShift_LFO==static_cast<FX_POST_SHIFT_LFO>(0)) return;
    m_Shift_RPM_AMP_DECAY.Update(t);
    m_Shift_VOL_AMP_DECAY.Update(t);
    if (m_Shift_RPM_AMP_DECAY.IsFinished()) { CleanUpShiftFX(); return; }
    m_RPM_LFO_AMP=static_cast<int>(m_Shift_RPM_AMP_DECAY.GetValue());
    m_RPM_LFO_FRQ=static_cast<int>(m_pShiftingPatternData->LFO_RPM_Freq());
    m_VOL_LFO_AMP=static_cast<int>(m_Shift_VOL_AMP_DECAY.GetValue());
    m_VOL_LFO_FRQ=static_cast<int>(m_pShiftingPatternData->LFO_Vol_Freq());
}


#pragma optimize("s", on)
#pragma inline_depth(0)
void SFXCTL_Shifting::PostShiftFX_Init()
{
    if (GetCurGear()>=static_cast<Gear>(7)) return;
    float scale=1.0f;
    if (GetCurGear()==static_cast<Gear>(3)) scale=0.85f;
    if (GetCurGear()==static_cast<Gear>(4)) scale=0.7f;
    if (GetCurGear()==static_cast<Gear>(5)) scale=0.55f;
    if (GetCurGear()==static_cast<Gear>(6)) scale=0.3f;
    eShift_LFO=static_cast<FX_POST_SHIFT_LFO>(1);
    m_Shift_RPM_AMP_DECAY.Initialize(static_cast<float>(m_pShiftingPatternData->LFO_RPM_Amp())*scale,0.0f,static_cast<int>(m_pShiftingPatternData->LFO_RPM_Decay_Time()),static_cast<eCURVETYPE>(0));
    m_Shift_VOL_AMP_DECAY.Initialize(static_cast<float>(m_pShiftingPatternData->LFO_Vol_Amp()),0.0f,static_cast<int>(m_pShiftingPatternData->LFO_Vol_Decay_Time()),static_cast<eCURVETYPE>(0));
}
#pragma inline_depth()
#pragma optimize("", on)


SFXCTL_Shifting::~SFXCTL_Shifting()
{

}


SndBase* SFXCTL_Shifting::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_Shifting;
}


SndBase* SFXCTL_AIShifting::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_AIShifting;
}

#include "../../../libs/support/utility/UMath.h"

// Original UBezierLite declaration, FDR15/0106157C; no original header path
// is established. Evaluate's identity is confirmed; its body remains pending.
class UBezierLite {
public:
    static void Evaluate(const UMath::Matrix4&, float, UMath::Vector4&);
};

// PC 004B3860; R24 independent native audit in evidence.
void FillGraphFromSpline(const UMath::Matrix4& matrix, bVector2* points, int num_points, float XScale, float YScale)
{
    for (int n=0; n<num_points; ++n) {
        UMath::Vector4 point;
        UBezierLite::Evaluate(matrix,
            static_cast<float>(static_cast<long double>(n)/static_cast<float>(num_points-1)),point);
        points[n].x=point.x*XScale;
        points[n].y=point.y*YScale;
    }
}

// PC 004BBF10; R24 independent native audit in evidence.
void SFXCTL_Shifting::BeginDownShift()
{
    if (GetCurGear() == static_cast<Gear>(1)) return;
    PostShiftFX_End();
    eShiftState = static_cast<SHIFT_STAGE>(4);
    eShiftStageChanged = static_cast<SHIFT_STAGE>(4);
    RPM_AtShift = m_pEngineCtl->m_fPrevRPM;
    m_pEngineCtl->SetEngRPM(RPM_AtShift);
    t_Last_Shift = m_fRunningTime;
    m_InterpShiftTorque.Initialize(m_pEngineCtl->m_pPhysicsCtl->GetPhysTRQ(), 0.0f, 50, LINEAR);
    const float nativeFallRPMDelta = static_cast<float>(RPM_AtShift) -
        static_cast<float>(m_pShiftingPatternData->Down_Disengage_Fall_RPM());
    float f = static_cast<float>(nativeFallRPMDelta);
    if (nativeFallRPMDelta > 1000.0f) {
        if (10000.0f < f) f = 10000.0f;
    } else {
        f = 1000.0f;
    }
    m_InterpShiftRPM.Initialize(RPM_AtShift, f,
        static_cast<int>(m_pShiftingPatternData->Down_Disengage_Fall_T()), LINEAR);
    m_InterpShiftVol.Initialize(0.0f, 0.0f, 1, LINEAR);
    tShiftDelay = m_fRunningTime + m_pShiftingPatternData->Down_Shift_Sound_Delay();
    if (m_pEngineCtl->m_pPhysicsCtl->GetPhysRPM() > 3000.0f) m_bPendingNeedShiftSound = true;
    ShiftType = static_cast<AEMS_SHIFTING_SAMPLES>(0);
}

// PC 004BBC10; R24 independent native audit in evidence.
void SFXCTL_Shifting::BeginUpShift()
{
    CleanUpShiftFX();
    if (m_pEngineCtl->m_pPhysicsCtl->GetPhysRPM() < 3000.0f) return;
    eShiftState = static_cast<SHIFT_STAGE>(1);
    eShiftStageChanged = static_cast<SHIFT_STAGE>(1);
    RPM_AtShift = m_pEngineCtl->m_fPrevRPM;
    m_pEngineCtl->SetEngRPM(RPM_AtShift);
    t_Last_Shift = m_fRunningTime;
    const UMath::Matrix4& nativeShiftCurve = m_pShiftingPatternData->Up_DisengageFall_Curve(0);
    const stShiftPair& nativeRPMPair = m_pShiftingPatternData->Up_DisengageFall(0);
    const stShiftPair& nativeTimePair = m_pShiftingPatternData->Up_DisengageFall(0);
    FillGraphFromSpline(nativeShiftCurve, m_RPMPoints, 7,
        static_cast<float>(nativeTimePair.Time), static_cast<float>(nativeRPMPair.RPM));
    t_CurStage = 0.0f;
    m_CurStage = 0;
    RPMOffset = static_cast<unsigned short>(static_cast<long long>(RPM_AtShift));
    m_InterpShiftRPM.Initialize(RPM_AtShift, RPM_AtShift, 0, LINEAR);
    m_InterpShiftVol.Initialize(0.0f, 0.0f, 1, LINEAR);
    m_InterpShiftTorque.Initialize(m_pEngineCtl->m_pPhysicsCtl->GetPhysTRQ(), 0.0f, 100, LINEAR);
    float TotalDuration;
    if (m_pShiftingPatternData->Num_Up_DisengageFall() == 1) {
        TotalDuration = static_cast<float>(m_pShiftingPatternData->Up_DisengageFall(0).Time);
    } else {
        const stShiftPair& nativeFirstDuration = m_pShiftingPatternData->Up_DisengageFall(0);
        const stShiftPair& nativeSecondDuration = m_pShiftingPatternData->Up_DisengageFall(1);
        TotalDuration = static_cast<float>(nativeSecondDuration.Time + nativeFirstDuration.Time);
    }
    const stShiftPair& nativeEngagePair = m_pShiftingPatternData->Up_Engage();
    m_VisualRPM.Initialize(RPM_AtShift, RPM_AtShift - 1200.0f,
        static_cast<int>(static_cast<long double>(nativeEngagePair.Time) + TotalDuration), EQ_PWR_SQ);
    const float nativeShiftDelay = m_fRunningTime + m_pShiftingPatternData->Up_Shift_Sound_Delay();
    m_bPendingNeedShiftSound = true;
    ShiftType = static_cast<AEMS_SHIFTING_SAMPLES>(1);
    m_bNeed_DisengageSnd = true;
    tShiftDelay = nativeShiftDelay;
}

// R25 provisional spellings for two native mutable tuning globals.
#pragma data_seg(push, ".data$CZ$1")
float gPcDownShiftTorqueAmount = 100.0f;
int gPcDownShiftTorqueDuration = 215;
#pragma data_seg(pop)

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma optimize("s", on)
void SFXCTL_Shifting::UpdateGearShiftState(float t)
{
    if (m_fRunningTime > tShiftDelay && m_bPendingNeedShiftSound) {
        m_bNeed_ShiftGearSnd = true;
        m_bPendingNeedShiftSound = false;
    }
    m_bShouldBeWhining = m_pEngineCtl->m_pPhysicsCtl->m_CurGear == static_cast<Gear>(0);
    EAX_CarState* carstate = m_pEAXCar->GetPhysCar();
    if (carstate->GetContext() == static_cast<Sound::Context>(0)) {
        const int nativeNow = static_cast<int>(WorldTimer.GetPackedTime());
        const int nativeElapsedTicks = static_cast<int>(static_cast<unsigned int>(nativeNow) -
            static_cast<unsigned int>(m_timeBrakeLastMashed.GetPackedTime()));
        const float t_last_mashed = static_cast<float>(nativeElapsedTicks) * 0.00025f;
        static float nativePreviousBrake = carstate->GetBrake();
        if (carstate->GetBrake() >= 1.0f && !m_bBrakePedalMashed &&
            t_last_mashed > 1.0f && nativePreviousBrake == 0.0f &&
            carstate->GetVelocityMagnitudeMPH() > 5.0f) {
            m_bBrakePedalMashed = true;
        } else if (m_bBrakePedalMashed) {
            m_timeBrakeLastMashed = Timer(nativeNow);
            if (carstate->GetBrake() == 0.0f) m_bBrakePedalMashed = false;
        }
        nativePreviousBrake = carstate->GetBrake();
    }
    eShiftStageChanged = static_cast<SHIFT_STAGE>(0);
    if (eShiftState == static_cast<SHIFT_STAGE>(0)) return;
    UpdateRPM(t);
    UpdateTorque(t);
    m_InterpShiftVol.Update(t);
    PostShiftFX_Update(t);
    const float nativeStageDelta = (t) * 1000.0f;
    const float nativeStep = static_cast<float>(nativeStageDelta);
    t_CurStage = static_cast<float>(nativeStageDelta + t_CurStage);
    switch (static_cast<int>(eShiftState)) {
    case static_cast<SHIFT_STAGE>(1):
        if (t_CurStage > m_RPMPoints[6].x) {
            ++m_CurStage;
            if (static_cast<unsigned int>(m_CurStage) < m_pShiftingPatternData->Num_Up_DisengageFall()) {
                const UMath::Matrix4& nativeCurve = m_pShiftingPatternData->Up_DisengageFall_Curve(m_CurStage);
                const float nativeRPMScale = static_cast<float>(m_pShiftingPatternData->Up_DisengageFall(m_CurStage).RPM);
                const float nativeTimeScale = static_cast<float>(m_pShiftingPatternData->Up_DisengageFall(m_CurStage).Time);
                FillGraphFromSpline(nativeCurve, m_RPMPoints, 7, nativeTimeScale, nativeRPMScale);
                t_CurStage = nativeStep;
                RPMOffset = static_cast<unsigned short>(static_cast<long long>(m_InterpShiftRPM.GetValue()));
                const float currpm = PcClampScalar(static_cast<float>((m_RPMGraph.GetValue(nativeStep)) + RPMOffset), 1000.0f, 10000.0f);
                m_InterpShiftRPM.Initialize(currpm, currpm, 0, LINEAR);
                return;
            }
            eShiftState = static_cast<SHIFT_STAGE>(2);
            eShiftStageChanged = static_cast<SHIFT_STAGE>(2);
            const UMath::Matrix4& nativeCurve = m_pShiftingPatternData->Up_Engage_Curve();
            const float nativeRPMScale = static_cast<float>(m_pShiftingPatternData->Up_Engage().RPM);
            const float nativeTimeScale = static_cast<float>(m_pShiftingPatternData->Up_Engage().Time);
            FillGraphFromSpline(nativeCurve, m_RPMPoints, 7, nativeTimeScale, nativeRPMScale);
            t_CurStage = 0.0f;
            RPMOffset = static_cast<unsigned short>(static_cast<long long>(m_pEngineCtl->m_pPhysicsCtl->PhysicsRPM));
            const float currpm = PcClampScalar(static_cast<float>((m_RPMGraph.GetValue(0.0f)) + RPMOffset), 1000.0f, 10000.0f);
            m_InterpShiftRPM.Initialize(currpm, currpm, 0, LINEAR);
            int nativeGearIndex = static_cast<int>(m_pEAXCar->GetCurGear()) - 2;
            if (nativeGearIndex <= 0) nativeGearIndex = 0;
            else if (nativeGearIndex > 3) nativeGearIndex = 3;
            static const float nativeTorqueScaleByGear[4] = {1.0f, 1.0f, 1.0f, 1.0f};
            static const int nativeTorqueDurationByGear[4] = {0, 0, 0, 0};
            SFXCTL_Physics* nativeTorquePhysics = m_pEngineCtl->m_pPhysicsCtl;
            const int nativeTorqueLength = nativeTorqueDurationByGear[nativeGearIndex];
            const float nativeTorqueFinish = m_pEngineCtl->m_pPhysicsCtl->GetPhysTRQ();
            const float nativeTorqueStart = static_cast<float>((nativeTorquePhysics->GetPhysTRQ()) * nativeTorqueScaleByGear[nativeGearIndex]);
            m_InterpShiftTorque.Initialize(nativeTorqueStart, nativeTorqueFinish, nativeTorqueLength, LINEAR);
            const int nativeAttackTime = static_cast<int>(m_pShiftingPatternData->Up_Engaging_Attack_T());
            const float nativeAttackVolume = m_pShiftingPatternData->Up_Engaging_Attack_Vol();
            m_InterpShiftVol.Initialize(nativeAttackVolume, 0.0f, nativeAttackTime, LINEAR);
            PostShiftFX_Init();
            PostShiftFX_Update(t);
            m_bNeed_EngageSnd = true;
            return;
        } else {
            const float currpm = PcClampScalar(static_cast<float>((m_RPMGraph.GetValue(t_CurStage)) + RPMOffset), 1000.0f, 10000.0f);
            m_InterpShiftRPM.Initialize(currpm, currpm, 0, LINEAR);
            return;
        }
    case static_cast<SHIFT_STAGE>(2):
        if (t_CurStage > m_RPMPoints[6].x) {
            eShiftState = static_cast<SHIFT_STAGE>(3);
            eShiftStageChanged = static_cast<SHIFT_STAGE>(3);
            return;
        } else {
            RPMOffset = static_cast<unsigned short>(static_cast<long long>(m_pEngineCtl->m_pPhysicsCtl->PhysicsRPM));
            const float currpm = PcClampScalar(static_cast<float>((m_RPMGraph.GetValue(t_CurStage)) + RPMOffset), 1000.0f, 10000.0f);
            m_InterpShiftRPM.Initialize(currpm, currpm, 0, LINEAR);
            return;
        }
    case static_cast<SHIFT_STAGE>(3):
        if ((m_Shift_RPM_AMP_DECAY.IsFinished() && m_Shift_VOL_AMP_DECAY.IsFinished()) ||
            eShift_LFO == static_cast<FX_POST_SHIFT_LFO>(0))
            CleanUpShiftFX();
        return;
    case static_cast<SHIFT_STAGE>(4):
        if (m_InterpShiftRPM.IsFinished()) {
            eShiftState = static_cast<SHIFT_STAGE>(5);
            eShiftStageChanged = static_cast<SHIFT_STAGE>(5);
            int Length = static_cast<int>(m_pShiftingPatternData->Down_Engaging_Rise_T());
            if (m_pEngineCtl->m_pPhysicsCtl->m_CurGear < static_cast<Gear>(3))
                Length = static_cast<int>(static_cast<long long>(static_cast<float>(Length) * 0.7f));
            float LowRPMScale = 1.0f;
            if (m_pEngineCtl->GetEngRPM() < 1500.0f) LowRPMScale = 0.0f;
            const float nativeFinishInput = static_cast<float>(
                static_cast<float>(m_pShiftingPatternData->Down_Engaging_Rise_RPM()) * LowRPMScale +
                m_pEngineCtl->m_pPhysicsCtl->PhysicsRPM);
            const float nativeRPMFinish = PcClampScalar(nativeFinishInput, 1000.0f, 10000.0f);
            const float nativeRPMStart = m_pEngineCtl->GetEngRPM();
            m_InterpShiftRPM.Initialize(nativeRPMStart, nativeRPMFinish, Length, EQ_PWR_SQ);
            const float nativeGlobalTorque = gPcDownShiftTorqueAmount;
            const int nativeTorqueLength = gPcDownShiftTorqueDuration;
            const float nativeTorqueFinish = static_cast<float>((nativeGlobalTorque) * LowRPMScale);
            const float nativeTorqueStart = m_pEngineCtl->GetEngTorque();
            m_InterpShiftTorque.Initialize(nativeTorqueStart, nativeTorqueFinish, nativeTorqueLength, LINEAR);
        }
        return;
    case static_cast<SHIFT_STAGE>(5):
        if (m_InterpShiftRPM.IsFinished()) {
            eShiftState = static_cast<SHIFT_STAGE>(6);
            eShiftStageChanged = static_cast<SHIFT_STAGE>(6);
            int Length = static_cast<int>(m_pShiftingPatternData->Down_Engaging_Fall_T());
            if (m_pEngineCtl->m_pPhysicsCtl->m_CurGear < static_cast<Gear>(3) && static_cast<int>(m_UGL) <= 1)
                Length = static_cast<int>(static_cast<long long>(static_cast<float>(Length) * 0.7f));
            float LowRPMScale = 1.0f;
            if (m_pEngineCtl->GetEngRPM() < 1500.0f) LowRPMScale = 0.0f;
            const unsigned int& nativeFallRPM = m_pShiftingPatternData->Down_Engaging_Fall_RPM();
            const float nativeRPMBeforeFall = m_pEngineCtl->GetEngRPM();
            const float nativeRPMFinish = static_cast<float>(nativeRPMBeforeFall - static_cast<float>(nativeFallRPM) * LowRPMScale);
            const float nativeRPMStart = m_pEngineCtl->GetEngRPM();
            m_InterpShiftRPM.Initialize(nativeRPMStart, nativeRPMFinish, Length, LINEAR);
            const float nativeGlobalTorque = gPcDownShiftTorqueAmount;
            const int nativeTorqueLength = gPcDownShiftTorqueDuration;
            const float nativeTorqueStart = static_cast<float>((nativeGlobalTorque) * LowRPMScale);
            m_InterpShiftTorque.Initialize(nativeTorqueStart, 0.0f, nativeTorqueLength, LINEAR);
        }
        return;
    case static_cast<SHIFT_STAGE>(6):
        if (m_InterpShiftRPM.IsFinished()) {
            eShiftState = static_cast<SHIFT_STAGE>(7);
            eShiftStageChanged = static_cast<SHIFT_STAGE>(7);
            const float nativePhysicsRPM = m_pEngineCtl->m_pPhysicsCtl->PhysicsRPM;
            const float& nativeReattachScale = m_pShiftingPatternData->Down_Reattach_Scale();
            const float nativeRPMDifference = (m_pEngineCtl->GetEngRPM()) - nativePhysicsRPM;
            const float nativeScaledDifference = nativeRPMDifference * nativeReattachScale;
            const float nativeRPMFinish = m_pEngineCtl->m_pPhysicsCtl->PhysicsRPM;
            const float nativeDurationInput = static_cast<float>(std::fabs(nativeScaledDifference));
            const int Length = static_cast<int>(static_cast<long long>(PcClampScalar(nativeDurationInput, 0.0f, 800.0f)));
            const float nativeRPMStart = m_pEngineCtl->GetEngRPM();
            m_InterpShiftRPM.Initialize(nativeRPMStart, nativeRPMFinish, Length, EQ_PWR_SQ);
            const float nativeTorqueFinish = m_pEngineCtl->m_pPhysicsCtl->GetPhysTRQ();
            m_InterpShiftTorque.Initialize(0.0f, nativeTorqueFinish, 60, LINEAR);
        }
        return;
    case static_cast<SHIFT_STAGE>(7):
        if (m_InterpShiftRPM.IsFinished()) CleanUpShiftFX();
        return;
    default:
        return;
    }
}
#pragma optimize("", on)
