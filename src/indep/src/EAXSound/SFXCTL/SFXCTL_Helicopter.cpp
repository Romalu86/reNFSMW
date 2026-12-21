#include "../States/STATE_Base.hpp"
#include "sfxctl_helicopter.hpp"
#include "../EAXCarState.hpp"
#include "../EAXSndUtil.h"
#include "../SimStates/EAX_HeliState.hpp"

// PC TypeInfo 0x8eea88; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DHeliPos::s_TypeInfo = {static_cast<int>(0xb0010u), const_cast<char*>("SFXCTL_3DHeliPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DHeliPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DHeliPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DHeliPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8eea98; all four original fields traced.
SndBase::TypeInfo SFXCTL_Helicopter::s_TypeInfo = {static_cast<int>(0xb0000u), const_cast<char*>("SFXCTL_Helicopter"), &SFXCTL::s_TypeInfo, &SFXCTL_Helicopter::CreateObject};


SndBase::TypeInfo* SFXCTL_Helicopter::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_Helicopter::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_Helicopter::GetController(int index)
{
    return index == 0 ? 1 : -1;
}


void SFXCTL_Helicopter::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
}


void SFXCTL_Helicopter::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 1: m_p3DHeliPosCtl = static_cast<SFXCTL_3DHeliPos*>(control); break;
    }
}


void SFXCTL_Helicopter::InitSFX()
{
    m_pHeliState = static_cast<EAX_HeliState*>(m_pStateBase->m_pAttachment);
    m_p3DHeliPosCtl->AssignPositionVector(&vHeliPos);
    m_p3DHeliPosCtl->AssignVelocityVector(&vHeliVel);
    m_p3DHeliPosCtl->AssignDirectionVector(&vHeliFwd);
}


SFXCTL_Helicopter::SFXCTL_Helicopter()
{
    m_pHeliState=0;
    vHeliPos.x=0.0f;
    vHeliPos.y=0.0f;
    vHeliPos.z=0.0f;
    vHeliFwd.x=0.0f;
    vHeliFwd.y=0.0f;
    vHeliFwd.z=0.0f;
}


SFXCTL_Helicopter::~SFXCTL_Helicopter()
{

}


SndBase* SFXCTL_3DHeliPos::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_3DHeliPos;
}


SndBase* SFXCTL_Helicopter::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_Helicopter;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXCTL_Helicopter::Detach()
{
    m_pHeliState = 0;
}

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma inline_depth(0)
void SFXCTL_Helicopter::UpdateParams(float t )
{
    if (!m_pHeliState || m_pHeliState->IsSimUpdating() != true) return;
    vHeliPos.x = m_pHeliState->GetPosition()->x;
    vHeliPos.y = m_pHeliState->GetPosition()->y;
    vHeliPos.z = m_pHeliState->GetPosition()->z;
    vHeliFwd.x = m_pHeliState->GetForwardVector()->x;
    vHeliFwd.y = m_pHeliState->GetForwardVector()->y;
    vHeliFwd.z = m_pHeliState->GetForwardVector()->z;
    vHeliVel.y = m_pHeliState->GetVelocity()->y;
    vHeliVel.z = m_pHeliState->GetVelocity()->z;
    vHeliVel.x = m_pHeliState->GetVelocity()->x;
    int nativeCarID;
    EAX_CarState* pcar = GetClosestPlayerCar(&vHeliPos, false, nativeCarID);
    if (!pcar) return;
    m_fdist = PcDistanceVector3(&vHeliPos, pcar->GetPosition());
    const float nativeSpeed = static_cast<float>(m_pHeliState->GetForwardSpeed()) * 0.00200000009499490261077880859375f;
    m_fspeed = static_cast<float>(nativeSpeed);
    if (nativeSpeed > 1.0f) m_fspeed = 1.0f;
    else if (nativeSpeed < 0.25f) m_fspeed = 0.5f;
    m_fspeed *= 1023.0f;
    bVector3 pPos;
    pPos.z = pcar->GetPosition()->z;
    bVector3 p2h;
    p2h.x = pcar->GetPosition()->x - vHeliPos.x;
    p2h.y = pcar->GetPosition()->y - vHeliPos.y;
    p2h.z = pPos.z - vHeliPos.z;
    bVector3 np2h;
    PcNormalizeVector3(&np2h, &p2h);
    const float nativeDot = static_cast<float>(
        (static_cast<float>(np2h.y) * vHeliFwd.y +
         static_cast<float>(np2h.z) * vHeliFwd.z) +
         static_cast<float>(np2h.x) * vHeliFwd.x);
    m_Rotation = static_cast<unsigned short>(0x4000u - bASin(nativeDot)) >> 6;
}
#pragma inline_depth()
