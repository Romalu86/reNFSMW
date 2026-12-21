#include <cstdint>
#include "../../../bware/inc/bMath.hpp"
extern unsigned int SoundRandomSeed;
#include "../../Generated/Messages/MNotifyVehicleDestroyed.h"
#include "../../Generated/Messages/MCountdownDone.h"
#include "../../generated/messages/MGamePlayMoment.h"
#include "../EAXSound.hpp"
#include "../OldSoundTemplates.hpp"
#include "../EAXCarState.hpp"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../eaxcar.hpp"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "SFXCTL_AccelTrans.hpp"
#include "SFXCTL_Shifting.hpp"
#include "SFXCTL_Physics.hpp"
#include "SFXCTL_Engine.hpp"
// Exact initialized native data; do not invoke endpoint-adjusting Initialize.
Slope RedLineDelayPerGear(Slope::PreserveFields,1.0f,5.0f,1.0f,5.0f,0.0f,1.0f,false);

// PC TypeInfo 0x8ee6e8; all four original fields traced.
#pragma data_seg(push, ".data$458")
SndBase::TypeInfo SFXCTL_Engine::s_TypeInfo = {static_cast<int>(0x20040u), const_cast<char*>("SFXCTL_Engine"), &SFXCTL::s_TypeInfo, &SFXCTL_Engine::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXCTL_Engine::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_Engine::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_Engine::GetController(int index)
{
    switch (index)
    {
        case 0: return 2;
        case 1: return 3;
        case 2: return 0;
        case 3: return 7;
        default: return -1;
    }
}


void SFXCTL_Engine::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 0: m_pPhysicsCtl = static_cast<SFXCTL_Physics*>(control); break;
    case 2: m_pShiftCtl = static_cast<SFXCTL_Shifting*>(control); break;
    case 3: m_pAccelTransitionCtl = static_cast<SFXCTL_AccelTrans*>(control); break;
    case 7: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(control); break;
    }
}


void SFXCTL_Engine::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
    m_UGL = m_pEAXCar->GetEngineUpgradeLevel();
}


cPathLine::~cPathLine()
{

}


SFXCTL_Engine::~SFXCTL_Engine()
{
    if (mmsgMVehicleDestroyed) Hermes::Handler::Destroy(mmsgMVehicleDestroyed);
    if (mPcSecondaryEngineHandler) Hermes::Handler::Destroy(mPcSecondaryEngineHandler);
}


void SFXCTL_Engine::UpdateVolume(float t )
{
    m_iEngineVol=32767;
    if (m_pShiftCtl->IsActive())
        m_iEngineVol=32767-static_cast<int>(m_pShiftCtl->m_InterpShiftVol.GetValue()*-32767.0f);
    m_iEngineVol+=static_cast<int>(m_VOL_LFO);
}


void SFXCTL_Engine::UpdateTorque(float t )
{
    if (m_pShiftCtl && m_pShiftCtl->IsActive()) Trq.Flush(m_pShiftCtl->m_InterpShiftTorque.GetValue());
    else if (m_pAccelTransitionCtl->IsActive()) Trq.Flush(m_pAccelTransitionCtl->m_InterpEngTorque.GetValue());
    else Trq.Record(m_pEAXCar->GetPhysTRQ());
    Trq.Recalculate();
    SetEngTorque(Trq.GetValue()+m_TRQ_LFO);
}


void SFXCTL_Engine::InitSFX()
{
    m_Rotation=150;
    m_bIsEngineBlown=false;
    Trq.Flush(0.0f);
    VisRpmAvg.Flush(0.0f);
    Rpm.Flush(0.0f);
    m_fPrevRPM=0.0f;
    bClutchStateOn=false;
    m_VOL_LFO=0.0f;
    m_RPM_LFO=0.0f;
    m_TRQ_LFO=0.0f;
    m_aglRPM_LFO=0;
    m_aglTRQ_LFO=0;
    m_aglVOL_LFO=0;
    m_DistanceFltr=24000;
    m_p3DCarPosCtl->AssignPositionVector(&vCarPos);
    m_p3DCarPosCtl->AssignVelocityVector(GetPhysCar()->GetVelocity());
    m_p3DCarPosCtl->AssignDirectionVector(GetPhysCar()->GetForwardVector());
    switch (static_cast<int>(m_pEAXCar->GetEngineUpgradeLevel())) {
    case 1: GetOutputBlockPtr()[0]=10922; break;
    case 2: GetOutputBlockPtr()[0]=21844; break;
    case 3: GetOutputBlockPtr()[0]=32767; break;
    default: GetOutputBlockPtr()[0]=0; break;
    }
    mPcMergeWithPhysicsTime=0.0f;
    GRaceParameters* race=GRaceStatus::Exists()?GRaceStatus::Get().GetRaceParameters():GRaceDatabase::Get().GetStartupRace();
    if (!race) mPcPreRace=false;
    else mPcPreRace=!race->GetIsRollingStart();
}


