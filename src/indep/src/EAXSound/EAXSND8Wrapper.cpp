#include "../Identifiers/AudioValues.hpp"
#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/MediaLimits.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/Sound.hpp"
#include "../../../pc/src/Audio/SndRuntime.hpp"
#include "CSISAllocator.h"
#include "../frontend/database/FEDatabase.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "EAXSound.hpp"
#include "AudioMemoryManager.hpp"
#include "SND_GEN/FE_AEMS.h"
#include "../../bware/inc/bware.hpp"

extern int IsSoundEnabled;
extern int IsAudioStreamingEnabled;
extern int IsSpeechEnabled;
extern int IsNISAudioEnabled;
#pragma bss_seg(".bss$030")
SlotPool* pCsisSlotPools[1];
#pragma bss_seg()
#pragma bss_seg(".bss$031")
unsigned int nCsisSlotPoolSizes[1];
#pragma bss_seg()
extern "C" void SNDSYS_service();

EAXSND8Wrapper::EAXSND8Wrapper()
{
    m_pSoundHeap=0;
    m_pStreamBuff=0;
    pCsisSlotPools[0]=0;
    nCsisSlotPoolSizes[0]=CSIS_POOL_SLOT_BYTES;
}

EAXSND8Wrapper::~EAXSND8Wrapper()
{
    bDeleteSlotPool(pCsisSlotPools[0]);
    pCsisSlotPools[0]=0;
}

void EAXSND8Wrapper::RestoreSoundDriver()
{
    Snd::System::Restore();
}

eSndAudioMode EAXSND8Wrapper::SetSnd8RenderMode(eSndAudioMode mode)
{
    if (!IsSoundEnabled) {
        IsNISAudioEnabled=0;
        IsSpeechEnabled=0;
        IsAudioStreamingEnabled=0;
        return mode;
    }
    switch (mode) {
    case AUDIO_MODE_MONO:
        Snd::System::SetOutputMode(Snd::OUTPUTMODE_STEREO);
        SNDSYS_service();
        Snd::System::SetOutputMode(Snd::OUTPUTMODE_MONO);
        break;
    case AUDIO_MODE_STEREO:
        Snd::System::SetOutputMode(Snd::OUTPUTMODE_PROLOGIC2);
        break;
    }
    return mode;
}

eSndAudioMode EAXSND8Wrapper::SetAudioRenderMode(eSndAudioMode mode)
{
    if (!IsSoundEnabled) {
        IsNISAudioEnabled=0;
        IsSpeechEnabled=0;
        IsAudioStreamingEnabled=0;
        return mode;
    }
    m_eCurrentAudioMode=mode;
    SetSnd8RenderMode(mode);
    return m_eCurrentAudioMode;
}

eSndAudioMode EAXSND8Wrapper::SetAudioModeFromMemoryCard(eSndAudioMode mode)
{
    if (!IsSoundEnabled) {
        IsNISAudioEnabled=0;
        IsSpeechEnabled=0;
        IsAudioStreamingEnabled=0;
        return mode;
    }
    m_eCurrentAudioMode=mode;
    return mode;
}

bool EAXSND8Wrapper::HasAudioModeChanged()
{
    if (!IsSoundEnabled) {
        IsNISAudioEnabled=0;
        IsSpeechEnabled=0;
        IsAudioStreamingEnabled=0;
        return false;
    }
    eSndAudioMode mode=static_cast<eSndAudioMode>(FEDatabase->GetAudioSettings()->AudioMode);
    if (mode==m_eLastAudioMode) return false;
    m_eCurrentAudioMode=mode;
    m_eLastAudioMode=mode;
    return true;
}

void EAXSND8Wrapper::ReInit()
{
    if (!IsSoundEnabled) {
        IsNISAudioEnabled=0;
        IsSpeechEnabled=0;
        IsAudioStreamingEnabled=0;
        return;
    }
    m_eCurrentAudioMode=static_cast<eSndAudioMode>(g_pEAXSound->m_pCurAudioSettings->AudioMode);
    SetSnd8RenderMode(m_eCurrentAudioMode);
    Snd::System::ReInit();
}

