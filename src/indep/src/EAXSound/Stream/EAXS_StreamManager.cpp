#include "../../Identifiers/MediaLimits.hpp"
#include <cstdint>
#include "../../world/TrackStreamer.hpp"
#include "../../world/CarLoader.hpp"
#include "../AudioMemoryManager.hpp"
#include "SpeechModule.hpp"
#include "../../../bware/inc/bware.hpp"

EAXS_StreamManager::EAXS_StreamManager()
{
    m_nNumStreamsAdded = 0;
    m_nWDRCount = 0;
    m_bIsWDRStreaming = false;
    m_bWasWDRStreaming = false;
    m_nTickStartZoneChange = 0;
    for (int n = 0; n < 4; ++n) m_pStrmCh[n] = 0;
}


EAXS_StreamManager::~EAXS_StreamManager()
{
    for (int n = 0; n < 4; ++n) {
        if (m_pStrmCh[n]) {
            delete m_pStrmCh[n];
            m_pStrmCh[n] = 0;
        }
    }
}



void EAXS_StreamManager::UpdateTrackStreamerTransition(bool bstate)
{
    if (bstate==true) {
        for (int n = 0; n < 4; ++n)
            if (m_pStrmCh[n]) m_pStrmCh[n]->ProcessTrackStreamerOn();
    } else {
        for (int n = 0; n < 4; ++n)
            if (m_pStrmCh[n]) m_pStrmCh[n]->ProcessTrackStreamerOff();
    }
    m_bWasWDRStreaming = bstate;
}



void EAXS_StreamManager::RemoveStreamChannel(eSTRMTYPE strmtype )
{

}


void EAXS_StreamManager::ThinkAboutIt()
{

}


void EAXS_StreamManager::SetupWorldDataTransitionData()
{

}


bool IsWorldDataStreaming(unsigned int strmhandle)
{
    bool bStreamBlock = false;
    if (!strmhandle || (strmhandle > static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(gAudioMemoryManager.GetMemoryPoolStart())) &&
         strmhandle < static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(gAudioMemoryManager.GetMemoryPoolStart())) +
                      gAudioMemoryManager.GetMemoryPoolSize())) {
        if (TheCarLoader.IsLoadingInProgress() || TheTrackStreamer.IsLoadingInProgressNonRepeatable())
            bStreamBlock = true;
    }
    return bStreamBlock;
}


enum eGAMEMODE { SNDGM_FREEROAM=0, SNDGM_RACE=1, SNDGM_FRONTEND=2, SNDGM_SPLITSCREEN=3 };
EAXS_StreamManager* gpEAXS_StrmMgr = 0;

int nativeMusicStreamBlocks = 0;
int nativeNISSFXStreamBlocks = 0;






#pragma inline_depth(0)
void EAXS_StreamManager::InitializeStreams(eGAMEMODE gamemode)
{
    gpEAXS_StrmMgr = this;
    if (gamemode != SNDGM_SPLITSCREEN) {
        m_pStrmCh[0] = ::new (__FILE__, __LINE__) EAXS_StreamChannel;
        m_pStrmCh[0]->InitParams(this);
        m_pStrmCh[0]->InitChannel(16, 32, COP_SPEECH_CHANNEL_BUFFER_SIZE, STYPE_COPSPEECH);
    }
    m_pStrmCh[1] = ::new (__FILE__, __LINE__) EAXS_StreamChannel;
    m_pStrmCh[1]->InitParams(this);
    m_pStrmCh[1]->InitChannel(8, 32, static_cast<int>((static_cast<unsigned int>(nativeMusicStreamBlocks) + 5u) << 15), STYPE_MUSIC);
    m_pStrmCh[2] = ::new (__FILE__, __LINE__) EAXS_StreamChannel;
    m_pStrmCh[2]->InitParams(this);
    m_pStrmCh[2]->InitChannel(8, 32, static_cast<int>((static_cast<unsigned int>(nativeNISSFXStreamBlocks) + 4u) << 15), STYPE_NISSFX);
}
#pragma inline_depth()
