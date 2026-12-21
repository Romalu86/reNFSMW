#include <DMixInputs.hpp>
#include "../generated/messages/MMiscSound.h"
#include "SND_GEN/MAIN_AEMS.h"
#include "../generated/messages/MMiscSound.h"
#include "SFX_Common.hpp"

// PC TypeInfo 0x8efa40; all four original fields traced.
SndBase::TypeInfo SFX_Common::s_TypeInfo = {static_cast<int>(0x40u), const_cast<char*>("SFX_Common"), &SndBase::s_TypeInfo, &SFX_Common::CreateObject};


SndBase::TypeInfo* SFX_Common::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFX_Common::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFX_Common::AttachController(SFXCTL* control )
{

}


void SFX_Common::Destroy()
{

}


void SFX_Common::UpdateParams(float t )
{

}


SFX_Common::~SFX_Common()
{
    if (mMsgMiscSound) Hermes::Handler::Destroy(mMsgMiscSound);
    delete m_pcsisCameraShot; m_pcsisCameraShot=0;
    delete m_pUves; m_pUves=0;
    delete m_pPursuitBreakStart; m_pPursuitBreakStart=0;
    delete m_pPursuitBreakEnd; m_pPursuitBreakEnd=0;
}


void SFX_Common::MsgPlayMiscSound(const MMiscSound& message)
{
    SetDMIX_Input(message.GetSoundID(),32767);
    switch (message.GetSoundID()) {
    case 1:
        if (!m_pUves) m_pUves=new Csis::FX_UVES(0,0,0,0,0,0);
        break;
    case 2:
        if (!m_pcsisCameraShot) m_pcsisCameraShot=new Csis::FX_Camera(0,GetDMixLevelOutput(0),0,0,0,0,0,0);
        break;
    case 3:
        delete m_pPursuitBreakStart;
        m_pPursuitBreakStart=new Csis::FX_UVES(2,0,0,0,0,0);
        m_pPursuitBreakStart->GetRefCount();
        break;
    case 4:
        delete m_pPursuitBreakEnd;
        m_pPursuitBreakEnd=new Csis::FX_UVES(1,0,0,0,0,0);
        m_pPursuitBreakEnd->GetRefCount();
        break;
    }
}


void SFX_Common::ProcessUpdate()
{
    if (m_pcsisCameraShot) {
        if (m_pcsisCameraShot->GetRefCount()<=1) { delete m_pcsisCameraShot; m_pcsisCameraShot=0; }
        if (m_pcsisCameraShot) {
            m_pcsisCameraShot->SetVolume(GetDMixLevelOutput(0));
            m_pcsisCameraShot->CommitMemberData();
        }
    }
    if (m_pUves) {
        if (m_pUves->GetRefCount()<=1) { delete m_pUves; m_pUves=0; }
        if (m_pUves) {
            m_pUves->SetVolume(GetDMixLevelOutput(2));
            m_pUves->CommitMemberData();
        }
    }
    if (m_pPursuitBreakStart) {
        if (m_pPursuitBreakStart->GetRefCount()<=1) { delete m_pPursuitBreakStart; m_pPursuitBreakStart=0; }
        if (m_pPursuitBreakStart) {
            m_pPursuitBreakStart->SetVolume(GetDMixLevelOutput(3));
            m_pPursuitBreakStart->CommitMemberData();
        }
    }
    if (m_pPursuitBreakEnd) {
        if (m_pPursuitBreakEnd->GetRefCount()<=1) { delete m_pPursuitBreakEnd; m_pPursuitBreakEnd=0; }
        if (m_pPursuitBreakEnd) {
            m_pPursuitBreakEnd->SetVolume(GetDMixLevelOutput(4));
            m_pPursuitBreakEnd->CommitMemberData();
        }
    }
    int* output=GetOutputBlockPtr();
    for (int i=0;i<5;++i) output[i]=0;
}

// R25 complete PC reconstruction; see lane/evidence audit.
SFX_Common::SFX_Common()
    : mMsgMiscSound(Hermes::Handler::PcCreateMember<MMiscSound>(this, &SFX_Common::MsgPlayMiscSound, UCrc32("Snd"), 0))
{
    m_pcsisCameraShot = 0;
    m_pUves = 0;
    m_pPursuitBreakStart = 0;
    m_pPursuitBreakEnd = 0;
}

// R25 complete PC reconstruction; see lane/evidence audit.
SndBase* SFX_Common::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFX_Common;
    return new (GetStaticTypeInfo()->typeName, true) SFX_Common;
}
