#include "../../../generated/attribsys/classes/pvehicle.h"
#include "../../../Sim/Simulation.h"
#include "../../EAXCarState.hpp"
#include "../../eaxcar.hpp"
#include "../../../EAXSound/SndCamera.hpp"
#include "STATEMGR_PlayerCar.hpp"

// PC TypeInfo 0x8efa14; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DRearPos::s_TypeInfo = {static_cast<int>(0x20080u), const_cast<char*>("SFXCTL_3DRearPos"), &SFXCTL_3DCarPos::s_TypeInfo, &SFXCTL_3DRearPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DRearPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DRearPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


CSTATEMGR_PlayerCar::CSTATEMGR_PlayerCar()
{

}


CSTATEMGR_PlayerCar::~CSTATEMGR_PlayerCar()
{

}

bool CSTATEMGR_PlayerCar::IsTruck=false;


void CSTATEMGR_PlayerCar::UpdateParams(float t)
{
    CSTATEMGR_Base::UpdateParams(t);
}


#pragma optimize("y", off)
void CSTATEMGR_PlayerCar::EnterWorld(eSndGameMode esgm)
{
    int SFXIDs=0x53BFC;
    bool bIsTruck=false;
    const EAX_CarState::List& carlist=EAX_CarState::GetList();
    for (EAX_CarState* const* iter=carlist.begin();iter!=carlist.end();++iter) {
        if (bIsTruck) break;
        EAX_CarState* state=*iter;
        if (state->GetContext()!=Sound::CONTEXT_PLAYER) continue;
        Attrib::Gen::pvehicle veh(state->GetAttributes()->GetCollection(),0,0);
        if (veh.TruckSndFX()) bIsTruck=true;
    }
    if (bIsTruck) { SFXIDs=0xD3BFC; IsTruck=true; }
    else IsTruck=false;
    for (int n=0;n<(static_cast<int>(Sim::GetUserMode())==1?2:1);++n) {
        CSTATE_Base* NewPlayerCar=CreateState(0,SFXIDs);
        NewPlayerCar->Setup(SFXIDs);
        NewPlayerCar->ForceCreateSFXCtrls(0x100);
    }
    CSTATEMGR_Base::EnterWorld(esgm);
}
#pragma optimize("", on)


SndBase* SFXCTL_3DRearPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DRearPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DRearPos;
}


void SFXCTL_3DRearPos::InitSFX()
{
    SFXCTL::InitSFX();
    vRearPos.x = 0.0f;
    vRearPos.y = 0.0f;
    vRearPos.z = 0.0f;
    AssignPositionVector(&vRearPos);
    AssignDirectionVector(GetPhysCar()->GetForwardVector());
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXCTL_3DRearPos::UpdateParams(float t)
{
    vRearPos.x = GetPhysCar()->GetPosition()->x;
    vRearPos.y = GetPhysCar()->GetPosition()->y;
    vRearPos.z = GetPhysCar()->GetPosition()->z;
    float nativeRearDistance = 2.0f;
    bVector3 vfwrd;
    vfwrd.x = GetPhysCar()->GetForwardVector()->x;
    vfwrd.y = GetPhysCar()->GetForwardVector()->y;
    vfwrd.z = GetPhysCar()->GetForwardVector()->z;
    const int nativePov = m_pEAXCar->GetPOV();
    if (nativePov != 0 && nativePov != 1) {
        int nativePlayer = m_pStateBase->m_InstNum;
        if (nativePlayer <= 0) nativePlayer = 0;
        else if (nativePlayer > 1) nativePlayer = 1;
        bVector3 nativeCameraFlat;
        nativeCameraFlat.y = SndCamera::GetCamPos3(nativePlayer)->y;
        nativeCameraFlat.x = SndCamera::GetCamPos3(nativePlayer)->x;
        nativeCameraFlat.z = 0.0f;
        bVector3 nativeCarFlat;
        nativeCarFlat.x = vRearPos.x;
        nativeCarFlat.y = vRearPos.y;
        nativeCarFlat.z = 0.0f;
        const float nativeDistance = (PcDistanceVector3(&nativeCarFlat, &nativeCameraFlat)) - 1.0f;
        if (!(2.0f < nativeDistance)) nativeRearDistance = static_cast<float>(nativeDistance);
    }
    const float nativeScale = -(nativeRearDistance);
    const float nativeScaledX = static_cast<float>((vfwrd.x) * nativeScale);
    const float nativeScaledY = static_cast<float>((vfwrd.y) * nativeScale);
    vRearPos.z = static_cast<float>(nativeScale * vfwrd.z + vRearPos.z);
    vRearPos.x = static_cast<float>((nativeScaledX) + vRearPos.x);
    vRearPos.y = static_cast<float>((nativeScaledY) + vRearPos.y);
    SFXCTL_3DObjPos::UpdateParams(t);
}
