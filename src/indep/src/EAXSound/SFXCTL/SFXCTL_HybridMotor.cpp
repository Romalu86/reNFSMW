#include "../EAXCarState.hpp"
#include "../EAXSound.hpp"
#include <cmath>
#include "SFXCTL_Physics.hpp"
#include "../eaxcar.hpp"
#include "SFXCTL_Engine.hpp"
#include "SFXCTL_AccelTrans.hpp"
#include "SFXCTL_Shifting.hpp"
#include "SFXCTL_HybridMotor.hpp"

// PC TypeInfo 0x8ee714; all four original fields traced.
SndBase::TypeInfo SFXCTL_HybridMotor::s_TypeInfo = {static_cast<int>(0x20050u), const_cast<char*>("SFXCTL_HybridMotor"), &SFXCTL::s_TypeInfo, &SFXCTL_HybridMotor::CreateObject};


SndBase::TypeInfo* SFXCTL_HybridMotor::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_HybridMotor::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_HybridMotor::GetController(int index)
{
    switch (index)
    {
        case 0: return 4;
        case 1: return 2;
        case 2: return 3;
        default: return -1;
    }
}


void SFXCTL_HybridMotor::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_pShiftingCtl = static_cast<SFXCTL_Shifting*>(control); break;
    case 3: m_pAccelTranCtl = static_cast<SFXCTL_AccelTrans*>(control); break;
    case 4: m_pEngineCtl = static_cast<SFXCTL_Engine*>(control); break;
    }
}


void SFXCTL_HybridMotor::InitSFX()
{
    m_EngVolAEMS = 0;
    m_EngVolAccelGinsu = 0;
    m_EngVolDecelGinsu = 0;
}


SFXCTL_HybridMotor::~SFXCTL_HybridMotor()
{

}


SFXCTL_HybridMotor::SFXCTL_HybridMotor() : DecelCrossfadeMix(CrossFadesPoints, 5), m_AvgDeltaRPM(4)
{
    m_AvgDeltaRPM.Flush(0.0f);
    PrevRPM = 0.0f;
    m_CurPhyDeltaRPMVal = 0.0f;
    m_CurAudDeltaRPMVal = 0.0f;
    PercentOfAccelThreshold = 0.0f;
    tSteadyDuration = 0.0f;
    m_GinsuLPFVal = 24000.0f;
    for (int index=0; index<5; ++index) {
        CrossFadesPoints[index].x = 0.0f;
        CrossFadesPoints[index].y = 0.0f;
    }
    m_EngVolRedLine = 0;
    mPcDeltaRpmHistory = 0;
    SteadyFrameCnt = 0;
    mPcDeltaRpmHistory = 0;
}


void SFXCTL_HybridMotor::UpdateParams(float t)
{
    if (!m_pEAXCar->GetAttributes().IsValid()) return;
    UpdateDeltaRPM();
    float rpm=m_pEngineCtl->GetEngRPM();
    if (!(rpm>1000.0f)) rpm=1000.0f;
    else if (rpm>10000.0f) rpm=10000.0f;
    m_GinsuScaledRPM=static_cast<float>((static_cast<float>(m_pEAXCar->GetAttributes().MaxRPM())-m_pEAXCar->GetAttributes().MinRPM())*
        (((rpm)-1000.0f)*0.00011111111234640703f)+m_pEAXCar->GetAttributes().MinRPM());
    if (m_pEAXCar->m_EngineType==static_cast<eGINSU_ENG_TYPE>(1)) UpdateSingleMixEng(t);
    else UpdateDualMixEng(t);
    UpdateVolumeRedlining();
}