eSndAudioMode EAXSND8Wrapper::GetDefaultPlatformAudioMode()
{
    return AUDIO_MODE_STEREO;
}

CSISCoreAllocator g_CSISCoreAllocator;

EA::Allocator::ICoreAllocator* EA::Allocator::ICoreAllocator::GetDefaultAllocator()
{
    return &g_CSISCoreAllocator;
}

float g_PC_UpdateRate = 50.0f;

int g_PC_SampleRate = 44100;

int g_PC_SampRate_Override = 0;

int pcSndInitialSampleRate = 32000;
extern int hardwarePerformanceLevel;

bool EAXSND8Wrapper::Initialize()
{
    if(!IsSoundEnabled)
    {
        IsNISAudioEnabled=0;
        IsSpeechEnabled=0;
        IsAudioStreamingEnabled=0;
        return false;
    }
    bool stereoSupported=false;
    if(static_cast<int>(Snd::System::CapOutputMode(Snd::OUTPUTMODE_STEREO,&stereoSupported))<0)
        return false;
    pCsisSlotPools[0]=bNewSlotPool(nCsisSlotPoolSizes[0],256,"AUD:Csis SlotPools",AudioMemoryPool);
    Csis::System::SetAllocator(&g_CSISCoreAllocator);
    Csis::System::Init();
    Snd::System::VectorToCsisMutex();
    Snd::System::VectorToReal6();
    Snd::System::SetMaxBanks(32);
    m_nHeapSize=EAX_SOUND_HEAP_BYTES;
    if(bLargestMalloc(AudioMemoryPool)>=EAX_SOUND_HEAP_BYTES)
        m_pSoundHeap=static_cast<char*>(bMalloc(EAX_SOUND_HEAP_BYTES,(AudioMemoryPool&15)+B_MEMORY_ALIGN_64));
    else
    {
        bMemoryPrintAllocationsByAddress(AudioMemoryPool,0,B_MEMORY_PRINT_LAST_ALLOCATION);
        m_pSoundHeap=static_cast<char*>(bMalloc(EAX_SOUND_HEAP_BYTES,B_MEMORY_ALIGN_64));
    }
    const Snd::Device device=static_cast<Snd::Device>(0);
    Snd::System::SetOutputSampleRate(device,pcSndInitialSampleRate);
    m_eCurrentAudioMode=AUDIO_MODE_STEREO;
    m_eLastAudioMode=AUDIO_MODE_STEREO;
    SetAudioRenderMode(AUDIO_MODE_STEREO);
    const int quality=hardwarePerformanceLevel;
    if(quality)
    {
        g_PC_SampleRate=44100;
        if(quality==1) g_PC_SampleRate=22050;
    }
    else g_PC_SampleRate=22050;
    const int sampleRateOverride=g_PC_SampRate_Override;
    if(sampleRateOverride) g_PC_SampleRate=sampleRateOverride;
    int voices;
    Snd::System::GetVoices(device,&voices);
    Snd::System::SetVoices(device,64);
    Snd::System::GetVoices(device,&voices);
    Snd::System::SetUpdateRate(g_PC_UpdateRate);
    Snd::System::SetOutputSampleRate(device,g_PC_SampleRate);
    Snd::Memory::SetHeap(device,m_pSoundHeap,m_nHeapSize);
    Snd::Memory::SetHeapThreshold(device,1.0f);
    Snd::System::Init(AUDIO_SYSTEM_KEY_REQUIRED_SOUND_VERSION);
    return true;
}

#include <new>

void EAXSND8Wrapper::PcDestroyBackendBuffers()
{
    Snd::System::Restore();
    if(m_pSoundHeap)
    {
        bFree(m_pSoundHeap);
        m_pSoundHeap=0;
    }
    if(m_pStreamBuff)
    {
        ::operator delete(m_pStreamBuff);
        m_pStreamBuff=0;
    }
}
