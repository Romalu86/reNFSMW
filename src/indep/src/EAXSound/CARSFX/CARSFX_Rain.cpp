#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include "../../world/Rain.hpp"
#include "../eaxcar.hpp"
#include "../EAXSound.hpp"
bool IsWorldDataStreaming(unsigned int handle);
#include "../../generated/messages/MGamePlayMoment.h"
#include "../Stream/SpeechManager.hpp"
#include "../SND_GEN/MAIN_AEMS.h"
#include "../sfxctl/SFXCTL_Tunnel.hpp"
#include "../carsfx/CARSFX_Rain.hpp"

SndBase::TypeInfo CARSFX_Rain::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_RAIN), const_cast<char*>("CARSFX_Rain"), &SndBase::s_TypeInfo, &CARSFX_Rain::CreateObject};
#pragma data_seg()

SndBase::TypeInfo* CARSFX_Rain::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* CARSFX_Rain::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

int CARSFX_Rain::GetController(int index)
{
    return index == 0 ? 6 : -1;
}

void CARSFX_Rain::InitSFX()
{
    SndBase::InitSFX();
}

void CARSFX_Rain::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}

void CARSFX_Rain::AttachController(SFXCTL* psfxctl)
{
    switch (psfxctl->GetObjectIndex())
    {
    case 6: m_pTunnelCtl = static_cast<SFXCTL_Tunnel*>(psfxctl); break;
    }
}

void CARSFX_Rain::Destroy()
{
    delete m_pCsisRain;
    m_pCsisRain = 0;
    bFadingOut = false;
}

void CARSFX_Rain::UpdateMixerOutputs()
{
    if (m_pCsisRain && !bFadingOut) SetDMIX_Input(2, AUDIO_Q15_FULL_LEVEL);
    else SetDMIX_Input(2, 0);
}

CARSFX_Rain::CARSFX_Rain()
{
    m_pCsisRain = 0;
    bFadingOut = false;
    m_BlockStrmTest = 0;
    m_fThunderTime = 0.0f;
    m_fThunderDeltaTime = 0.0f;
    m_pTunnelCtl = 0;
}

CARSFX_Rain::~CARSFX_Rain()
{
    Destroy();
}

void CARSFX_Rain::QueueWeatherStream()
{
    if (m_bWeatherStreamQueued==true) return;
    if (Speech::Manager::GetSpeechModule(NISSFX_MODULE)->DonePlaying()!=true) return;
    UCrc32 port("MomentStrm");
    const unsigned int moment=m_fWeatherIntensity<0.5 ? AUDIO_MOMENT_KEY_LIGHT_RAIN : AUDIO_MOMENT_KEY_HEAVY_RAIN;
    MGamePlayMoment(UMath::Vector4::kZero,UMath::Vector4::kZero,UMath::Vector4::kZero,0,moment).Send(port);
    m_bWeatherStreamQueued=true;
}

void CARSFX_Rain::Play()
{
    if (m_pCsisRain) Destroy();
    else {
        g_pEAXSound->SetCsisName(this);
        m_pCsisRain=new Csis::FX_Weather(0,0,0,0,0,0,25000,0,32767,0);
    }
    bFadingOut=false;
}

void CARSFX_Rain::Stop()
{
    if (m_pCsisRain) {
        m_fTimeLeftToFadeOut=10.0f;
        bFadingOut=true;
        m_pCsisRain->SetRain_on_off(1);
        m_pCsisRain->CommitMemberData();
    }
}

void CARSFX_Rain::UpdateParams(float t)
{
    m_fPrevWeatherIntensity=m_fWeatherIntensity;
    Rain* rain=eGetView(EVIEW_PLAYER1,false)->Precipitation;
    if (!rain) m_fWeatherIntensity=0.0f;
    else m_fWeatherIntensity=rain->GetRainIntensity();
    if (m_fWeatherIntensity>0.01f) {
        if (!m_pCsisRain) Play();
    } else if (m_pCsisRain && !bFadingOut) Stop();
    m_fThunderTime+=t;
    if (m_fWeatherIntensity>0.25f && !IsWorldDataStreaming(0) && m_fThunderTime>m_fThunderDeltaTime) {
        if (m_BlockStrmTest==0) {
            m_fThunderTime=0.0f;
            if (m_bWeatherStreamQueued==true) m_bWeatherStreamQueued=false;
            QueueWeatherStream();
            m_fThunderDeltaTime=static_cast<float>(g_pEAXSound->Random(20))+25.0f;
            ++m_BlockStrmTest;
        } else {
            ++m_BlockStrmTest;
            if (m_BlockStrmTest>32) m_BlockStrmTest=0;
        }
    }
    if (bFadingOut) {
        m_fTimeLeftToFadeOut-=t;
        if (m_fTimeLeftToFadeOut<0.0f) Destroy();
    }
}

void CARSFX_Rain::ProcessUpdate()
{
    if (m_pCsisRain) {
        m_pCsisRain->GetRefCount();
        bool inside=m_pEAXCar->IsHoodCameraOn() || m_pEAXCar->IsBumperCameraOn();
        int volume=GetDMixOutput(inside?1:0,DMX_VOL);
        m_pCsisRain->SetVolume(volume);
        m_pCsisRain->SetPitch_Offset(0);
        m_pCsisRain->SetHood_Rain(inside?1:0);
        m_pCsisRain->SetHood_Rain_Vol_Substract(0);
        m_pCsisRain->SetWidth(7000);
        m_pCsisRain->CommitMemberData();
    }
}

SndBase* CARSFX_Rain::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_TypeInfo.typeName, false) CARSFX_Rain;
    return new (s_TypeInfo.typeName, true) CARSFX_Rain;
}