void SFXCTL_HybridMotor::UpdateDeltaRPM()
{
    mPcPreviousPhysicalDeltaRpm=m_CurPhyDeltaRPMVal;
    m_CurPhyDeltaRPMVal=m_pEAXCar->GetPhysRPM()-PrevRPM;
    m_CurAudDeltaRPMVal=m_pEngineCtl->m_fEng_RPM-m_pEngineCtl->m_fPrevRPM;
    PrevRPM=m_pEAXCar->GetPhysRPM();
    if (m_pEAXCar->GetPhysicsCTL()->NISRevingEnabled) m_AvgDeltaRPM.Record(m_CurAudDeltaRPMVal);
    else if (m_pAccelTranCtl->IsActive()) {
        if (m_pAccelTranCtl->eAccelTransFxState==static_cast<FX_ACCEL_STATE>(1)) m_AvgDeltaRPM.Flush(m_CurPhyDeltaRPMVal);
        else m_AvgDeltaRPM.Flush(m_CurAudDeltaRPMVal);
    } else if (m_pShiftingCtl->IsActive()) {
        if (m_pShiftingCtl->eShiftState==static_cast<SHIFT_STAGE>(5)) m_AvgDeltaRPM.Flush(m_CurAudDeltaRPMVal);
        else if (m_pShiftingCtl->eShiftStageChanged==static_cast<SHIFT_STAGE>(2)) m_AvgDeltaRPM.Flush(std::fabs(m_CurPhyDeltaRPMVal));
        else if (m_pShiftingCtl->eShiftState==static_cast<SHIFT_STAGE>(2) || m_pShiftingCtl->eShiftState==static_cast<SHIFT_STAGE>(3)) m_AvgDeltaRPM.Record(std::fabs(m_CurAudDeltaRPMVal));
        else m_AvgDeltaRPM.Record(m_CurAudDeltaRPMVal);
    } else m_AvgDeltaRPM.Record(m_CurPhyDeltaRPMVal);
    m_AvgDeltaRPM.Recalculate();
}


void SFXCTL_HybridMotor::UpdateVolumeRedlining()
{
    m_EngVolRedLine=static_cast<int>(static_cast<float>(m_EngVolRedLine)*m_pEngineCtl->RedLineSampFactor.GetValue());
    m_EngVolAEMS=static_cast<int>(static_cast<float>(m_EngVolAEMS)*m_pEngineCtl->RedLineEngFactor.GetValue());
    m_EngVolAccelGinsu=static_cast<int>(static_cast<float>(m_EngVolAccelGinsu)*m_pEngineCtl->RedLineEngFactor.GetValue());
    m_EngVolDecelGinsu=static_cast<int>(static_cast<float>(m_EngVolDecelGinsu)*m_pEngineCtl->RedLineEngFactor.GetValue());
}


void SFXCTL_HybridMotor::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
    m_UGL=m_pEAXCar->GetEngineUpgradeLevel();
    int range=static_cast<int>(m_pEAXCar->GetAttributes().GINSU_Decel_MaxRPM()-m_pEAXCar->GetAttributes().GINSU_Decel_MinRPM());
    CrossFadesPoints[1].x=static_cast<float>(m_pEAXCar->GetAttributes().GINSU_Decel_MinRPM());
    CrossFadesPoints[1].y=0.0f;
    CrossFadesPoints[2].x=static_cast<float>(static_cast<float>(m_pEAXCar->GetAttributes().GINSU_Decel_MinRPM())+static_cast<float>(range)*m_pEAXCar->GetAttributes().GINSU_DECEL_FADE_OUT());
    CrossFadesPoints[2].y=1.0f;
    CrossFadesPoints[3].x=static_cast<float>(static_cast<float>(m_pEAXCar->GetAttributes().GINSU_Decel_MaxRPM())-static_cast<float>(range)*m_pEAXCar->GetAttributes().GINSU_DECEL_FADE_IN());
    CrossFadesPoints[3].y=1.0f;
    CrossFadesPoints[4].x=static_cast<float>(m_pEAXCar->GetAttributes().GINSU_Decel_MaxRPM());
    CrossFadesPoints[4].y=0.0f;
}


