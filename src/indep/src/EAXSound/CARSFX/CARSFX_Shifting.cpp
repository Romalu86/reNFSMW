#include <DMixInputs.hpp>
#include "../../generated/attribsys/classes/shiftpattern.h"
#include "../../generated/attribsys/classes/engineaudio.h"
#include "../EAXCarState.hpp"
#include "../EAXSound.hpp"
extern int IsSoundEnabled;
#include "../eaxcar.hpp"
#include "../SND_GEN/ENGINES_AEMS2.h"
#include "../SND_GEN/MAIN_AEMS.h"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../SFXCTL/SFXCTL_AccelTrans.hpp"
#include "../SFXCTL/SFXCTL_Shifting.hpp"
#include "../carsfx/CARSFX_Shifting.hpp"

// PC TypeInfo 0x8efa54; all four original fields traced.
SndBase::TypeInfo CARSFX_Shift::s_TypeInfo = {static_cast<int>(0x20030u), const_cast<char*>("CARSFX_Shift"), &SndBase::s_TypeInfo, &CARSFX_Shift::CreateObject};


SndBase::TypeInfo* CARSFX_Shift::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_Shift::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int CARSFX_Shift::GetController(int index)
{
    switch (index)
    {
        case 0: return 2;
        case 1: return 3;
        case 2: return 7;
        default: return -1;
    }
}


void CARSFX_Shift::InitSFX()
{
    SndBase::InitSFX();
}


void CARSFX_Shift::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_pShiftCtl = static_cast<SFXCTL_Shifting*>(control); break;
    case 3: m_pAccelTransCtl = static_cast<SFXCTL_AccelTrans*>(control); break;
    case 7: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(control); break;
    }
}


void CARSFX_Shift::UpdateMixerOutputs()
{
    if (m_pShiftCtl->eShiftState == static_cast<SHIFT_STAGE>(1)) SetDMIX_Input(7, 0x7fff);
    else SetDMIX_Input(7, 0);
}


CARSFX_Shift::CARSFX_Shift()
{
    m_ShiftGear = 0;
    m_BrakePedal = 0;
    m_Disengage = 0;
    m_Engage = 0;
    m_AccelSnd = 0;
    m_DeccelSnd = 0;
    m_Whine = 0;
    m_pShiftCtl = 0;
    m_pShiftingPatternData = 0;
    m_pSweetnersData = 0;
}


void CARSFX_Shift::Destroy()
{
    if (m_DeccelSnd) {
        delete m_DeccelSnd;
        m_DeccelSnd = 0;
    }
    if (m_AccelSnd) {
        delete m_AccelSnd;
        m_AccelSnd = 0;
    }
    if (m_ShiftGear) {
        delete m_ShiftGear;
        m_ShiftGear = 0;
    }
    if (m_BrakePedal) {
        delete m_BrakePedal;
        m_BrakePedal = 0;
    }
    if (m_Disengage) {
        delete m_Disengage;
        m_Disengage = 0;
    }
    if (m_Engage) {
        delete m_Engage;
        m_Engage = 0;
    }
    if (m_Whine) {
        delete m_Whine;
        m_Whine = 0;
    }
}


CARSFX_Shift::~CARSFX_Shift()
{
    Destroy();
}


void CARSFX_Shift::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
    m_UGL=m_pEAXCar->m_TransmissionUGL;
    m_pShiftingPatternData=&m_pEAXCar->mShiftInfo;
    m_pSweetnersData=&m_pEAXCar->m_FEEngineAttribs;
}

// Native CRT initializer00885AB0 supplies these exact float32 bits.
Slope ShiftingAttackVolSlope(26000.0f,32767.0f,4000.0f,7000.0f);
extern int g_nArrayCosTable[513];


#pragma optimize("y", off)
void CARSFX_Shift::PlayDisengageSnd()
{
    if (!IsSoundEnabled) return;
    float RPM=GetPhysRPM();
    if (RPM<7000.0f) return;
    int nVol=m_pSweetnersData->Vol_ShiftSweets();
    nVol=(nVol*static_cast<int>(ShiftingAttackVolSlope.GetValue(RPM)))>>15;
    nVol=(nVol*GetDMixLevelOutput(4))>>15;
    g_pEAXSound->SetCsisName(const_cast<char*>("SND ShiftDisEngage"));
    m_Disengage=new Csis::CAR_SWTN(0,m_pEAXCar->GetAttributes().CarID(),static_cast<int>(GetPhysRPM()),nVol,GetDMixAzimuthOutput(0),0,0);
}
#pragma optimize("", on)


