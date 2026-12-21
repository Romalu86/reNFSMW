#include "../Stream/SpeechManager.hpp"
#include "../EAXCarState.hpp"
#include "../../EAXSound/SndCamera.hpp"
#include "../EAXSndUtil.h"
#include "../EAXSound.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"
#include "../carsfx/SFXObj_Speech.hpp"

// PC TypeInfo 0x8efbcc; all four original fields traced.
SndBase::TypeInfo SFXObj_Speech::s_TypeInfo = {static_cast<int>(0x10u), const_cast<char*>("SFXObj_Speech"), &SndBase::s_TypeInfo, &SFXObj_Speech::CreateObject};


SndBase::TypeInfo* SFXObj_Speech::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_Speech::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efbdc; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DVoiceActorPos::s_TypeInfo = {static_cast<int>(0x30u), const_cast<char*>("SFXCTL_3DVoiceActorPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DVoiceActorPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DVoiceActorPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DVoiceActorPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXObj_Speech::GetController(int index)
{
    return index == 0 ? 3 : -1;
}


void SFXObj_Speech::Destroy()
{

}


void SFXObj_Speech::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 3: m_pActorPos = static_cast<SFXCTL_3DObjPos*>(control); break;
    }
}


SFXObj_Speech::SFXObj_Speech()
{
    m_pActorPos = 0;
    fPosition.x = 0.0f;
    fPosition.y = 0.0f;
    fPosition.z = 0.0f;
    bFresh = false;
    m_pClosestCar = 0;
}


SFXObj_Speech::~SFXObj_Speech()
{
    Destroy();
    g_pEAXSound->SetSFXBaseObject(0, static_cast<eMAINMAPSTATES>(0), 1, 0);
}


void SFXObj_Speech::InitSFX()
{
    SndBase::InitSFX();
    m_pActorPos->AssignPositionVector(&fPosition);
    g_pEAXSound->SetSFXBaseObject(this, eMM_MAIN, 1, 0);
}


void SFXObj_Speech::UpdateParams(float t )
{
    bool is_cellcall_playing=Speech::Manager::IsCopSpeechPlaying(static_cast<SPCHType_1_EventID>(204));
    SetDMIX_Input(4,is_cellcall_playing?32767:0);
    SetDMIX_Input(0,Speech::Manager::IsPlaying(COPSPEECH_MODULE) && !is_cellcall_playing?32767:0);
    if (!bFresh) {
        if (GetDMIX_InputValue(2)!=0) {
            EAX_CarState* closest=GetClosestCopCarToCamera();
            if (closest) {
                m_pClosestCar=closest;
                const bVector3* position=closest->GetPosition();
                fPosition.x=position->x; fPosition.y=position->y; fPosition.z=position->z;
                bFresh=true;
            } else {
                m_pClosestCar=0;
                const bVector3* position=SndCamera::GetWorldCarPos3(0);
                fPosition.x=position->x; fPosition.y=position->y; fPosition.z=position->z;
            }
        }
    } else {
        if (GetDMIX_InputValue(2)==0) { bFresh=false; m_pClosestCar=0; }
        else if (GetDMIX_InputValue(2)!=0) {
            EAX_CarState* copcar=GetClosestCopCarToCamera();
            if (m_pClosestCar==copcar) {
                const bVector3* position=m_pClosestCar->GetPosition();
                fPosition.x=position->x; fPosition.y=position->y; fPosition.z=position->z;
            }
        }
    }
}


SndBase* SFXCTL_3DVoiceActorPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DVoiceActorPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DVoiceActorPos;
}


SndBase* SFXObj_Speech::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXObj_Speech;
    return new (GetStaticTypeInfo()->typeName, true) SFXObj_Speech;
}