void SFXCTL_HybridMotor::UpdateMixerOutputs()
{
    bool outputOn=false;
    if (m_pEAXCar->GetVelocityMagnitudeMPH()>30.0f && std::fabs(m_AvgDeltaRPM.GetValue())<30.0f) outputOn=m_fRunningTime>static_cast<float>(tSteadyDuration)+3.0f;
    else tSteadyDuration=m_fRunningTime;
    if (outputOn) {
        if (SteadyFrameCnt==0) {
            SteadyFrameCnt=static_cast<unsigned short>(g_pEAXSound->Random(150)+60);
            m_pEngineCtl->bPlayCompression=true;
        }
        --SteadyFrameCnt;
    } else tSteadyDuration=m_fRunningTime;
    int target=outputOn?32767:0;
    int upper=static_cast<int>(static_cast<unsigned int>(GetOutputBlockPtr()[0])+983u);
    int lower=static_cast<int>(static_cast<unsigned int>(GetOutputBlockPtr()[0])-196u);
    GetOutputBlockPtr()[0]=target>upper?upper:(target<lower?lower:target);
    float delta=std::fabs(m_AvgDeltaRPM.GetLastRecordedValue());
    float percent=1.0f-(static_cast<float>(m_pEAXCar->GetAttributes().AccelDeltaRPMThreshold())-delta)/m_pEAXCar->GetAttributes().AccelDeltaRPMThreshold();
    const float storedPercent=static_cast<float>(percent);
    if (!(percent>0.0f)) percent=0.0f;
    else percent=storedPercent<1.0f?storedPercent:1.0f;
    target=static_cast<int>(percent*32767.0f);
    upper=static_cast<int>(static_cast<unsigned int>(GetOutputBlockPtr()[1])+3000u);
    lower=static_cast<int>(static_cast<unsigned int>(GetOutputBlockPtr()[1])-3000u);
    int output=target>upper?upper:(target<lower?lower:target);
    if (!m_pEngineCtl->mPcWasRedlining && m_pEngineCtl->bIsRedlining) mPcDeltaRpmHistory=output/2;
    if (!m_pShiftingCtl->IsActive() && static_cast<float>(GetPhysCar()->GetWheelsOnGround())>0.0f) GetOutputBlockPtr()[1]=output;
    if (m_pEngineCtl->bIsRedlining) GetOutputBlockPtr()[1]=mPcDeltaRpmHistory;
}


SndBase* SFXCTL_HybridMotor::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_HybridMotor;
}

