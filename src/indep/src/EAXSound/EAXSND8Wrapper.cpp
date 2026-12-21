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

// Original SDK declarations; no SDK body is reconstructed or counted here.



EAXSND8Wrapper::EAXSND8Wrapper()
{
    m_pSoundHeap=0;
    m_pStreamBuff=0;
    pCsisSlotPools[0]=0;
    nCsisSlotPoolSizes[0]=0x88u;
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

// PC 008EEB04; original global raw declaration 00ACE2E4.
CSISCoreAllocator g_CSISCoreAllocator;

// PC 004B0990; R24 independent native audit in evidence.
EA::Allocator::ICoreAllocator* EA::Allocator::ICoreAllocator::GetDefaultAllocator()
{
    return &g_CSISCoreAllocator;
}




// Original PS2 globals00ACE380/38C/398, bound by the actual PC consumers below.
// PC 008EE64C: observed static storage and original initial bytes 00004842.
float g_PC_UpdateRate = 50.0f;
// PC 008EE650: observed static storage and original initial bytes 44ac0000.
int g_PC_SampleRate = 44100;
// PC 009120B4: observed static storage and original initial bytes 00000000.
int g_PC_SampRate_Override = 0;
// Actual native data references008EE648 and00982C00; original spellings unproved.
// PC 008EE648: observed static storage and original initial bytes 007d0000.
int pcSndInitialSampleRate = 32000;
extern int hardwarePerformanceLevel;

// Native004C40C0..004C4270. SDK declarations remain dependencies, with no body credit.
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
    m_nHeapSize=0x64000;
    if(bLargestMalloc(AudioMemoryPool)>=0x64000)
        m_pSoundHeap=static_cast<char*>(bMalloc(0x64000,(AudioMemoryPool&15)+0x1000));
    else
    {
        bMemoryPrintAllocationsByAddress(AudioMemoryPool,0,0x7fffffff);
        m_pSoundHeap=static_cast<char*>(bMalloc(0x64000,0x1000));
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
    Snd::System::Init(0x90600);
    return true;
}


#include <new>
// Actual external SDK entry0081B93C; complete native result is an integer zero.


// Native004B0A50..004B0A88. Separate bounded body, no independent incoming reference.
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