void SFXCTL_Engine::UpdateEngineLFO_FX(float t)
{
    int volumeAmplitude=0,torqueAmplitude=0,rpmAmplitude=0;
    int volumeFrequency=0,torqueFrequency=0,rpmFrequency=0;
    if (m_pShiftCtl && m_pShiftCtl->IsActive()) {
        volumeAmplitude=m_pShiftCtl->m_VOL_LFO_AMP;
        torqueAmplitude=m_pShiftCtl->m_TRQ_LFO_AMP;
        rpmAmplitude=m_pShiftCtl->m_RPM_LFO_AMP;
        volumeFrequency=m_pShiftCtl->m_VOL_LFO_FRQ;
        torqueFrequency=m_pShiftCtl->m_TRQ_LFO_FRQ;
        rpmFrequency=m_pShiftCtl->m_RPM_LFO_FRQ;
    } else {
        m_VOL_LFO=0.0f; m_aglVOL_LFO=16535;
        m_RPM_LFO=0.0f; m_aglRPM_LFO=16535;
        m_TRQ_LFO=0.0f; m_aglTRQ_LFO=16535;
    }
    if (rpmFrequency<=1) rpmFrequency=1; else if (rpmFrequency>10000) rpmFrequency=10000;
    if (torqueFrequency<=1) torqueFrequency=1; else if (torqueFrequency>10000) torqueFrequency=10000;
    if (volumeFrequency<=1) volumeFrequency=1; else if (volumeFrequency>10000) volumeFrequency=10000;
    if (rpmAmplitude) {
        int step=static_cast<int>((t/(static_cast<float>(rpmFrequency)*0.001f))*-65535.0f);
        m_aglRPM_LFO=static_cast<unsigned short>(m_aglRPM_LFO-static_cast<unsigned short>(step))%65535;
        m_RPM_LFO=bSin(m_aglRPM_LFO)*static_cast<float>(rpmAmplitude);
    }
    if (torqueAmplitude) {
        int step=static_cast<int>((t/(static_cast<float>(torqueFrequency)*0.001f))*-65535.0f);
        m_aglTRQ_LFO=static_cast<unsigned short>(m_aglTRQ_LFO-static_cast<unsigned short>(step))%65535;
        m_TRQ_LFO=bSin(m_aglTRQ_LFO)*static_cast<float>(torqueAmplitude);
    }
    if (volumeAmplitude) {
        int step=static_cast<int>((t/(static_cast<float>(volumeFrequency)*0.001f))*-65535.0f);
        m_aglVOL_LFO=static_cast<unsigned short>(m_aglVOL_LFO-static_cast<unsigned short>(step))%65535;
        m_VOL_LFO=bSin(m_aglVOL_LFO)*static_cast<float>(volumeAmplitude);
    }
}


