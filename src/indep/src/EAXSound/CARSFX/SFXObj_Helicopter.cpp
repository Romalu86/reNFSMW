#include <DMixInputs.hpp>
#include "../SimStates/EAX_HeliState.hpp"
#include "../EAXSound.hpp"
#include "../SND_GEN/MAIN_AEMS.h"
#include "../SFXCTL/sfxctl_helicopter.hpp"
#include "../carsfx/SFXObj_Helicopter.hpp"

// PC TypeInfo 0x8efd68; all four original fields traced.
SndBase::TypeInfo SFXObj_Helicopter::s_TypeInfo = {static_cast<int>(0xb0000u), const_cast<char*>("SFXObj_Helicopter"), &SndBase::s_TypeInfo, &SFXObj_Helicopter::CreateObject};


SndBase::TypeInfo* SFXObj_Helicopter::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_Helicopter::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXObj_Helicopter::GetController(int index)
{
    return index == 0 ? 0 : -1;
}


void SFXObj_Helicopter::UpdateParams(float t )
{

}


void SFXObj_Helicopter::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void SFXObj_Helicopter::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 0: m_pHeliCtl = static_cast<SFXCTL_Helicopter*>(control); break;
    }
}


void SFXObj_Helicopter::Destroy()
{
    delete m_pCsisHeli;
    m_pCsisHeli = 0;
}


SFXObj_Helicopter::~SFXObj_Helicopter()
{
    Destroy();
}


SFXObj_Helicopter::SFXObj_Helicopter()
{
    m_pCsisHeli=0;
    m_HeliAemsData.hELI_Azmuth=0;
    m_HeliAemsData.hELI_Distance=0;
    m_HeliAemsData.hELI_FX_Dry=0;
    m_HeliAemsData.hELI_FX_Wet=0;
    m_HeliAemsData.hELI_ID=0;
    m_HeliAemsData.hELI_LowPass=16000;
    m_HeliAemsData.hELI_HiPass=0;
    m_HeliAemsData.hELI_Pitch_Offset=0;
    m_HeliAemsData.hELI_Speed=0;
    m_HeliAemsData.hELI_Stop=0;
    m_HeliAemsData.hELI_Volume=0;
    m_HeliAemsData.hELI_Rotation=0;
    m_pHeliCtl=0;
}


void SFXObj_Helicopter::InitSFX()
{
    g_pEAXSound->SetCsisName(this);
    m_pCsisHeli=new Csis::FX_Helicopter(
        m_HeliAemsData.hELI_ID,m_HeliAemsData.hELI_Pitch_Offset,m_HeliAemsData.hELI_Stop,
        m_HeliAemsData.hELI_Volume,m_HeliAemsData.hELI_Azmuth,m_HeliAemsData.hELI_Speed,
        m_HeliAemsData.hELI_Distance,m_HeliAemsData.hELI_LowPass,m_HeliAemsData.hELI_HiPass,
        m_HeliAemsData.hELI_FX_Dry,m_HeliAemsData.hELI_FX_Wet,m_HeliAemsData.hELI_Rotation);
    SndBase::InitSFX();
}


#pragma inline_depth(0)
void SFXObj_Helicopter::ProcessUpdate()
{
    if (m_pHeliCtl && m_pHeliCtl->m_pHeliState && m_pHeliCtl->m_pHeliState->IsSimUpdating()==true) {
        m_HeliAemsData.hELI_Speed=static_cast<int>(m_pHeliCtl->m_fspeed);
        m_HeliAemsData.hELI_Distance=static_cast<int>(m_pHeliCtl->m_fdist);
        int nazim=GetDMixAzimuthOutput(0);
        if (m_HeliAemsData.hELI_Distance>100) m_HeliAemsData.hELI_Distance=100;
        m_HeliAemsData.hELI_Rotation=m_pHeliCtl->m_Rotation;
        if (nazim>16384 && nazim<49152) m_HeliAemsData.hELI_Distance=-m_HeliAemsData.hELI_Distance;
        if (!m_pCsisHeli) return;
        m_pCsisHeli->SetHELI_Azmuth(nazim);
        m_pCsisHeli->SetHELI_Distance(m_HeliAemsData.hELI_Distance);
        m_pCsisHeli->SetHELI_Volume(GetDMixLevelOutput(1));
        m_pCsisHeli->SetHELI_FX_Dry(GetDMixLevelOutput(1));
        m_pCsisHeli->SetHELI_Speed(m_HeliAemsData.hELI_Speed);
        m_pCsisHeli->SetHELI_Pitch_Offset(GetDMixPitchOutput(2));
        m_pCsisHeli->SetHELI_Rotation(m_HeliAemsData.hELI_Rotation);
    } else {
        if (!m_pCsisHeli) return;
        m_pCsisHeli->SetHELI_Volume(0);
        m_pCsisHeli->SetHELI_FX_Dry(0);
    }
    m_pCsisHeli->CommitMemberData();
}
#pragma inline_depth()


SndBase* SFXObj_Helicopter::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXObj_Helicopter;
    return new (GetStaticTypeInfo()->typeName, true) SFXObj_Helicopter;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXObj_Helicopter::Detach()
{
    Destroy();
}