#pragma optimize("y", off)
void CARSFX_Shift::PlayEngageSnd()
{
    if (!IsSoundEnabled) return;
    float RPM=m_pShiftCtl->RPM_AtShift;
    if (RPM<7000.0f) return;
    int nVol=m_pSweetnersData->Vol_ShiftSweets();
    nVol=(nVol*static_cast<int>(ShiftingAttackVolSlope.GetValue(RPM)))>>15;
    nVol=(nVol*GetDMixLevelOutput(3))>>15;
    g_pEAXSound->SetCsisName(const_cast<char*>("SND ShiftDisengage"));
    m_Engage=new Csis::CAR_SWTN(1,m_pEAXCar->GetAttributes().CarID(),static_cast<int>(GetPhysRPM()),nVol,GetDMixAzimuthOutput(0),0,0);
}
#pragma optimize("", on)


void CARSFX_Shift::PlayAccelSnd()
{
    if (!IsSoundEnabled) return;
    float RPM=m_pShiftCtl->RPM_AtShift;
    int nVol=m_pSweetnersData->Vol_ShiftSweets();
    nVol=(nVol*static_cast<int>(ShiftingAttackVolSlope.GetValue(RPM)))>>15;
    nVol=(nVol*GetDMixLevelOutput(5))>>15;
    m_AccelSnd=new Csis::CAR_SWTN(1,m_pEAXCar->GetAttributes().CarID(),static_cast<int>(GetPhysRPM()),nVol,GetDMixAzimuthOutput(0),0,0);
}


#pragma inline_depth(0)
void CARSFX_Shift::PlayDecelSnd()
{
    if (!IsSoundEnabled) return;
    float RPM=m_pShiftCtl->RPM_AtShift;
    int nVol=m_pSweetnersData->Vol_ShiftSweets();
    nVol=(nVol*static_cast<int>(ShiftingAttackVolSlope.GetValue(RPM)))>>15;
    nVol=(nVol*GetDMixLevelOutput(6))>>15;
    m_DeccelSnd=new Csis::CAR_SWTN(0,m_pEAXCar->GetAttributes().CarID(),static_cast<int>(GetPhysRPM()),nVol,GetDMixAzimuthOutput(0),0,0);
}
#pragma inline_depth()


void CARSFX_Shift::PlayGearWhine()
{
    if (!IsSoundEnabled) return;
    if (!m_Whine) {
        g_pEAXSound->SetCsisName(const_cast<char*>("Csis:Whine"));
        m_Whine=new Csis::CAR_WHINE(0,0,0,0,0,0,25000,0,32767);
        if (!(m_Whine)) return;
        m_Whine->GetRefCount();
    }
    if (!m_Whine) return;
    float whine_vol=GetDMixLevelOutput(8);
    float scale;
    if (m_pEAXCar->GetPhysCar()->GetMaxRPM()>0.0f) scale=(GetPhysRPM())/m_pEAXCar->GetPhysCar()->GetMaxRPM();
    else scale=0.0f;
    m_Whine->SetVOL(static_cast<int>(scale*whine_vol));
    m_Whine->SetCOMMON_PARAMETERS_AZIMUTH(GetDMixAzimuthOutput(0));
    m_Whine->SetRPM(static_cast<int>(GetPhysRPM()));
    m_Whine->CommitMemberData();
}


