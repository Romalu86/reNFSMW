#include <DMixInputs.hpp>
extern int IsSoundEnabled;
#include "../../../bware/inc/bware.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../EAXCarState.hpp"
#include "../EAXSound.hpp"
#include "../eaxcar.hpp"
#include "../SND_GEN/MAIN_AEMS.h"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../SFXCTL/SFXCTL_Shifting.hpp"
#include "../carsfx/CARSFX_Nitrous.hpp"

// PC TypeInfo 0x8efb6c; all four original fields traced.
SndBase::TypeInfo CARSFX_Nitrous::s_TypeInfo = {static_cast<int>(0x20050u), const_cast<char*>("CARSFX_Nitrous"), &SndBase::s_TypeInfo, &CARSFX_Nitrous::CreateObject};


SndBase::TypeInfo* CARSFX_Nitrous::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_Nitrous::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int CARSFX_Nitrous::GetController(int index)
{
    switch (index)
    {
        case 0: return 7;
        case 1: return 2;
        default: return -1;
    }
}


void CARSFX_Nitrous::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_pShiftCtl = static_cast<SFXCTL_Shifting*>(control); break;
    case 7: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(control); break;
    }
}


void CARSFX_Nitrous::Destroy()
{
    delete m_NitrousControl;
    Csis::FX_PURGE* purge = m_NitrousPurge;
    m_NitrousControl = 0;
    delete purge;
    m_NitrousPurge = 0;
}


void CARSFX_Nitrous::InitSFX()
{
    SndBase::InitSFX();
    Enable();
}


CARSFX_Nitrous::CARSFX_Nitrous()
{
    m_NitrousControl = 0;
    eNitrousState = static_cast<eSFX_NITROUS>(0);
    m_NitrousPurge = 0;
    m_pShiftCtl = 0;
}


CARSFX_Nitrous::~CARSFX_Nitrous()
{
    Destroy();
}


void CARSFX_Nitrous::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    m_UGL=m_pEAXCar->m_NOSUGL;
    m_NitrousPitchBoost.Initialize(0.0f,0.0f,1,static_cast<eCURVETYPE>(0));
}


void CARSFX_Nitrous::Stop()
{
    GetOutputBlockPtr()[1]=0;
    if (m_NitrousControl) {
        m_NitrousControl->SetNIT_STOP(1);
        m_NitrousControl->CommitMemberData();
    }
}


int CARSFX_Nitrous::Play(int type, int volume , int azimuth )
{
    if (!IsEnabled() || IsSoundEnabled!=1) return 0;
    int mixerVolume=GetDMixLevelOutput(1);
    if (m_NitrousControl) { delete m_NitrousControl; m_NitrousControl=0; }
    g_pEAXSound->SetCsisName(this);
    m_NitrousControl=new Csis::FX_NITROUS(type,mixerVolume,GetDMixAzimuthOutput(0),0,0,25000,0,32767,0);
    m_NitrousControl->GetRefCount();
    GetOutputBlockPtr()[1]=INIS::Exists() ? 0 : 32767;
    return 0;
}


void CARSFX_Nitrous::PlayPurge()
{
    GetPhysCar()->SetNosEmptyFlag(false);
    if (m_NitrousPurge) { delete m_NitrousPurge; m_NitrousPurge=0; }
    g_pEAXSound->SetCsisName(this);
    m_NitrousPurge=new Csis::FX_PURGE(0,0,0,0,25000,0,32767,0);
    GetOutputBlockPtr()[2]=INIS::Exists() ? 0 : 32767;
}


void CARSFX_Nitrous::UpdateParams(float t )
{
    if (((objectID>>16)&255)!=2 || !IsEnabled()) return;
    bStringHash("GB_NOS");
    if (eNitrousState==static_cast<eSFX_NITROUS>(0)) {
        if (m_pEAXCar->GetPhysCar()->GetNitroFlag()) {
            eNitrousState=static_cast<eSFX_NITROUS>(1);
            Play(0,0,m_pEAXCar->GetRotation());
            m_NitrousPitchBoost.Initialize(0.0f,1.0f,400,static_cast<eCURVETYPE>(0));
        }
    } else if (eNitrousState==static_cast<eSFX_NITROUS>(1)) {
        if (!m_pEAXCar->GetPhysCar()->GetNitroFlag()) {
            if (m_NitrousControl) Stop();
            m_NitrousPitchBoost.Initialize(m_NitrousPitchBoost.GetValue(),0.0f,1000,static_cast<eCURVETYPE>(0));
            eNitrousState=static_cast<eSFX_NITROUS>(0);
        }
    }
    if (GetPhysCar()->GetNosEmptyFlag() && !m_NitrousPurge) PlayPurge();
}


void CARSFX_Nitrous::ProcessUpdate()
{
    if (m_NitrousControl) {
        if (INIS::Exists()) { SetDMIX_Input(1,0); SetDMIX_Input(2,0); }
        if (m_NitrousControl->GetRefCount()<=1) {
            delete m_NitrousControl;
            m_NitrousControl=0;
        } else {
            m_NitrousControl->SetNIT_volume(GetDMixLevelOutput(1));
            m_NitrousControl->SetNIT_azimuth(GetDMixAzimuthOutput(0));
            m_NitrousControl->SetPitch(GetDMixPitchOutput(3));
            m_NitrousControl->SetFilter_Effects_LoPass(GetDMixLevelOutput(4));
            m_NitrousControl->CommitMemberData();
        }
    }
    if (m_NitrousPurge) {
        if (m_NitrousPurge->GetRefCount()<=1) {
            delete m_NitrousPurge;
            m_NitrousPurge=0;
        } else {
            m_NitrousPurge->SetPURGE_volume(GetDMixLevelOutput(2));
            m_NitrousPurge->SetPURGE_azimuth(GetDMixAzimuthOutput(0));
            m_NitrousPurge->SetPURGE_pitch(4096);
            m_NitrousPurge->CommitMemberData();
        }
    }
}


SndBase* CARSFX_Nitrous::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_Nitrous;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_Nitrous;
}
