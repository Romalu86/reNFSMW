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

// Original enum spelling/type from FDR9 A9BBE4; local original consumer declaration.
enum eGAMEMODE { SNDGM_FREEROAM=0, SNDGM_RACE=1, SNDGM_FRONTEND=2, SNDGM_SPLITSCREEN=3 };
EAXS_StreamManager* gpEAXS_StrmMgr = 0;
// Original PC tuning globals; spellings remain provisional (registered R24 records).
int nativeMusicStreamBlocks = 0;
int nativeNISSFXStreamBlocks = 0;
static_assert(sizeof(SndStrmWrapper) == 0x20, "PC SndStrmWrapper nonvirtual base size");
static_assert(sizeof(StreamChannelParams) == 0xFC, "PC StreamChannelParams size");
static_assert(sizeof(EAXS_StreamChannel) == 0x174, "PC EAXS_StreamChannel allocation size");
static_assert(__alignof(EAXS_StreamChannel) == 4, "PC EAXS_StreamChannel allocation alignment");

// PC 004C7D20; R24 independent native audit in evidence.
#pragma inline_depth(0)
void EAXS_StreamManager::InitializeStreams(eGAMEMODE gamemode)
{
    gpEAXS_StrmMgr = this;
    if (gamemode != SNDGM_SPLITSCREEN) {
        m_pStrmCh[0] = ::new (__FILE__, __LINE__) EAXS_StreamChannel;
        m_pStrmCh[0]->InitParams(this);
        m_pStrmCh[0]->InitChannel(16, 32, 0x10000, STYPE_COPSPEECH);
    }
    m_pStrmCh[1] = ::new (__FILE__, __LINE__) EAXS_StreamChannel;
    m_pStrmCh[1]->InitParams(this);
    m_pStrmCh[1]->InitChannel(8, 32, static_cast<int>((static_cast<unsigned int>(nativeMusicStreamBlocks) + 5u) << 15), STYPE_MUSIC);
    m_pStrmCh[2] = ::new (__FILE__, __LINE__) EAXS_StreamChannel;
    m_pStrmCh[2]->InitParams(this);
    m_pStrmCh[2]->InitChannel(8, 32, static_cast<int>((static_cast<unsigned int>(nativeNISSFXStreamBlocks) + 4u) << 15), STYPE_NISSFX);
}
#pragma inline_depth()