// Complete native engine mixing paths; evidence records the different single
// and dual smoothing operands and the native intermediate float stores.
#pragma optimize("y", off)
void SFXCTL_HybridMotor::UpdateSingleMixEng(float t )
{
    Slope TrqThreshold(0.0f, 1.0f, 0.0f, 35.0f);
    const float AccelDecelMix = TrqThreshold.GetValue(m_pEngineCtl->GetEngTorque());
    const float DeltaRPM = static_cast<float>(std::fabs(
        static_cast<float>(m_AvgDeltaRPM.GetValue()) + 10.0f));
    const float adt = m_pEAXCar->GetAttributes().AccelDeltaRPMThreshold();
    float accelThreshold = 1.0f -
        (static_cast<float>(adt) - DeltaRPM) / adt;
    PercentOfAccelThreshold = static_cast<float>(accelThreshold);
    const float storedAccelThreshold = static_cast<float>(accelThreshold);
    if (!(accelThreshold > 0.0f)) accelThreshold = 0.0f;
    else accelThreshold = storedAccelThreshold < 1.0f ? storedAccelThreshold : 1.0f;
    PercentOfAccelThreshold = static_cast<float>(accelThreshold);
    const float decelDelta = m_pEAXCar->GetAttributes().DecelDeltaRPMThreshold();
    float decelThreshold = 1.0f -
        (static_cast<float>(decelDelta) - DeltaRPM) / decelDelta;
    PercentOfDecelThreshold = static_cast<float>(decelThreshold);
    const float storedDecelThreshold = static_cast<float>(decelThreshold);
    if (!(decelThreshold > 0.0f)) decelThreshold = 0.0f;
    else decelThreshold = storedDecelThreshold < 1.0f ? storedDecelThreshold : 1.0f;
    PercentOfDecelThreshold = static_cast<float>(decelThreshold);

    bool USE_SMOOTHING = true;
    if (GetPhysCar()->IsShifting() ||
        m_pShiftingCtl->eShiftState == static_cast<SHIFT_STAGE>(3) ||
        m_pShiftingCtl->eShiftState != static_cast<SHIFT_STAGE>(0)) {
        if (m_pShiftingCtl->eShiftState == static_cast<SHIFT_STAGE>(2) ||
            (m_pShiftingCtl->eShiftState == static_cast<SHIFT_STAGE>(7) &&
             m_pEAXCar->IsAccelerating())) USE_SMOOTHING = false;
    } else if (m_pAccelTranCtl->eAccelTransFxState != static_cast<FX_ACCEL_STATE>(0) &&
               m_pAccelTranCtl->eAccelTransFxState == static_cast<FX_ACCEL_STATE>(1)) {
        USE_SMOOTHING = false;
    }

    EngineMix AccelMix;
    EngineMix DecelMix;
    EngineMix newmix;
    Attrib::Gen::engineaudio& attributes = m_pEAXCar->GetAttributes();
    AccelMix.Cutoff = m_pEngineCtl->m_DistanceFltr;
    AccelMix.Aems = static_cast<float>(
        (static_cast<float>(attributes.AEMSMix_L_RPM()) - attributes.AEMSMix_S_RPM()) *
        accelThreshold + attributes.AEMSMix_S_RPM());
    AccelMix.AccelGinsu = static_cast<float>(
        (static_cast<float>(attributes.GINSUMix_L_RPM()) - attributes.GINSUMix_S_RPM()) *
        accelThreshold + attributes.GINSUMix_S_RPM());
    DecelMix.Aems = static_cast<float>(
        (static_cast<float>(attributes.DECEL_AEMSMix_L_RPM()) - attributes.DECEL_AEMSMix_S_RPM()) *
        decelThreshold + attributes.DECEL_AEMSMix_S_RPM());
    const float& negativeAccelerationStart = attributes.Ginsu_ACL_Neg_S_RPM();
    DecelMix.AccelGinsu = static_cast<float>(
        (static_cast<float>(attributes.GinsuNegativeAccelerationMixRpm()) -
         static_cast<const volatile float&>(attributes.GinsuNegativeAccelerationMixRpm())) * PercentOfDecelThreshold +
        negativeAccelerationStart);
    DecelMix.Cutoff = static_cast<int>(m_pEAXCar->GetAttributes().GINSU_LowPassCutoff());
    if (DecelMix.Cutoff >= m_pEngineCtl->m_DistanceFltr)
        DecelMix.Cutoff = m_pEngineCtl->m_DistanceFltr;
    newmix.Aems = static_cast<float>(
        (static_cast<float>(AccelMix.Aems) - DecelMix.Aems) * AccelDecelMix + DecelMix.Aems);
    newmix.DecelGinsu = static_cast<float>(static_cast<float>(AccelDecelMix) * 0.0f);
    newmix.AccelGinsu = static_cast<float>(
        (static_cast<float>(AccelMix.AccelGinsu) - DecelMix.AccelGinsu) * AccelDecelMix + DecelMix.AccelGinsu);
    newmix.Cutoff = static_cast<int>(
        (static_cast<float>(AccelMix.Cutoff) - DecelMix.Cutoff) * AccelDecelMix + DecelMix.Cutoff);
    if (USE_SMOOTHING) {
        // The single-engine carrier compares each new value with bounds made
        // from that same value. Preserve those operands, including NaNs.
        const float upperAems = static_cast<float>(newmix.Aems) + 0.2f;
        const float lowerAems = static_cast<float>(newmix.Aems) - 0.2f;
        m_EngineMix.Aems = static_cast<float>(newmix.Aems > upperAems ? upperAems :
            (newmix.Aems < lowerAems ? lowerAems : static_cast<float>(newmix.Aems)));
        const float upperAccel = static_cast<float>(newmix.AccelGinsu) + 0.2f;
        const float lowerAccel = static_cast<float>(newmix.AccelGinsu) - 0.2f;
        m_EngineMix.AccelGinsu = static_cast<float>(newmix.AccelGinsu > upperAccel ? upperAccel :
            (newmix.AccelGinsu < lowerAccel ? lowerAccel : static_cast<float>(newmix.AccelGinsu)));
        const float upperDecel = static_cast<float>(newmix.DecelGinsu) + 0.2f;
        const float lowerDecel = static_cast<float>(newmix.DecelGinsu) - 0.2f;
        m_EngineMix.DecelGinsu = static_cast<float>(newmix.DecelGinsu > upperDecel ? upperDecel :
            (newmix.DecelGinsu < lowerDecel ? lowerDecel : static_cast<float>(newmix.DecelGinsu)));
        const int upperCutoff = static_cast<int>(static_cast<unsigned int>(newmix.Cutoff) + 6000u);
        const int lowerCutoff = static_cast<int>(static_cast<unsigned int>(newmix.Cutoff) - 6000u);
        m_EngineMix.Cutoff = newmix.Cutoff > upperCutoff ? upperCutoff :
            (newmix.Cutoff < lowerCutoff ? lowerCutoff : newmix.Cutoff);
    } else m_EngineMix = newmix;

    const volatile float mixerScale = 32767.0f;
    const int filterRatio = static_cast<int>(static_cast<float>(m_EngineMix.Cutoff) *
        3.9999998989515007e-05f * mixerScale);
    const int filter = NFSMixShape::GetCurveOutput(SHAPE_UP_ONE_MIN_EQPWR_SQ, filterRatio, true);
    m_GinsuLPFVal = static_cast<float>(static_cast<int>(25000u - static_cast<unsigned int>(filter)));
    const float EngineCtlVolFactor = static_cast<float>(m_pEngineCtl->m_iEngineVol) *
        3.0518509447574615e-05f;
    int VolAEMS = static_cast<int>(static_cast<float>(m_pEAXCar->GetAttributes().AEMSVol()) *
        EngineCtlVolFactor * m_EngineMix.Aems);
    int VolAccelGinsu = static_cast<int>(static_cast<float>(m_pEAXCar->GetAttributes().GINSUAccelVol()) *
        m_EngineMix.AccelGinsu * EngineCtlVolFactor);
    int VolDecelGinsu = static_cast<int>(static_cast<float>(m_pEAXCar->GetAttributes().GinsuDecelVol()) *
        m_EngineMix.DecelGinsu * EngineCtlVolFactor);
    if (USE_SMOOTHING) {
        const int upperAems = static_cast<int>(static_cast<unsigned int>(m_EngVolAEMS) + 7000u);
        const int lowerAems = static_cast<int>(static_cast<unsigned int>(m_EngVolAEMS) - 7000u);
        VolAEMS = VolAEMS > upperAems ? upperAems : (VolAEMS < lowerAems ? lowerAems : VolAEMS);
        m_EngVolAEMS = VolAEMS;
        const int upperAccel = static_cast<int>(static_cast<unsigned int>(m_EngVolAccelGinsu) + 7000u);
        const int lowerAccel = static_cast<int>(static_cast<unsigned int>(m_EngVolAccelGinsu) - 7000u);
        VolAccelGinsu = VolAccelGinsu > upperAccel ? upperAccel :
            (VolAccelGinsu < lowerAccel ? lowerAccel : VolAccelGinsu);
        m_EngVolAccelGinsu = VolAccelGinsu;
        const int upperDecel = static_cast<int>(static_cast<unsigned int>(m_EngVolDecelGinsu) + 7000u);
        const int lowerDecel = static_cast<int>(static_cast<unsigned int>(m_EngVolDecelGinsu) - 7000u);
        VolDecelGinsu = VolDecelGinsu > upperDecel ? upperDecel :
            (VolDecelGinsu < lowerDecel ? lowerDecel : VolDecelGinsu);
    } else {
        m_EngVolAEMS = VolAEMS;
        m_EngVolAccelGinsu = VolAccelGinsu;
    }
    m_EngVolDecelGinsu = VolDecelGinsu;
    m_EngVolRedLine = static_cast<int>(static_cast<float>(m_pEAXCar->GetAttributes().AEMSVol()) *
        EngineCtlVolFactor);
}
#pragma optimize("", on)

