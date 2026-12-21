extern unsigned int g_ActiveSFXStates;
#include "../../Generated/Messages/MPursuitBreaker.h"
#include "../../frontend/hud/FeRadarDetector.hpp"
#include "../../frontend/movieplayer/MoviePlayer.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../EAXSound/SndCamera.hpp"
#include "../EAXSndUtil.h"
#include "../EAXSound.hpp"
#include "sfxctl_mastervol.hpp"

// PC TypeInfo 0x8ee76c; all four original fields traced.
#pragma data_seg(push, ".data$W31")
SndBase::TypeInfo SFXCTL_MasterVol::s_TypeInfo = {static_cast<int>(0x0u), const_cast<char*>("SFXCTL_MasterVol"), &SFXCTL::s_TypeInfo, &SFXCTL_MasterVol::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXCTL_MasterVol::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_MasterVol::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8ee780; all four original fields traced.
SndBase::TypeInfo SFXCTL_GameState::s_TypeInfo = {static_cast<int>(0x10u), const_cast<char*>("SFXCTL_GameState"), &SFXCTL::s_TypeInfo, &SFXCTL_GameState::CreateObject};


SndBase::TypeInfo* SFXCTL_GameState::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_GameState::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFXCTL_MasterVol::InitSFX()
{

}

int GameFlowSndState[15];


#pragma optimize("s", on)
#pragma inline_depth(1)
SFXCTL_MasterVol::SFXCTL_MasterVol()
{
    for (int index=0; index<15; ++index) GameFlowSndState[index]=0;
}
#pragma inline_depth()
#pragma optimize("", on)


#pragma optimize("y", off)
void SFXCTL_MasterVol::UpdateParams(float t )
{
    if (g_pEAXSound->m_pCurAudioSettings) {
        int nvolindex=static_cast<int>(static_cast<float>(g_pEAXSound->m_pCurAudioSettings->MasterVol)*32767.0f);
        int nmastervol=NFSMixShape::GetCurveOutput(SHAPE_UP_EQPWR,nvolindex,false);
        float fvol=static_cast<float>(nmastervol)*3.0518509447574615e-05f;
        SetDMIX_Input(0,static_cast<int>((1.0f-static_cast<float>(g_pEAXSound->m_pCurAudioSettings->GetMasteredFEMusicVol())*fvol)*32767.0f));
        SetDMIX_Input(1,static_cast<int>((1.0f-static_cast<float>(g_pEAXSound->m_pCurAudioSettings->GetMasteredIGMusicVol())*fvol)*32767.0f));
        SetDMIX_Input(2,static_cast<int>((1.0f-static_cast<float>(g_pEAXSound->m_pCurAudioSettings->GetMasteredSpeechVol())*fvol)*32767.0f));
        SetDMIX_Input(3,static_cast<int>((1.0f-static_cast<float>(g_pEAXSound->m_pCurAudioSettings->GetMasteredSoundEffectsVol())*fvol)*32767.0f));
        SetDMIX_Input(4,static_cast<int>((1.0f-static_cast<float>(g_pEAXSound->m_pCurAudioSettings->GetMasteredCarVol())*fvol)*32767.0f));
        SetDMIX_Input(5,static_cast<int>((1.0f-static_cast<float>(g_pEAXSound->m_pCurAudioSettings->GetMasteredCarVol())*fvol)*32767.0f));
    }
    if (g_pEAXSound->GetSndGameMode()==SND_FRONTEND) SetDMIX_Input(6,g_EAXIsPaused()?32767:0);
    else SetDMIX_Input(6,g_EAXIsPaused()?32767:0);
    SetDMIX_Input(7,gMoviePlayer && gMoviePlayer->GetStatus()==5?32767:0);
    if (static_cast<int>(g_pEAXSound->GetSndGameMode())==10) {
        SetDMIX_Input(8,32767);
        if (static_cast<int>(g_pEAXSound->GetPrevSndGameMode())!=10) {
            UCrc32 port("PursuitBreaker");
            MPursuitBreaker(true).Post(port);
        }
    } else {
        SetDMIX_Input(8,0);
        if (static_cast<int>(g_pEAXSound->GetPrevSndGameMode())==10) {
            UCrc32 port("PursuitBreaker");
            MPursuitBreaker(false).Post(port);
        }
    }
    SetDMIX_Input(9,static_cast<int>(SndCamera::GetCurCamState(0))==3?32767:0);
    int RandarRange=static_cast<int>(static_cast<float>(RadarDetector::mStaticRange)*32767.0f);
    SetDMIX_Input(10,RandarRange);
}
#pragma optimize("", on)


SFXCTL_MasterVol::~SFXCTL_MasterVol()
{

}


SndBase* SFXCTL_MasterVol::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_MasterVol;
}


SndBase* SFXCTL_GameState::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_GameState;
}


void SFXCTL_GameState::UpdateMixerOutputs()
{
    for (unsigned int index=0; index<=13; ++index)
        GetOutputBlockPtr()[index] = (g_ActiveSFXStates & (1u << index)) ? 32767 : 0;
}