#pragma optimize("y", off)
void SFXCTL_Engine::UpdateRPM(float t)
{
    float Cur_RPM;
    if (m_pShiftCtl && m_pShiftCtl->IsActive()) Cur_RPM = m_pShiftCtl->GetShiftingRPM();
    else if (m_pAccelTransitionCtl && m_pAccelTransitionCtl->IsActive())
        Cur_RPM = m_pAccelTransitionCtl->m_InterpEngRPM.GetValue();
    else Cur_RPM = m_pEAXCar->GetPhysRPM();
    if (bClutchStateOn && !m_pShiftCtl->IsActive()) {
        const float physicalRPM = m_pEAXCar->GetPhysRPM();
        Cur_RPM = smooth(GetEngRPM(), physicalRPM, 999.0f, 60.0f);
    }
    float VisualRPM = Cur_RPM;
    const float normalRPM = ((Cur_RPM) + m_RPM_LFO +
                                  m_ComppressionRPM.GetValue()) + m_RPM_LFO;
    m_fPrevRPM = m_fEng_RPM;
    m_fEng_RPM = static_cast<float>(normalRPM);
    m_fSmoothedEng_RPM = static_cast<float>(static_cast<float>(m_fSmoothedEng_RPM) *
                                           0.95f + normalRPM * 0.05f);
    const int shiftState = static_cast<int>(m_pShiftCtl->eShiftState);
    if (shiftState == 2 || shiftState == 1) VisualRPM = m_pShiftCtl->m_VisualRPM.GetValue();
    else if (static_cast<int>(m_pAccelTransitionCtl->eAccelTransFxState) == 1)
        VisualRPM = m_pEAXCar->GetPhysRPM();
    else if (bIsRedlining) {
        if (bRedliningBounce) {
            const float bounce = smooth(RedlineingVisualOffset, 200.0f, 50.0f);
            RedlineingVisualOffset = static_cast<float>(bounce);
            if (bounce == 200.0f) bRedliningBounce = false;
        } else {
            const float bounce = smooth(RedlineingVisualOffset, 0.0f, 50.0f);
            RedlineingVisualOffset = static_cast<float>(bounce);
            if (bounce == 0.0f) bRedliningBounce = true;
        }
        VisualRPM = Cur_RPM - RedlineingVisualOffset;
    }
    VisRpmAvg.Record(VisualRPM);
    VisRpmAvg.Recalculate();
    float PhysicsNewAudioRPM = ((VisRpmAvg.GetValue()) -
                                      1000.0f) * 0.00011111111234640703f;
    if (GetPhysCar()->IsLocalPlayerCar() && (mPcPreRace || mPcMergeWithPhysicsTime > 0.0f)) {
        if (mPcPreRace) {
            m_pEAXCar->SetFinalAudioRPM(GetPhysCar()->mEngine.mRPMPct);
            return;
        }
        const float remainingTime = static_cast<float>(mPcMergeWithPhysicsTime) - t;
        mPcMergeWithPhysicsTime = static_cast<float>(remainingTime);
        if (remainingTime < 0.0f) mPcMergeWithPhysicsTime = 0.0f;
        const float PercentInterp = (static_cast<float>(0.7f) -
                                          mPcMergeWithPhysicsTime) * 1.4285714626312256f;
        PhysicsNewAudioRPM = (PhysicsNewAudioRPM - GetPhysCar()->mEngine.mRPMPct) *
                              PercentInterp + GetPhysCar()->mEngine.mRPMPct;
    }
    m_pEAXCar->SetFinalAudioRPM(static_cast<float>(PhysicsNewAudioRPM));
}
#pragma optimize("", on)


#pragma optimize("y", off)
void SFXCTL_Engine::UpdateRedlining(float t)
{
    mPcWasRedlining = bIsRedlining;
    if (static_cast<int>(m_pStateBase->m_eStateType) == 3) return;
    if (!bIsRedlining) {
        if (!m_pShiftCtl->IsActive() && static_cast<int>(m_pEAXCar->GetCurGear()) !=
            GetPhysCar()->GetTopGear() && GetEngRPM() > 9800.0f) {
            bIsRedlining = true;
            RedLineDelayPerGear.LastInput = static_cast<float>(m_pEAXCar->GetCurGear());
            RedLineDelayPerGear.Regenerate();
            const float TimeScaleValue = RedLineDelayPerGear.LastOutput;
            const int engineDuration = static_cast<int>((TimeScaleValue) *
                                      RedLineEngFactor.GetValue() * 450.0f);
            RedLineEngFactor.Initialize(RedLineEngFactor.GetValue(), 0.14999997615814208984375f,
                                        engineDuration, static_cast<eCURVETYPE>(0));
            const int sampleDuration = static_cast<int>((static_cast<float>(1.0f) -
                                      RedLineSampFactor.GetValue()) * TimeScaleValue * 120.0f);
            RedLineSampFactor.Initialize(RedLineSampFactor.GetValue(), 0.85f,
                                         sampleDuration, static_cast<eCURVETYPE>(0));
            bRedliningBounce = true;
            RedlineingVisualOffset = 0.0f;
        }
    } else if ((GetEngRPM() < 9800.0f || m_pShiftCtl->IsActive()) && bIsRedlining) {
        bIsRedlining = false;
        const int engineDuration = static_cast<int>((static_cast<float>(1.0f) -
                                    RedLineEngFactor.GetValue()) * 50.0f);
        RedLineEngFactor.Initialize(RedLineEngFactor.GetValue(), 1.0f,
                                    engineDuration, static_cast<eCURVETYPE>(0));
        const int sampleDuration = static_cast<int>((RedLineSampFactor.GetValue()) * 50.0f);
        RedLineSampFactor.Initialize(RedLineSampFactor.GetValue(), 0.0f,
                                     sampleDuration, static_cast<eCURVETYPE>(0));
    }
    RedLineEngFactor.Update(t);
    RedLineSampFactor.Update(t);
}
#pragma optimize("", on)


