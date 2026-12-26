#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include <DMixInputs.hpp>
#include "../SoundCollision.hpp"
extern int IsSoundEnabled;
#include "../../misc/Timer.hpp"
#include "../EAXSound.hpp"
#include "../EAXCarState.hpp"
#include "../SND_GEN/COP_SIREN_AEMS.h"
#include "../carsfx/CARSFX_Siren.hpp"

SndBase::TypeInfo CARSFX_Siren::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_SIREN), const_cast<char*>("CARSFX_Siren"), &SndBase::s_TypeInfo, &CARSFX_Siren::CreateObject};

SndBase::TypeInfo* CARSFX_Siren::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* CARSFX_Siren::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

int CARSFX_Siren::GetController(int index )
{
    return -1;
}

void CARSFX_Siren::AttachController(SFXCTL* psfxctl )
{

}

void CARSFX_Siren::Detach()
{
    Destroy();
}

void CARSFX_Siren::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}

void CARSFX_Siren::Destroy()
{
    delete mSiren;
    mSiren = 0;
}

void CARSFX_Siren::InitSFX()
{
    if (IsSoundEnabled) {
        SndBase::InitSFX();
        bIgnoreHealth = GetPhysCar()->mHealth < 0.01f ? true : false;
        m_SirenState = Sound::SIREN_OFF;
        m_PrevSirenState = Sound::SIREN_OFF;
        tSirenState = g_pEAXSound->Random(2.0f) + 6.0f;
    }
}

void CARSFX_Siren::UpdateParams(float time)
{
    SndBase::UpdateParams(time);
    EAX_CarState* car = GetPhysCar();
    if (!car) return;
    Sound::SirenState state = car->GetSirenState();
    if (state == Sound::SIREN_OFF ||
        (m_SirenState == Sound::SIREN_DIE && (WorldTimer - mT_death).GetSeconds() > 10.0f))
        Disable();
    else
        Enable();
    if (state == Sound::SIREN_OFF) {
        if (IsEnabled()) Disable();
        return;
    }
    if (!IsEnabled()) Enable();
}

CARSFX_Siren::CARSFX_Siren() : mSiren(0)
{
}

CARSFX_Siren::~CARSFX_Siren()
{
    Destroy();
}

Sound::SirenState CARSFX_Siren::UpdateSirenState(float t)
{
    tSirenState-=t;
    if (tSirenState<0.0f || GetPhysCar()->GetSirenState()==Sound::SIREN_SCREAM) {
        tSirenState=g_pEAXSound->Random(3.0f);
        return GetPhysCar()->GetSirenState();
    }
    return m_SirenState;
}

void CARSFX_Siren::ProcessUpdate()
{
    if (IsEnabled()) {
        SetDMIX_Input(5,32767);
        if (!mSiren) {
            g_pEAXSound->SetCsisName(this);
            mSiren=new Csis::SIREN(0,0,0,0,0,25000,0,32767,0);
        }
        if (!mSiren) return;
        int volume;
        if (GetInputBlockPtr()) {
            const int output = static_cast<const volatile int*>(GetInputBlockPtr())[0];
            volume = (output >> 16) & MIXER_LEVEL_MASK;
        } else volume = 0;
        mSiren->SetVOL(volume);
        int pan;
        if (GetInputBlockPtr()) {
            const int output = static_cast<const volatile int*>(GetInputBlockPtr())[0];
            pan = g_pEAXSound->GetCurAudioSettings()->AudioMode ? output & MIXER_AZIMUTH_MASK : 0;
        } else pan = 0;
        mSiren->SetPAN(pan);
        int pitch;
        if (GetInputBlockPtr()) {
            const int output = GetInputBlockPtr()[1];
            pitch = NFSMixShape::GetIntPitchMultFromCents((output >> 16) & MIXER_PITCH_CENTS_MASK);
        } else pitch = 0;
        mSiren->SetPITCH_OFFS(pitch-4096);
        const float distance=Sound::DistanceToView(GetPhysCar()->GetPosition())*0.0125f;
        const int CurDist=static_cast<int>(distance*1024.0f);
        int wet;
        if (GetInputBlockPtr()) {
            const int output = GetInputBlockPtr()[2];
            wet = output & MIXER_LEVEL_MASK;
        } else wet = 0;
        mSiren->SetWet_FX(wet);
        mSiren->SetDISTANCE(CurDist);
        m_PrevSirenState=m_SirenState;
        m_SirenState=UpdateSirenState(m_pStateBase->GetDeltaTime());
        int input=0;
        switch (m_SirenState) {
        case Sound::SIREN_OFF: Disable(); break;
        case Sound::SIREN_DIE:
            input=static_cast<int>(m_SirenState);
            if (m_PrevSirenState!=Sound::SIREN_DIE) mT_death=WorldTimer;
            break;
        case Sound::SIREN_WAIL: case Sound::SIREN_YELP: case Sound::SIREN_SCREAM:
            input=static_cast<int>(m_SirenState);
            mT_death=WorldTimer;
            break;
        default: break;
        }
        mSiren->SetTYPE(input);
        mSiren->CommitMemberData();
    } else {
        SetDMIX_Input(5,0);
        if (!mSiren) return;
        delete mSiren;
        mSiren=0;
    }
}

SndBase* CARSFX_Siren::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_Siren;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_Siren;
}
