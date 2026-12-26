#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include <DMixInputs.hpp>
#include "../EAXSound.hpp"
#include "../States/Managers/STATEMGR_Enviro.hpp"
#include "../../Interfaces/ISndAttachable.hpp"
#include "../SND_GEN/ENVIRO_AEMS.h"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"
#include "../carsfx/SFXObj_WorldObject.hpp"

SndBase::TypeInfo SFXCTL_3DFountainPos::s_TypeInfo = {static_cast<int>(AUDIO_CONTROLLER_KEY_SPATIAL_FOUNTAIN_POS), const_cast<char*>("SFXCTL_3DFountainPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DFountainPos::CreateObject};

SndBase::TypeInfo* SFXCTL_3DFountainPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* SFXCTL_3DFountainPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

SndBase::TypeInfo SFXObj_WorldObject::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_WORLD_OBJECT), const_cast<char*>("SFXObj_WorldObject"), &SndBase::s_TypeInfo, &SFXObj_WorldObject::CreateObject};

SndBase::TypeInfo* SFXObj_WorldObject::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* SFXObj_WorldObject::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

int SFXObj_WorldObject::GetController(int index)
{
    return index == 0 ? 0 : -1;
}

void SFXObj_WorldObject::AttachController(SFXCTL* psfxctl)
{
    switch (psfxctl->GetObjectIndex())
    {
    case 0: m_p3DObjPos = static_cast<SFXCTL_3DObjPos*>(psfxctl); break;
    }
}

void SFXObj_WorldObject::Destroy()
{
    delete m_pcsisSFX;
    m_pcsisSFX = 0;
}

void SFXObj_WorldObject::Detach()
{
    m_p3DObjPos->AssignPositionVector(0);
    m_p3DObjPos->AssignVelocityVector(0);
    delete m_pcsisSFX;
    m_pcsisSFX = 0;
}

SFXObj_WorldObject::~SFXObj_WorldObject()
{

}

SFXObj_WorldObject::SFXObj_WorldObject()
{
    m_pcsisSFX=0;
    m_p3DObjPos=0;
    mObjPos.x=0.0f;
    mObjPos.y=0.0f;
    mObjPos.z=0.0f;
}

void SFXObj_WorldObject::ProcessUpdate()
{
    int x;
    if (!m_pcsisSFX) return;
    CSTATE_WorldObject* pWorldObjBase=static_cast<CSTATE_WorldObject*>(m_pStateBase);
    pWorldObjBase->mSndAttachment->GetType();
    m_pcsisSFX->SetVOLUME((GetInputBlockPtr() ? ((static_cast<volatile int&>(GetInputBlockPtr()[0]) >> 16) & MIXER_LEVEL_MASK) : 0));
    if (GetInputBlockPtr()) {
        x=GetInputBlockPtr()[1];
        x=NFSMixShape::GetIntPitchMultFromCents(x & MIXER_PITCH_CENTS_MASK);
    } else x=0;
    m_pcsisSFX->SetPITCH(x);
    if (GetInputBlockPtr()) {
        x=GetInputBlockPtr()[0];
        if (!(g_pEAXSound->GetCurAudioSettings()->AudioMode)) x=0;
        else x&=MIXER_AZIMUTH_MASK;
    } else x=0;
    m_pcsisSFX->SetAZIMUTH(x);
    m_pcsisSFX->SetLoPass((GetInputBlockPtr() ? ((static_cast<volatile int&>(GetInputBlockPtr()[1]) >> 16) & MIXER_LEVEL_MASK) : 0));
    m_pcsisSFX->CommitMemberData();
}

void SFXObj_WorldObject::InitSFX()
{
    SndBase::InitSFX();
    if (m_pcsisSFX) { delete m_pcsisSFX; m_pcsisSFX=0; }
    CSTATE_WorldObject* pWorldObjBase=static_cast<CSTATE_WorldObject*>(m_pStateBase);
    m_p3DObjPos->AssignPositionVector(const_cast<bVector3*>(pWorldObjBase->mSndAttachment->GetPosition()));
    m_p3DObjPos->AssignVelocityVector(0);
    g_pEAXSound->SetCsisName(this);
    m_pcsisSFX=new Csis::ENV_STATIC(pWorldObjBase->mSndAttachment->GetType(),0,0,0,static_cast<Csis::ENVSTATICTYPEType>(0),25000,0,32767,0);
}

SndBase* SFXCTL_3DFountainPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DFountainPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DFountainPos;
}

#pragma optimize("y", off)
SndBase* SFXObj_WorldObject::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXObj_WorldObject;
}
#pragma optimize("", on)