void SFXCTL_Engine::UpdateFilterFX()
{
    const long double distanceFactor = (static_cast<long double>(m_p3DCarPosCtl->GetDMIX_InputValue(1)) *
                                        0.01f - 6.5f) * 0.022727273404598236f;
    const float roundedFactor = static_cast<float>(distanceFactor);
    long double factor;
    if (distanceFactor > 0.0f) factor = 1.0f < roundedFactor ? 1.0f : roundedFactor;
    else factor = 0.0f;
    const int DBResult = NFSMixShape::GetCurveOutput(static_cast<eMIXTABLEID>(6),
                            static_cast<int>(factor * 32766.0f), true);
    const int Q15Result = NFSMixShape::GetQ15FromHundredthsdB(DBResult);
    m_DistanceFltr = static_cast<int>((static_cast<long double>(Q15Result) *
                                     0.000030518509447574615f) * 23275.0f + 725.0f);
    if (m_DistanceFltr <= 0) m_DistanceFltr = 0;
    else if (m_DistanceFltr > 32767) m_DistanceFltr = 32767;
}


void SFXCTL_Engine::UpdateCompression(float t)
{
    SetDMIX_Input(1, 0);
    m_ComppressionRPM.Update(t);
    if (bPlayCompression) {
        const int CompDuration = static_cast<int>(bRandom(100,&SoundRandomSeed) + 25u);
        const float DeltaRPM = bRandom(100.0f,&SoundRandomSeed) + 25.0f;
        m_ComppressionRPM.ClearStages();
        m_ComppressionRPM.AddStage(0.0f, DeltaRPM, CompDuration, static_cast<eCURVETYPE>(5));
        m_ComppressionRPM.AddStage(DeltaRPM, 0.0f, CompDuration, static_cast<eCURVETYPE>(5));
        bPlayCompression = false;
        SetDMIX_Input(1, 32767);
    }
}


bool SFXCTL_Engine::ShouldTurnOnClutch()
{
    if (!GetPhysCar()->IsLocalPlayerCar()) return false;
    if (m_pAccelTransitionCtl->IsActive()) return false;
    return !(GetEngRPM() > 2500.0f);
}


void SFXCTL_Engine::UpdateClutchState()
{
    bClutchStateOn = ShouldTurnOnClutch();
}