void SFXCTL_HybridMotor::UpdateDualMixEng(float t )
{
    Slope TrqThreshold(0.0f, 1.0f, 0.0f, 35.0f);
    const float AccelDecelMix = TrqThreshold.GetValue(m_pEngineCtl->GetEngTorque());
    const float DeltaRPM = static_cast<float>(std::fabs(
        static_cast<float>(m_AvgDeltaRPM.GetValue()) + 10.0f));
    const float adt = m_pEAXCar->GetAttributes().AccelDeltaRPMThreshold();
    float accelThreshold = 1.0f -
        (static_cast<float>(adt) - DeltaRPM) / adt;
    PercentOfAccelThreshold = static_cast<float>(accelThreshold);
    const float storedAccelThreshold = static_cast<float>(accelThreshold);
    if (!(accelThreshold > 0.0f)) accelThreshold = 0.0f;
    else accelThreshold = storedAccelThreshold < 1.0f ? storedAccelThreshold : 1.0f;
    PercentOfAccelThreshold = static_cast<float>(accelThreshold);
    const float decelDelta = m_pEAXCar->GetAttributes().DecelDeltaRPMThreshold();
    float decelThreshold = 1.0f -
        (static_cast<float>(decelDelta) - DeltaRPM) / decelDelta;
    PercentOfDecelThreshold = static_cast<float>(decelThreshold);
    const float storedDecelThreshold = static_cast<float>(decelThreshold);
    if (!(decelThreshold > 0.0f)) decelThreshold = 0.0f;
    else decelThreshold = storedDecelThreshold < 1.0f ? storedDecelThreshold : 1.0f;
    PercentOfDecelThreshold = static_cast<float>(decelThreshold);

    bool USE_SMOOTHING = true;
    if (!m_pEAXCar->GetPhysicsCTL()->NISRevingEnabled) {
        if (GetPhysCar()->IsShifting() ||
            m_pShiftingCtl->eShiftState == static_cast<SHIFT_STAGE>(3) ||
            m_pShiftingCtl->eShiftState != static_cast<SHIFT_STAGE>(0)) {
            if (m_pShiftingCtl->eShiftState == static_cast<SHIFT_STAGE>(2)) USE_SMOOTHING = false;
        } else if (m_pAccelTranCtl->eAccelTransFxState != static_cast<FX_ACCEL_STATE>(0) &&
                   m_pAccelTranCtl->eAccelTransFxState == static_cast<FX_ACCEL_STATE>(1)) {
            USE_SMOOTHING = false;
        }
    }

    EngineMix AccelMix;
    EngineMix DecelMix;
    EngineMix newmix;
    Attrib::Gen::engineaudio& attributes = m_pEAXCar->GetAttributes();
    AccelMix.Aems = static_cast<float>(
        (static_cast<float>(attributes.AEMSMix_L_RPM()) - attributes.AEMSMix_S_RPM()) *
        accelThreshold + attributes.AEMSMix_S_RPM());
    AccelMix.AccelGinsu = static_cast<float>(
        (static_cast<float>(attributes.GINSUMix_L_RPM()) - attributes.GINSUMix_S_RPM()) *
        accelThreshold + attributes.GINSUMix_S_RPM());
    DecelMix.Aems = static_cast<float>(
        (static_cast<float>(attributes.DECEL_AEMSMix_L_RPM()) - attributes.DECEL_AEMSMix_S_RPM()) *
        decelThreshold + attributes.DECEL_AEMSMix_S_RPM());
    DecelMix.DecelGinsu = static_cast<float>(
        (static_cast<float>(attributes.DECEL_GINSUMix_L_RPM()) - attributes.DECEL_GINSUMix_S_RPM()) *
        decelThreshold + attributes.DECEL_GINSUMix_S_RPM());
    const float aemsCrossfade = static_cast<float>(1.0f - DecelCrossfadeMix.GetValue(m_GinsuScaledRPM));
    const float aemsGraphValue = DecelCrossfadeMix.GetValue(m_GinsuScaledRPM);
    DecelMix.Aems = static_cast<float>(aemsGraphValue * DecelMix.Aems + aemsCrossfade);
    const float decelGraphValue = DecelCrossfadeMix.GetValue(m_GinsuScaledRPM);
    DecelMix.DecelGinsu = static_cast<float>(decelGraphValue * DecelMix.DecelGinsu);
    const float& negativeAccelerationStart = m_pEAXCar->GetAttributes().Ginsu_ACL_Neg_S_RPM();
    DecelMix.AccelGinsu = static_cast<float>(
        (static_cast<float>(attributes.GinsuNegativeAccelerationMixRpm()) -
         static_cast<const volatile float&>(attributes.GinsuNegativeAccelerationMixRpm())) * PercentOfDecelThreshold +
        negativeAccelerationStart);
    DecelMix.Cutoff = static_cast<int>(m_pEAXCar->GetAttributes().GINSU_LowPassCutoff());
    if (DecelMix.Cutoff >= m_pEngineCtl->m_DistanceFltr)
        DecelMix.Cutoff = m_pEngineCtl->m_DistanceFltr;
    newmix.Aems = static_cast<float>(
        (static_cast<float>(AccelMix.Aems) - DecelMix.Aems) * AccelDecelMix + DecelMix.Aems);
    newmix.DecelGinsu = static_cast<float>(
        -static_cast<float>(DecelMix.DecelGinsu) * AccelDecelMix + DecelMix.DecelGinsu);
    newmix.AccelGinsu = static_cast<float>(
        (static_cast<float>(AccelMix.AccelGinsu) - DecelMix.AccelGinsu) * AccelDecelMix + DecelMix.AccelGinsu);
    newmix.Cutoff = static_cast<int>(
        (25000.0f - DecelMix.Cutoff) * AccelDecelMix + DecelMix.Cutoff);
    m_bAEMSLPF = false;
    if (USE_SMOOTHING) {
        const float upperAems = static_cast<float>(m_EngineMix.Aems) + 0.2f;
        const float lowerAems = static_cast<float>(m_EngineMix.Aems) - 0.2f;
        m_EngineMix.Aems = static_cast<float>(newmix.Aems > upperAems ? upperAems :
            (newmix.Aems < lowerAems ? lowerAems : static_cast<float>(newmix.Aems)));
        const float upperAccel = static_cast<float>(m_EngineMix.AccelGinsu) + 0.2f;
        const float lowerAccel = static_cast<float>(m_EngineMix.AccelGinsu) - 0.2f;
        m_EngineMix.AccelGinsu = static_cast<float>(newmix.AccelGinsu > upperAccel ? upperAccel :
            (newmix.AccelGinsu < lowerAccel ? lowerAccel : static_cast<float>(newmix.AccelGinsu)));
        const float upperDecel = static_cast<float>(m_EngineMix.DecelGinsu) + 0.2f;
        const float lowerDecel = static_cast<float>(m_EngineMix.DecelGinsu) - 0.2f;
        m_EngineMix.DecelGinsu = static_cast<float>(newmix.DecelGinsu > upperDecel ? upperDecel :
            (newmix.DecelGinsu < lowerDecel ? lowerDecel : static_cast<float>(newmix.DecelGinsu)));
        const int upperCutoff = static_cast<int>(static_cast<unsigned int>(m_EngineMix.Cutoff) + 6000u);
        const int lowerCutoff = static_cast<int>(static_cast<unsigned int>(m_EngineMix.Cutoff) - 6000u);
        m_EngineMix.Cutoff = newmix.Cutoff > upperCutoff ? upperCutoff :
            (newmix.Cutoff < lowerCutoff ? lowerCutoff : newmix.Cutoff);
    } else m_EngineMix = newmix;

    m_GinsuLPFVal = static_cast<float>(NFSMixShape::GetCurveOutput(
        SHAPE_UP_ONE_MIN_EQPWR_SQ, m_EngineMix.Cutoff, true));
    int filter = m_EngineMix.Cutoff;
    if (filter >= m_pEngineCtl->m_DistanceFltr) filter = m_pEngineCtl->m_DistanceFltr;
    m_GinsuLPFVal = static_cast<float>(filter);
    const float EngineCtlVolFactor = static_cast<float>(m_pEngineCtl->m_iEngineVol) *
        3.0518509447574615e-05f;
    const float decelAemsVolume = m_pEAXCar->GetAttributes().DECEL_AEMSVol();
    const int tempAEMVol = static_cast<int>(
        (static_cast<float>(m_pEAXCar->GetAttributes().AEMSVol()) - decelAemsVolume) *
        AccelDecelMix + decelAemsVolume);
    int VolAEMS = static_cast<int>(static_cast<float>(tempAEMVol) * EngineCtlVolFactor * m_EngineMix.Aems);
    int VolAccelGinsu = static_cast<int>(static_cast<float>(m_pEAXCar->GetAttributes().GINSUAccelVol()) *
        m_EngineMix.AccelGinsu * EngineCtlVolFactor);
    int VolDecelGinsu = static_cast<int>(static_cast<float>(m_pEAXCar->GetAttributes().GinsuDecelVol()) *
        m_EngineMix.DecelGinsu * EngineCtlVolFactor);
    if (USE_SMOOTHING) {
        const int upperAems = static_cast<int>(static_cast<unsigned int>(m_EngVolAEMS) + 7000u);
        const int lowerAems = static_cast<int>(static_cast<unsigned int>(m_EngVolAEMS) - 7000u);
        VolAEMS = VolAEMS > upperAems ? upperAems : (VolAEMS < lowerAems ? lowerAems : VolAEMS);
        m_EngVolAEMS = VolAEMS;
        const int upperAccel = static_cast<int>(static_cast<unsigned int>(m_EngVolAccelGinsu) + 7000u);
        const int lowerAccel = static_cast<int>(static_cast<unsigned int>(m_EngVolAccelGinsu) - 7000u);
        VolAccelGinsu = VolAccelGinsu > upperAccel ? upperAccel :
            (VolAccelGinsu < lowerAccel ? lowerAccel : VolAccelGinsu);
        m_EngVolAccelGinsu = VolAccelGinsu;
        const int upperDecel = static_cast<int>(static_cast<unsigned int>(m_EngVolDecelGinsu) + 7000u);
        const int lowerDecel = static_cast<int>(static_cast<unsigned int>(m_EngVolDecelGinsu) - 7000u);
        VolDecelGinsu = VolDecelGinsu > upperDecel ? upperDecel :
            (VolDecelGinsu < lowerDecel ? lowerDecel : VolDecelGinsu);
    } else {
        m_EngVolAEMS = VolAEMS;
        m_EngVolAccelGinsu = VolAccelGinsu;
    }
    m_EngVolDecelGinsu = VolDecelGinsu;
    m_EngVolRedLine = static_cast<int>(static_cast<float>(m_pEAXCar->GetAttributes().AEMSVol()) *
        EngineCtlVolFactor);
}