void CARSFX_Shift::PlayShiftSnd()
{
    int tempVol=m_pShiftCtl->IsUpshifting()?m_pShiftingPatternData->Up_Vol_Shift():m_pShiftingPatternData->Down_Vol_Shift();
    float liveScale=(static_cast<float>(static_cast<int>(GetPhysRPM()))-1500.0f)*0.0001538461510790512f;
    float RPMDifScale=static_cast<float>(liveScale);
    if (!(liveScale>0.0f)) RPMDifScale=0.0f;
    else if (RPMDifScale>=1.0f) RPMDifScale=1.0f;
    float ShiftVolScale=(RPMDifScale)*0.9f+0.1f;
    int tableIndex=static_cast<int>(ShiftVolScale*-512.0f+512.0f);
    tempVol=(tempVol*g_nArrayCosTable[tableIndex])>>15;
    int nDMixOut=m_pShiftCtl->IsUpshifting()?GetDMixLevelOutput(1):GetDMixLevelOutput(2);
    tempVol=(tempVol*nDMixOut)>>15;
    if (m_ShiftGear) { delete m_ShiftGear; m_ShiftGear=0; }
    int SampleID=m_pShiftCtl->IsUpshifting()?1:0;
    int CameraView=m_pEAXCar->GetPOV()==0;
    g_pEAXSound->SetCsisName(const_cast<char*>("SND: Shift"));
    m_ShiftGear=new Csis::FX_SHIFTING_01(SampleID,tempVol,4096,GetDMixAzimuthOutput(0),static_cast<Csis::FXSHIFTING01TypeType>(0),CameraView);
}


void CARSFX_Shift::PlayBrakesMashed()
{
    if (!IsSoundEnabled || m_BrakePedal) return;
    int nDMixOut=GetDMixLevelOutput(10);
    int CameraView=m_pEAXCar->GetPOV()==0;
    g_pEAXSound->SetCsisName(const_cast<char*>("SND: BrakeMash"));
    m_BrakePedal=new Csis::FX_SHIFTING_01(2,nDMixOut,4096,GetDMixAzimuthOutput(0),static_cast<Csis::FXSHIFTING01TypeType>(0),CameraView);
    if (m_BrakePedal) m_BrakePedal->GetRefCount();
}


void CARSFX_Shift::UpdateParams(float t)
{
    SndBase::UpdateParams(t);
    if (m_DeccelSnd && m_DeccelSnd->GetRefCount()<=1) { delete m_DeccelSnd; m_DeccelSnd=0; }
    if (m_AccelSnd && m_AccelSnd->GetRefCount()<=1) { delete m_AccelSnd; m_AccelSnd=0; }
    if (m_Disengage && m_Disengage->GetRefCount()<=1) { delete m_Disengage; m_Disengage=0; }
    if (m_Engage && m_Engage->GetRefCount()<=1) { delete m_Engage; m_Engage=0; }
    if (m_pShiftCtl->m_bNeed_ShiftGearSnd) PlayShiftSnd();
    if (m_pShiftCtl->m_bNeed_DisengageSnd) PlayDisengageSnd();
    if (m_pShiftCtl->m_bNeed_EngageSnd) PlayEngageSnd();
    if (m_pShiftCtl->m_bNeed_AccelSnd) PlayAccelSnd();
    if (m_pShiftCtl->m_bNeed_DeccelSnd) PlayDecelSnd();
    if (m_pShiftCtl->m_bShouldBeWhining) PlayGearWhine();
    else if (m_Whine) { delete m_Whine; m_Whine=0; }
    if (m_pShiftCtl->m_bBrakePedalMashed) PlayBrakesMashed();
    else if (m_BrakePedal) { delete m_BrakePedal; m_BrakePedal=0; }
}


void CARSFX_Shift::ProcessUpdate()
{
    if (!g_EAXIsPaused()) return;
    if (m_DeccelSnd) { m_DeccelSnd->SetVOL(0); m_DeccelSnd->CommitMemberData(); }
    if (m_AccelSnd) { m_AccelSnd->SetVOL(0); m_AccelSnd->CommitMemberData(); }
    if (m_ShiftGear) { m_ShiftGear->SetVolume(0); m_ShiftGear->CommitMemberData(); }
    if (m_BrakePedal) { m_BrakePedal->SetVolume(0); m_BrakePedal->CommitMemberData(); }
    if (m_Disengage) { m_Disengage->SetVOL(0); m_Disengage->CommitMemberData(); }
    if (m_Engage) { m_Engage->SetVOL(0); m_Engage->CommitMemberData(); }
    if (m_Whine) { m_Whine->SetVOL(0); m_Whine->CommitMemberData(); }
}


SndBase* CARSFX_Shift::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_Shift;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_Shift;
}