// PC 004B3BD0; R24 independent native audit in evidence.
void SFXCTL_Engine::MessageVehicleDestroyed(const MNotifyVehicleDestroyed& message)
{
    EAX_CarState* nativeCar = GetPhysCar();
    if (!nativeCar ||
        nativeCar->mSimableHandle != message.GetRacer() ||
        nativeCar->GetContext() != Sound::CONTEXT_PLAYER)
        return;

    const bVector3* nativePosition = GetPhysCar()->GetPosition();
    UMath::Vector4 _Position;
    _Position.x = -nativePosition->y;
    _Position.z = nativePosition->x;
    _Position.y = nativePosition->z;
    // The native payload leaves Position.w unwritten.
    UCrc32 nativePort("MomentStrm");
    UMath::Vector4 _Velocity = UMath::Vector4::kZero;
    UMath::Vector4 _Vector = _Velocity;
    MGamePlayMoment nativeMoment(_Position, _Vector, _Velocity, 0, 0xC565AC30u);
    nativeMoment.Send(nativePort);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXCTL_Engine::PcMessageCountdownDone(const MCountdownDone& message )
{
    mPcMergeWithPhysicsTime = 0.7f;
    mPcPreRace = false;
}

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma inline_depth(0)
SFXCTL_Engine::SFXCTL_Engine()
    : Trq(3), VisRpmAvg(2), m_fSmoothedEng_RPM(0.0f), m_fSmoothedEng_Trq(0.0f),
      mmsgMVehicleDestroyed(Hermes::Handler::PcCreateMember<MNotifyVehicleDestroyed>(this, &SFXCTL_Engine::MessageVehicleDestroyed, UCrc32(0x20D60DBFu), 0)),
      mPcSecondaryEngineHandler(Hermes::Handler::PcCreateMember<MCountdownDone>(this, &SFXCTL_Engine::PcMessageCountdownDone, UCrc32(0x20D60DBFu), 0))
{
    m_pAccelTransitionCtl = 0;
    m_pShiftCtl = 0;
    m_pPhysicsCtl = 0;
    bClutchStateOn = false;
    bIsRedlining = false;
    RedLineEngFactor.Initialize(1.0f, 1.0f, 1, LINEAR);
    RedLineSampFactor.Initialize(0.0f, 0.0f, 1, LINEAR);
    bPlayCompression = true;
    m_ComppressionRPM.Initialize(0.0f, 0.0f, 1);
    vCarPos.x = 0.0f;
    vCarPos.y = 0.0f;
    vCarPos.z = 0.0f;
    mPcWasRedlining = false;
}
#pragma inline_depth()

// R25 complete PC reconstruction; see lane/evidence audit.
SndBase* SFXCTL_Engine::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_Engine;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXCTL_Engine::UpdateParams(float t)
{
    GetOutputBlockPtr()[2] = m_pEAXCar->GetAttributes().Master_Vol();
    m_p3DCarPosCtl->AssignDirectionVector(GetPhysCar()->GetForwardVector());
    const bVector3* nativePosition = GetPhysCar()->GetPosition();
    vCarPos.x = nativePosition->x;
    vCarPos.y = nativePosition->y;
    vCarPos.z = nativePosition->z;
    bVector3 vOffset;
    const bVector3* nativeForward = GetPhysCar()->GetForwardVector();
    vOffset.x = nativeForward->x;
    vOffset.y = nativeForward->y;
    vOffset.z = nativeForward->z;
    bVector3 nativeNormalized;
    PcNormalizeVector3(&nativeNormalized, &vOffset);
    vOffset.x = nativeNormalized.x;
    vOffset.y = nativeNormalized.y;
    vOffset.z = nativeNormalized.z;
    if (m_pEAXCar->GetPOV() == 1) {
        vOffset.z = vOffset.z + vOffset.z;
        vOffset.x = vOffset.x + vOffset.x;
        vOffset.y = vOffset.y + vOffset.y;
    } else {
        vOffset.z = vOffset.z * 0.2f;
        vOffset.x = vOffset.x * 0.2f;
        vOffset.y = vOffset.y * 0.2f;
    }
    vCarPos.z = vOffset.z + vCarPos.z;
    vCarPos.x = vOffset.x + vCarPos.x;
    vCarPos.y = vOffset.y + vCarPos.y;
    UpdateClutchState();
    UpdateEngineLFO_FX(t);
    UpdateCompression(t);
    UpdateRPM(t);
    UpdateTorque(t);
    UpdateVolume(t);
    UpdateFilterFX();
    UpdateRedlining(t);
    GetPhysCar()->SetVisualRPM(m_pEAXCar->GetFinalAudioRPM());
    const int nativeBlownFlag = GetPhysCar()->mEngine.mBlownFlag;
    if ((nativeBlownFlag == 1 || nativeBlownFlag == 2) && !m_bIsEngineBlown) {
        m_bIsEngineBlown = true;
        unsigned int nativeMomentKey = nativeBlownFlag == 1 ? 0xBC2DFA2Fu : 0xBAE41D1Bu;
        const int nativeCurrentBlownFlag = GetPhysCar()->mEngine.mBlownFlag;
        if (nativeCurrentBlownFlag == 1) nativeMomentKey = 0xBC2DFA2Fu;
        if (nativeCurrentBlownFlag == 2) nativeMomentKey = 0xBAE41D1Bu;
        const UCrc32 nativePort("MomentStrm");
        MGamePlayMoment(UMath::Vector4::kZero, UMath::Vector4::kZero,
                       UMath::Vector4::kZero, 0, nativeMomentKey).Send(nativePort);
    }
}
