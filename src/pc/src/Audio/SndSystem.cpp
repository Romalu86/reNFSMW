#include "../../../indep/src/Identifiers/AudioValues.hpp"
#include "../../../indep/src/Identifiers/RandomState.hpp"
#include "../../../indep/src/Identifiers/SoundFlags.hpp"
#include "../../../indep/src/Identifiers/Sound.hpp"
#include <VC71Round.h>
#include <float.h>
#include "SndRuntime.hpp"
#include "../../../indep/src/EAXSound/CsisRuntime.hpp"
#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/system.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstring>
#include <climits>
#include <dsound.h>
#include <mmreg.h>
#include <mmsystem.h>
#include <cstdlib>
#include <new>
#include <CpuInstructions.h>
#include <cmath>

SNDGLOBALSTATE sndgs={};

namespace {
#pragma bss_seg(push, ".bss$S01")
HANDLE soundMutex;
void DefaultEnterCritical() { WaitForSingleObject(soundMutex,INFINITE); }
void DefaultLeaveCritical() { ReleaseMutex(soundMutex); }
void EnterCsisCritical() { Csis::System::Lock(); }
void LeaveCsisCritical() { Csis::System::Unlock(); }
void EmptyAbortCallback() {}
void ServiceSound(void* context,int serviceEvent) { SNDSYS_service(); }
void RestoreSoundAtExit() { Snd::System::Restore(); }
int realCoreServiceRegistered;
SndRuntime::ServiceCallback enterCritical=DefaultEnterCritical;
SndRuntime::ServiceCallback leaveCritical=DefaultLeaveCritical;
unsigned char capabilityModes[9];
unsigned char queriedOutputModes[9];
int capabilityStateInitialized, optionsInitialized, optionsResult;
#pragma bss_seg(pop)

int EnsureCapabilities(unsigned char* modes)
{
    if (capabilityStateInitialized)
    {
        std::memcpy(modes,capabilityModes,sizeof(capabilityModes));
        return 0;
    }
    std::memset(capabilityModes,0,sizeof(capabilityModes));
    capabilityStateInitialized=1;
    const int result=SndRuntime::ProbeOutputCapabilities(&sndgs.sso.cap.outputchannelsmax,capabilityModes);
    if (result<0) return result;
    if (modes) std::memcpy(modes,capabilityModes,sizeof(capabilityModes));
    sndgs.sso.cap.voicesmaincpumax=255;
    sndgs.sso.cap.outputratemin=11025;
    sndgs.sso.cap.outputratemax=48000;
    sndgs.sso.cap.outputchannelsmin=1;
    SNDSYSSET& set=sndgs.sso.set;
    set.usesse=1;
    set.numrendermodes=1;
    set.rendermode[0]=36;
    set.voicesmaincpu=32;
    set.maxstreams=16;
    set.outputrate=44100;
    set.outputchannels=2;
    set.resamplequality=25;
    sndgs.cputypes=static_cast<unsigned char>(SndRuntime::DetectProcessorTypes());
    return 0;
}

void NormalizeSettings()
{
    SNDSYSSET& set=sndgs.sso.set;
    SndRuntime::resamplingQuality=set.resamplequality;
    if (sndgs.installed)
    {
        const unsigned char quality=set.resamplequality;
        set=sndgs.prevset;
        set.resamplequality=quality;
        return;
    }
    const SNDSYSCAP& cap=sndgs.sso.cap;
    if (set.outputchannels<cap.outputchannelsmin) set.outputchannels=cap.outputchannelsmin;
    if (set.outputchannels>cap.outputchannelsmax) set.outputchannels=cap.outputchannelsmax;
    if (set.outputrate<cap.outputratemin) set.outputrate=cap.outputratemin;
    if (set.outputrate>cap.outputratemax) set.outputrate=cap.outputratemax;
    if (set.voicesmaincpu>cap.voicesmaincpumax) set.voicesmaincpu=cap.voicesmaincpumax;
    if (set.maxstreams>32) set.maxstreams=32;
    if (set.useeax && !cap.eax) set.useeax=0;
    if ((set.outputchannels==4 || set.outputchannels==2) && set.outputlfe) set.outputlfe=0;
    else if (set.outputchannels==6 && !set.outputlfe)
    {
        set.outputchannels=5;
        set.outputlfe=1;
    }
    sndgs.voicestotal=set.voicesmaincpu;
    int index=0;
    while (index<set.numrendermodes)
    {
        if (set.rendermode[index]) { ++index;continue; }
        --set.numrendermodes;
        while (index<set.numrendermodes)
        {
            set.rendermode[index]=set.rendermode[index+1];
            ++index;
        }
        index=0;
    }
    float period=set.updateperiod;
    if (period==-1.0f) period=20.0f;
    if (period<10.0f) period=10.0f;
    else if (period>100.0f) period=100.0f;
    SndRuntime::effectiveUpdatePeriod=period;
    SndRuntime::inverseUpdatePeriod=10.0f/period;
    if (set.usesse && (SndRuntime::DetectProcessorTypes()&2u)) sndgs.cputypes|=2;
    else
    {
        sndgs.cputypes&=static_cast<unsigned char>(UCHAR_MAX & ~2u);
        set.usesse=0;
    }
}
}

namespace SndRuntime {
Snd::VoicesNext pendingVoiceCounts[4]={};
Snd::OutputSampleRateNext pendingSampleRates[4]={};
#pragma bss_seg(push, ".bss$S02")
void* configuredHeap;
int configuredHeapBytes;
int configuredOutputMode=1;
Snd::OutputModeNext outputModeNext={};
int busCount=1;
float masterLevel=1.0f, effectiveUpdatePeriod, inverseUpdatePeriod;
unsigned char outputChannelCount, resamplingQuality;
unsigned int randomStateWords[6];
int variableTimerTick;
CListDStack variableTimerClients;
#pragma bss_seg(pop)
unsigned char volumeCurve[257]={
    0,1,2,2,3,4,4,5,6,7,7,8,9,9,10,11,12,12,13,14,14,15,16,17,
    17,18,19,20,20,21,22,23,23,24,25,26,26,27,28,29,30,30,31,32,33,33,34,35,
    36,37,37,38,39,40,41,41,42,43,44,45,45,46,47,48,49,50,50,51,52,53,54,55,
    55,56,57,58,59,60,61,61,62,63,64,65,66,67,67,68,69,70,71,72,73,74,75,75,
    76,77,78,79,80,81,82,83,84,85,86,86,87,88,89,90,91,92,93,94,95,96,97,98,
    99,100,101,102,103,104,105,106,107,108,108,109,110,111,112,113,114,115,116,117,119,120,121,122,
    123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,142,143,144,145,146,147,
    148,149,150,151,152,154,155,156,157,158,159,160,161,163,164,165,166,167,168,169,171,172,173,174,
    175,176,178,179,180,181,182,183,185,186,187,188,189,191,192,193,194,196,197,198,199,200,202,203,
    204,205,207,208,209,210,212,213,214,216,217,218,219,221,222,223,225,226,227,229,230,231,232,234,
    235,236,238,239,240,242,243,245,246,247,249,250,251,253,254,255,83
};

SNDSYSOPTS& Options() { return sndgs.sso; }
SNDSYSSET& PreviousSettings() { return sndgs.prevset; }
signed char& Installed() { return sndgs.installed; }
signed char& CriticalDepth() { return sndgs.incritical; }
SNDMEMSTATE*& Heap() { return sndgs.mm; }
CHANPUB*& Channels() { return sndgs.chan; }

Snd::Result ConvertResult(int result)
{
    int converted;
    switch (result)
    {
    case 0: converted=0;break;
    case -19: converted=-1;break;
    case -18: converted=-7;break;
    case -15: converted=-8;break;
    case -14: converted=-4;break;
    case -10: converted=-9;break;
    case -9: case -6: converted=-2;break;
    case -8: converted=-10;break;
    case -7: converted=-11;break;
    default: converted=-6;break;
    }
    return static_cast<Snd::Result>(converted);
}

unsigned int DetectProcessorTypes()
{
    OSVERSIONINFOA version={sizeof(version),0,0,0,0,{}};
    GetVersionExA(&version);
    const bool windows95=version.dwPlatformId==VER_PLATFORM_WIN32_WINDOWS && version.dwMinorVersion==0;
    unsigned int result=1;
    if (!CpuInstructions::TestAndRestoreIdFlag()) return result;
    int registers[4];
    CpuInstructions::Identify(registers,0);
    if (static_cast<unsigned int>(registers[0])<1u) return result;
    CpuInstructions::Identify(registers,1);
    if ((static_cast<unsigned int>(registers[3])&(1u<<25)) && !windows95) result|=2;
    CpuInstructions::Identify(registers,static_cast<int>(AUDIO_SYSTEM_KEY_EXTENDED_PROCESSOR_FEATURES));
    if (static_cast<unsigned int>(registers[3])&AUDIO_PROCESSOR_FEATURE_3DNOW) result|=4;
    return result;
}

int GetOptions(SNDSYSOPTS* destination)
{
    if (!optionsInitialized)
    {
        SNDSYSSET& set=sndgs.sso.set;
        set.maxbanks=16;
        set.dtsquality=90;
        set.stealequalpriorityvoices=1;
        set.compatibility=0;
        set.updateperiod=-1.0f;
        sndgs.prevset=set;
        if (capabilityStateInitialized!=1) optionsResult=EnsureCapabilities(0);
        optionsInitialized=1;
    }
    std::memmove(destination,&sndgs.sso,sizeof(*destination));
    return optionsResult;
}

int SetOptions(SNDSYSOPTS* source)
{
    std::memmove(&sndgs.sso.set,&source->set,sizeof(SNDSYSSET));
    std::memmove(&sndgs.sso.vec,&source->vec,sizeof(SNDSYSVEC));
    NormalizeSettings();
    sndgs.prevset=sndgs.sso.set;
    return 0;
}

int QueryOutputCapabilities(SNDSYSOPTS* sndsysopts,unsigned char* modes)
{
    std::memset(modes,0,sizeof(capabilityModes));
    const int result=EnsureCapabilities(modes);
    return result<0 ? result : 0;
}

void InitializePublicVoices()
{
    const int count=sndgs.voicestotal;
    const unsigned int bytes=(static_cast<unsigned int>(busCount)+36u)*static_cast<unsigned int>(count)*4u;
    CHANPUB* channels=static_cast<CHANPUB*>(SNDMEMI_allocz(static_cast<int>(bytes)));
    sndgs.chan=channels;
    ClearMemory(channels,static_cast<int>(bytes));
    FXVOLUME* levels=reinterpret_cast<FXVOLUME*>(reinterpret_cast<unsigned char*>(channels)+count*sizeof(CHANPUB));
    for (int channel=0;channel<count;++channel)
    {
        channels[channel].pFxVolume=levels;
        for (int bus=0;bus<busCount;++bus) levels[bus].fxLevel=1.0f;
        levels+=busCount;
    }
}

void ApplyPendingSettings(SNDSYSOPTS* options)
{
    if (outputModeNext.changed==1)
    {
        configuredOutputMode=static_cast<int>(outputModeNext.value);
        outputModeNext.changed=0;
    }
    if (pendingVoiceCounts[0].changed)
    {
        options->set.voicesmaincpu=pendingVoiceCounts[0].value;
        pendingVoiceCounts[0].changed=0;
    }
    if (pendingSampleRates[0].changed)
    {
        options->set.outputrate=pendingSampleRates[0].value;
        pendingSampleRates[0].changed=0;
    }
}

void ApplyOutputMode(SNDSYSOPTS* options,int mode)
{
    switch (mode)
    {
    case 0: options->set.outputchannels=1;break;
    case 1: case 8: options->set.outputchannels=2;break;
    case 2: options->set.outputchannels=4;break;
    case 3: options->set.outputchannels=5;options->set.outputlfe=1;break;
    }
}

int InitializeCommon(void* memory,int bytes,int platformOption)
{
    volumeCurve[256]=SOUND_VOLUME_CURVE_END_VALUE;
    if (sndgs.installed) return 0;
    ClearMemory(memory,bytes);
    SNDMEMI_init(memory,bytes);
    if (sndgs.voicestotal==0)
    {
        const int result=GetOptions(&sndgs.sso);
        if (result<0) return result;
        SetOptions(&sndgs.sso);
    }
    static const unsigned int seedOffsets[6]={EA_RANDOM_INITIAL_WORD_0,EA_RANDOM_INITIAL_WORD_1,EA_RANDOM_INITIAL_WORD_2,EA_RANDOM_INITIAL_WORD_3,EA_RANDOM_INITIAL_WORD_4,EA_RANDOM_INITIAL_WORD_5};
    for (int i=0;i<6;++i) randomStateWords[i]=sndgs.sso.set.randomseed+seedOffsets[i];
    soundMutex=CreateMutexA(0,FALSE,0);
    sndgs.installed=1;
    SNDSYS_entercritical();
    InitializePublicVoices();
    sndgs.banklist=static_cast<BANKLIST*>(SNDMEMI_allocz(static_cast<int>(sndgs.sso.set.maxbanks)*8));
    SNDSYS_leavecritical();
    masterLevel=1.0f;
    sndgs.audiotick=0;
    sndgs.numuserdataclients=0;
    sndgs.numserverclients100hz=0;
    sndgs.numserverclients=0;
    const int result=InitializePlatform(0);
    if (result<0)
    {
        RestorePlatform(0);
        CloseHandle(soundMutex);
        sndgs.installed=0;
        return result;
    }
    outputChannelCount=static_cast<unsigned char>(sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe);
    ConfigureSpeakerAngles();
    PrepareSpeakerTable();
    return 0;
}

int RestoreCommon()
{
    if (sndgs.installed!=1) return -14;
    if (sndgs.aemsrestore) sndgs.aemsrestore();
    if (sndgs.aemsstreamrestore) sndgs.aemsstreamrestore();
    if (sndgs.eventrestore) sndgs.eventrestore();
    if (sndgs.streamrestore) sndgs.streamrestore();
    if (sndgs.midirestore) sndgs.midirestore();
    ReleaseSpeakerTable();
    if (sndgs.bankremove) sndgs.bankremove(-1);
    RestorePlatform(0);
    SNDSYS_entercritical();
    SNDMEMI_free(sndgs.chan);
    SNDMEMI_free(sndgs.banklist);
    SNDSYS_leavecritical();
    const int result=SNDMEMI_restore();
    sndgs.installed=0;
    CloseHandle(soundMutex);
    return result;
}

void AddService(ServiceCallback callback)
{
    sndgs.serverclient[sndgs.numserverclients]=callback;
    sndgs.numserverclients=static_cast<signed char>(static_cast<unsigned char>(sndgs.numserverclients)+1u);
}
void RemoveService(ServiceCallback callback)
{
    for (int i=0;i<sndgs.numserverclients;++i)
    {
        if (sndgs.serverclient[i]!=callback) continue;
        sndgs.numserverclients=static_cast<signed char>(static_cast<unsigned char>(sndgs.numserverclients)-1u);
        while (i<sndgs.numserverclients)
        {
            sndgs.serverclient[i]=sndgs.serverclient[i+1];
            ++i;
        }
        return;
    }
}

int CountActiveVoices(SNDPROFVOICES* destination)
{
    SNDPROFVOICES profile={};
    for (int i=0;i<sndgs.sso.set.voicesmaincpu;++i)
        if (sndgs.chan[i].status) ++profile.currentmaincpu;
    std::memcpy(destination,&profile,sizeof(profile));
    return profile.currentmaincpu;
}
void ServiceVariableTimers()
{
    static int previousTick;
    if (variableTimerTick==previousTick) return;
    previousTick=variableTimerTick;
    Snd::VariableTimerClient* client=reinterpret_cast<Snd::VariableTimerClient*>(variableTimerClients.GetHead());
    while (client)
    {
        CListDNode* next=client->ln.GetNext();
        client->pClientFunc(client->pClientData);
        client=reinterpret_cast<Snd::VariableTimerClient*>(next);
    }
}
}

extern "C" void SNDSYS_entercritical()
{
    enterCritical();
    sndgs.incritical=static_cast<signed char>(static_cast<unsigned char>(sndgs.incritical)+1u);
}
extern "C" void SNDSYS_leavecritical()
{
    sndgs.incritical=static_cast<signed char>(static_cast<unsigned char>(sndgs.incritical)-1u);
    leaveCritical();
}
#pragma optimize("s", on)
extern "C" void SNDSYS_service()
{
    if (sndgs.installed)
        for (int index=0;index<sndgs.numserverclients;++index) sndgs.serverclient[index]();
}
#pragma optimize("", on)

Snd::Result Snd::System::CapOutputMode(OutputMode mode,bool* supported)
{
    SNDSYSOPTS options;
    *supported=false;
    const int result=SndRuntime::QueryOutputCapabilities(&options,queriedOutputModes);
    if (result<0) return SndRuntime::ConvertResult(result);
    if (queriedOutputModes[static_cast<int>(mode)]==1) *supported=true;
    return static_cast<Result>(0);
}
Snd::Result Snd::System::VectorToCsisMutex()
{
    if (enterCritical!=EnterCsisCritical)
    {
        enterCritical=EnterCsisCritical;
        leaveCritical=LeaveCsisCritical;
    }
    return static_cast<Result>(0);
}
Snd::Result Snd::System::VectorToReal6()
{
    sndgs.sso.vec.abortmsg=EmptyAbortCallback;
    if (!realCoreServiceRegistered)
    {
        SYNCTASK_add(ServiceSound,1,0,0);
        realCoreServiceRegistered=1;
    }
    SYSTEM_addexit(RestoreSoundAtExit);
    return static_cast<Result>(0);
}
Snd::Result Snd::System::SetMaxBanks(int banks)
{
    SNDSYSOPTS options;
    SndRuntime::GetOptions(&options);
    options.set.maxbanks=static_cast<unsigned short>(banks);
    SndRuntime::SetOptions(&options);
    return static_cast<Result>(0);
}
Snd::Result Snd::System::SetUpdateRate(float rate)
{
    if (rate>=0.0f) rate=1000.0f/rate;
    SNDSYSOPTS options;
    SndRuntime::GetOptions(&options);
    options.set.updateperiod=rate;
    SndRuntime::SetOptions(&options);
    return static_cast<Result>(0);
}
Snd::Result Snd::System::SetOutputMode(OutputMode mode)
{
    bool supported;
    CapOutputMode(mode,&supported);
    if (!supported) return static_cast<Result>(-5);
    if (!sndgs.installed) SndRuntime::configuredOutputMode=mode;
    else
    {
        SndRuntime::outputModeNext.value=mode;
        SndRuntime::outputModeNext.changed=1;
    }
    return static_cast<Result>(0);
}
Snd::Result Snd::System::SetOutputSampleRate(Device device,int rate)
{
    SNDSYSOPTS options;
    SndRuntime::GetOptions(&options);
    if (rate>65535) rate=65535;
    if (device!=DEVICE_MAIN) return static_cast<Result>(-5);
    if (!sndgs.installed)
    {
        options.set.outputrate=static_cast<unsigned short>(rate);
        SndRuntime::SetOptions(&options);
    }
    else
    {
        SndRuntime::pendingSampleRates[0].value=static_cast<unsigned short>(rate);
        SndRuntime::pendingSampleRates[0].changed=1;
    }
    return static_cast<Result>(0);
}
Snd::Result Snd::System::SetVoices(Device device,int voices)
{
    SNDSYSOPTS options;
    SndRuntime::GetOptions(&options);
    if (device!=DEVICE_MAIN) return static_cast<Result>(-5);
    if (!sndgs.installed)
    {
        options.set.voicesmaincpu=static_cast<unsigned char>(voices);
        SndRuntime::SetOptions(&options);
    }
    else
    {
        SndRuntime::pendingVoiceCounts[0].value=static_cast<unsigned char>(voices);
        SndRuntime::pendingVoiceCounts[0].changed=1;
    }
    return static_cast<Result>(0);
}
Snd::Result Snd::System::GetVoices(Device device,int* voices)
{
    SNDSYSOPTS options;
    SndRuntime::GetOptions(&options);
    if (device!=DEVICE_MAIN) return static_cast<Result>(-5);
    *voices=options.set.voicesmaincpu;
    return static_cast<Result>(0);
}
Snd::Result Snd::System::Init(int flags)
{
    SNDSYSOPTS options;
    const Result result=SndRuntime::ConvertResult(SndRuntime::GetOptions(&options));
    if (static_cast<int>(result)<0) return SndRuntime::ConvertResult(static_cast<int>(result));
    for (int i=0;i<4;++i)
    {
        SndRuntime::pendingVoiceCounts[i].changed=0;
        SndRuntime::pendingSampleRates[i].changed=0;
    }
    SndRuntime::outputModeNext.changed=0;
    sndgs.logmixing=0;
    sndgs.logcallbackfn=0;
    options.set.numrendermodes=1;
    options.set.rendermode[0]=36;
    SndRuntime::ApplyOutputMode(&options,SndRuntime::configuredOutputMode);
    SndRuntime::SetOptions(&options);
    SndRuntime::InitializeCommon(SndRuntime::configuredHeap,SndRuntime::configuredHeapBytes,flags);
    return static_cast<Result>(0);
}
Snd::Result Snd::System::Restore()
{
    SndRuntime::RestoreCommon();
    SndRuntime::configuredHeap=0;
    return static_cast<Result>(0);
}
Snd::Result Snd::System::ReInit()
{
    if (sndgs.installed!=1) return static_cast<Result>(-5);
    if (sndgs.aemsstopmodulebanks) sndgs.aemsstopmodulebanks();
    if (sndgs.aemsstreampurge) sndgs.aemsstreampurge();
    SNDPROFVOICES voiceCounts;
    if (SndRuntime::CountActiveVoices(&voiceCounts)>0) return static_cast<Result>(-5);
    void** processors=SndRuntime::EffectProcessors();
    for (int bus=0;bus<SndRuntime::busCount;++bus)
        if (processors[bus]) return static_cast<Result>(-5);
    SndRuntime::ReleaseSpeakerTable();
    SndRuntime::RestorePlatform(1);
    SNDSYSOPTS options;
    SndRuntime::GetOptions(&options);
    SndRuntime::ApplyPendingSettings(&options);
    SndRuntime::ApplyOutputMode(&options,SndRuntime::configuredOutputMode);
    sndgs.installed=0;
    SndRuntime::SetOptions(&options);
    sndgs.installed=1;
    SNDSYS_entercritical();
    SNDMEMI_free(sndgs.chan);
    SndRuntime::InitializePublicVoices();
    SNDSYS_leavecritical();
    SndRuntime::InitializePlatform(1);
    SndRuntime::outputChannelCount=static_cast<unsigned char>(sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe);
    SndRuntime::ConfigureSpeakerAngles();
    SndRuntime::PrepareSpeakerTable();
    return static_cast<Result>(0);
}

Snd::Result Snd::Memory::SetHeap(Device device,void* memory,int bytes)
{
    if (device!=DEVICE_MAIN) return static_cast<Result>(-5);
    SndRuntime::configuredHeap=memory;
    SndRuntime::configuredHeapBytes=bytes;
    return static_cast<Result>(0);
}
Snd::Result Snd::Memory::SetHeapThreshold(Device device,float threshold)
{
    if (device!=DEVICE_MAIN) return static_cast<Result>(-5);
    SNDSYSOPTS options;
    SndRuntime::GetOptions(&options);
    options.set.sndheapthreshold=static_cast<unsigned char>(static_cast<std::int64_t>(threshold*100.0f));
    SndRuntime::SetOptions(&options);
    return static_cast<Result>(0);
}

namespace {
struct SoundOutputDevice {
    IDirectSound* device;
    IDirectSoundBuffer *primary, *secondary;
    unsigned int bufferBytes, bufferFrames;
    int halfBufferFrames, remainingFrames, renderedTicks, renderedFrames;
    unsigned char frameBytes;
    unsigned int writePosition, previousPlayPosition;
    int stationaryPolls, recoveryPolls;
    unsigned int serviceStarted, serviceFinished;
    HANDLE thread;
    DWORD threadId;
    volatile bool threadRunning,threadRequested;
    float latency;
    unsigned short adaptivePeak;
    short adaptiveCountdown;
    float adaptiveMaximum,adaptiveLatency;
    float timerFraction;
    unsigned int maximumServiceTime;
    SoundOutputDevice()
        : threadRunning(false),threadRequested(false),latency(30.0f),adaptivePeak(15),
          adaptiveCountdown(1000),adaptiveMaximum(200.0f),adaptiveLatency(15.0f),
          timerFraction(0.1f),maximumServiceTime(10) {}
} soundOutput;

HWND SoundWindow()
{
    HWND window=GetForegroundWindow();
    return window ? window : GetDesktopWindow();
}
void ReleaseSoundInterfaces()
{
    if (soundOutput.secondary)
    {
        soundOutput.secondary->Release();
        soundOutput.secondary=0;
    }
    if (soundOutput.primary)
    {
        soundOutput.primary->Release();
        soundOutput.primary=0;
    }
    if (soundOutput.device)
    {
        soundOutput.device->Release();
        soundOutput.device=0;
    }
}

int CloseSoundOutputDevice(bool restoreMixer)
{
    ReleaseSoundInterfaces();
    if (restoreMixer) SndRuntime::RestoreMixer();
    return 0;
}

int SetSoundOutputFormat(int channels,int sampleRate)
{
    WAVEFORMATEXTENSIBLE format={};
    format.Format.wFormatTag=WAVE_FORMAT_EXTENSIBLE;
    format.Format.nChannels=static_cast<WORD>(channels);
    format.Format.nSamplesPerSec=sampleRate;
    format.Format.nBlockAlign=static_cast<WORD>(channels*2);
    format.Format.nAvgBytesPerSec=static_cast<unsigned int>(format.Format.nBlockAlign)*sampleRate;
    format.Format.wBitsPerSample=16;
    format.Format.cbSize=22;
    format.Samples.wValidBitsPerSample=16;
    const GUID subFormat={1,0,0x10,{0x80,0,0,0xAA,0,0x38,0x9B,0x71}};
    format.SubFormat=subFormat;
    soundOutput.frameBytes=static_cast<unsigned char>(format.Format.nBlockAlign);
    if (format.Format.nChannels==6) format.dwChannelMask=AUDIO_CHANNEL_MASK_SURROUND_5_1;
    else if (format.Format.nChannels==4) format.dwChannelMask=AUDIO_CHANNEL_MASK_QUAD;
    else if (format.Format.nChannels<=2)
    {
        format.Format.wFormatTag=WAVE_FORMAT_PCM;
        format.Format.cbSize=0;
    }
    const HRESULT result=soundOutput.primary->SetFormat(&format.Format);
    if (FAILED(result)) return result;
    if (soundOutput.secondary)
    {
        soundOutput.secondary->Release();
        soundOutput.secondary=0;
    }
    DSBUFFERDESC description={};
    description.dwSize=sizeof(description);
    description.dwFlags=DSBCAPS_GLOBALFOCUS|DSBCAPS_GETCURRENTPOSITION2;
    description.lpwfxFormat=&format.Format;
    const unsigned int frames=(static_cast<unsigned int>(sampleRate)*500u/1000u)&~15u;
    soundOutput.remainingFrames=0;
    soundOutput.renderedTicks=0;
    soundOutput.renderedFrames=0;
    soundOutput.halfBufferFrames=static_cast<int>(frames)/2;
    soundOutput.bufferFrames=frames;
    soundOutput.bufferBytes=static_cast<unsigned int>(format.Format.nBlockAlign)*frames;
    description.dwBufferBytes=soundOutput.bufferBytes;
    return soundOutput.device->CreateSoundBuffer(&description,&soundOutput.secondary,0);
}

int CreateSoundOutputDevice(bool initializeMixer)
{
    soundOutput.latency=30.0f;
    soundOutput.serviceStarted=0;
    soundOutput.serviceFinished=0;
    soundOutput.adaptiveLatency=15.0f;
    soundOutput.writePosition=0;
    soundOutput.adaptivePeak=15;
    soundOutput.adaptiveCountdown=1000;
    if (initializeMixer)
    {
        MIXCONFIG config;
        config.outputrate=sndgs.sso.set.outputrate;
        config.chanovercallback=SndRuntime::OnVoiceFinished;
        config.inputchannels=sndgs.sso.set.voicesmaincpu;
        config.outputchannels=static_cast<unsigned char>(sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe);
        config.outputinterleaved=config.outputchannels>1;
        SndRuntime::InitializeMixer(&config);
    }
    soundOutput.primary=0;
    soundOutput.secondary=0;
    const HRESULT created=DirectSoundCreate(0,&soundOutput.device,0);
    int result=-1;
    if (created!=DS_OK)
    {
        if (created==DSERR_ALLOCATED) result=-18;
        else result=created==DSERR_NODRIVER ? -10 : -1;
        soundOutput.device=0;
        CloseSoundOutputDevice(true);
        return result;
    }
    soundOutput.device->SetCooperativeLevel(SoundWindow(),DSSCL_PRIORITY);
    DSBUFFERDESC primary={};
    primary.dwSize=sizeof(primary);
    primary.dwFlags=DSBCAPS_PRIMARYBUFFER;
    HRESULT operation=soundOutput.device->CreateSoundBuffer(&primary,&soundOutput.primary,0);
    if (SUCCEEDED(operation))
        operation=SetSoundOutputFormat(sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe,sndgs.sso.set.outputrate);
    if (FAILED(operation))
    {
        CloseSoundOutputDevice(true);
        return result;
    }
    void* buffer=0;
    DWORD lockedBytes=0;
    operation=soundOutput.secondary->Lock(0,soundOutput.bufferBytes,&buffer,&lockedBytes,0,0,0);
    if (SUCCEEDED(operation))
    {
        SndRuntime::ClearMemory(buffer,static_cast<int>(soundOutput.bufferBytes));
        soundOutput.secondary->Unlock(buffer,soundOutput.bufferBytes,0,0);
    }
    operation=soundOutput.secondary->Play(0,0,DSBPLAY_LOOPING);
    if (SUCCEEDED(operation)) return 0;
    CloseSoundOutputDevice(true);
    return result;
}

void RenderSoundFrames(void* destination,int frames)
{
    unsigned char* output=static_cast<unsigned char*>(destination);
    while (frames>0)
    {
        int available=soundOutput.remainingFrames;
        if (available<=0)
        {
            ++soundOutput.renderedTicks;
            SndRuntime::Tick100Hz();
            soundOutput.timerFraction+=SndRuntime::inverseUpdatePeriod;
            SndRuntime::variableTimerTick=static_cast<int>(::RoundSampleToLong(soundOutput.timerFraction));
            if (soundOutput.timerFraction>30.0f) soundOutput.timerFraction-=30.0f;
            SndRuntime::ServiceVariableTimers();
            available=(static_cast<int>(sndgs.sso.set.outputrate)*soundOutput.renderedTicks/100-soundOutput.renderedFrames)&SOUND_OUTPUT_ALIGNED_FRAME_MASK;
            soundOutput.renderedFrames+=available;
            if (soundOutput.renderedTicks>30000)
            {
                soundOutput.renderedTicks=0;
                soundOutput.renderedFrames=0;
            }
        }
        const int count=available<frames ? available : frames;
        soundOutput.remainingFrames=available-count;
        void* buffers[1]={output};
        SndRuntime::MixAudio(buffers,count);
        SndRuntime::DispatchPacketCallbacks();
        output+=count*(sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe)*2;
        frames-=count;
    }
}

void UpdateSoundOutput()
{
    if (!soundOutput.device) return;
    DWORD status=0;
    if (FAILED(soundOutput.secondary->GetStatus(&status))) return;
    if ((status&DSBSTATUS_BUFFERLOST) || soundOutput.recoveryPolls>100)
    {
        soundOutput.secondary->Restore();
        soundOutput.recoveryPolls=0;
        return;
    }
    if (!(status&DSBSTATUS_PLAYING))
    {
        soundOutput.secondary->Play(0,0,DSBPLAY_LOOPING);
        soundOutput.recoveryPolls=0;
        return;
    }
    DWORD playPosition;
    for (;;)
    {
        if (FAILED(soundOutput.secondary->GetCurrentPosition(0,&playPosition))) return;
        if (playPosition!=soundOutput.previousPlayPosition)
        {
            soundOutput.previousPlayPosition=playPosition;
            soundOutput.stationaryPolls=0;
            break;
        }
        if (++soundOutput.stationaryPolls<100) break;
        CloseSoundOutputDevice(false);
        if (CreateSoundOutputDevice(false)<0) return;
    }
    const unsigned int playedFrames=playPosition/soundOutput.frameBytes;
    const double lead=(static_cast<double>(soundOutput.latency)+soundOutput.adaptiveLatency)*
        static_cast<double>(0.001f)*sndgs.sso.set.outputrate;
    unsigned int target=(playedFrames+static_cast<unsigned int>(lead))&SOUND_OUTPUT_ALIGNED_FRAME_MASK_UINT;
    if (target>=soundOutput.bufferFrames) target-=soundOutput.bufferFrames;
    const int difference=static_cast<int>(target-soundOutput.writePosition);
    if ((difference<0 && difference>-soundOutput.halfBufferFrames) || difference>soundOutput.halfBufferFrames) return;
    const int spans[2]={difference>=0 ? difference : static_cast<int>(soundOutput.bufferFrames-soundOutput.writePosition),
                        difference>=0 ? 0 : static_cast<int>(target)};
    unsigned int offset=soundOutput.writePosition;
    for (int i=0;i<2;++i)
    {
        if (spans[i])
        {
            const unsigned int bytes=static_cast<unsigned int>(spans[i])*(sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe)*2u;
            const unsigned int byteOffset=offset*(sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe)*2u;
            void* buffer=0;
            DWORD lockedBytes=0;
            if (FAILED(soundOutput.secondary->Lock(byteOffset,bytes,&buffer,&lockedBytes,0,0,0))) return;
            RenderSoundFrames(buffer,spans[i]);
            soundOutput.secondary->Unlock(buffer,bytes,0,0);
            offset=0;
        }
    }
    unsigned int elapsed=timeGetTime()-soundOutput.serviceStarted;
    if (elapsed>300u) elapsed=soundOutput.maximumServiceTime;
    if (elapsed>soundOutput.maximumServiceTime) soundOutput.maximumServiceTime=elapsed;
    if (elapsed>soundOutput.adaptivePeak)
    {
        soundOutput.adaptivePeak=static_cast<unsigned short>(elapsed);
        soundOutput.adaptiveLatency=static_cast<float>(elapsed);
    }
    if (--soundOutput.adaptiveCountdown<=0)
    {
        if (soundOutput.maximumServiceTime<soundOutput.adaptivePeak)
            soundOutput.adaptivePeak=static_cast<unsigned short>(soundOutput.maximumServiceTime);
        soundOutput.adaptiveCountdown=3000;
        soundOutput.maximumServiceTime=10;
        soundOutput.adaptiveLatency=static_cast<float>(soundOutput.adaptivePeak);
        if (soundOutput.adaptiveLatency<10.0f) soundOutput.adaptiveLatency=10.0f;
    }
    if (soundOutput.adaptiveLatency>soundOutput.adaptiveMaximum) soundOutput.adaptiveLatency=soundOutput.adaptiveMaximum;
    soundOutput.writePosition=target;
}

DWORD WINAPI SoundOutputThread(void* threadContext)
{
    timeBeginPeriod(1);
    unsigned int deadline=timeGetTime();
    soundOutput.serviceFinished=deadline;
    while (soundOutput.threadRequested)
    {
        if (sndgs.profileenter) sndgs.profileenter();
        soundOutput.serviceStarted=soundOutput.serviceFinished;
        soundOutput.serviceFinished=timeGetTime();
        enterCritical();
        UpdateSoundOutput();
        leaveCritical();
        deadline+=10u;
        const int remaining=static_cast<int>(deadline-timeGetTime());
        const DWORD sleep=(remaining<0 || remaining>200) ? 1u : static_cast<unsigned int>(remaining);
        if (sndgs.profileleave) sndgs.profileleave();
        Sleep(sleep);
    }
    timeEndPeriod(1);
    soundOutput.threadRunning=false;
    return 0;
}
void StartSoundOutputThread()
{
    soundOutput.threadRunning=true;
    soundOutput.threadRequested=true;
    soundOutput.thread=CreateThread(0,0,SoundOutputThread,0,0,&soundOutput.threadId);
    SetThreadPriority(soundOutput.thread,THREAD_PRIORITY_TIME_CRITICAL);
}
void StopSoundOutputThread()
{
    soundOutput.threadRequested=false;
    while (soundOutput.threadRunning) Sleep(0);
}
}

namespace SndRuntime {
#pragma bss_seg(push, ".bss$S02")
PlatformVoice* platformVoices;
#pragma bss_seg(pop)
int InitializePlatform(int platformOption)
{
    SNDSYS_entercritical();
    const int count=sndgs.voicestotal;
    const int allocatedBytes=count*136;
    void* memory=SNDMEMI_allocz(allocatedBytes);
    ClearMemory(memory,allocatedBytes);

    platformVoices=new(memory) PlatformVoice[count];
    SNDSYS_leavecritical();
    if (sndgs.sso.set.compatibility==-1) soundOutput.latency-=10.0f;
    else if (sndgs.sso.set.compatibility==1) soundOutput.latency+=20.0f;
    else if (sndgs.sso.set.compatibility==2) soundOutput.latency+=50.0f;
    static bool exitRegistered;
    if (!exitRegistered)
    {
        std::atexit(RestoreSoundAtExit);
        exitRegistered=true;
    }
    const int result=CreateSoundOutputDevice(true);
    if (result>=0) StartSoundOutputThread();
    return result;
}
int RestorePlatform(int platformOption)
{
    StopSoundOutputThread();
    CloseSoundOutputDevice(true);
    SNDSYS_entercritical();
    SNDMEMI_free(platformVoices);
    SNDSYS_leavecritical();
    return 0;
}
int ProbeOutputCapabilities(unsigned char* maximumChannels,unsigned char* modes)
{
    soundOutput.primary=0;
    soundOutput.secondary=0;
    const HRESULT created=DirectSoundCreate(0,&soundOutput.device,0);
    if (created!=DS_OK)
    {
        soundOutput.device=0;
        if (created==DSERR_ALLOCATED) return -18;
        return created==DSERR_NODRIVER ? -10 : -1;
    }
    soundOutput.device->SetCooperativeLevel(SoundWindow(),DSSCL_PRIORITY);
    DSCAPS capabilities;
    capabilities.dwSize=sizeof(capabilities);
    int result=-1;
    if (soundOutput.device->GetCaps(&capabilities)==DS_OK)
    {
        DSBUFFERDESC primary={};
        primary.dwSize=sizeof(primary);
        primary.dwFlags=DSBCAPS_PRIMARYBUFFER;
        result=soundOutput.device->CreateSoundBuffer(&primary,&soundOutput.primary,0);
        if (result>=0)
        {
            unsigned int rate=capabilities.dwMaxSecondarySampleRate;
            if (rate>44100) rate=44100;
            else if (!rate) rate=11025;
            *maximumChannels=0;
            const int channels[4]={1,2,4,6};
            const unsigned char advertised[4]={1,2,4,5};
            for (int i=0;i<4;++i)
                if (SetSoundOutputFormat(channels[i],rate)>=0)
                {
                    if (modes) modes[i]=1;
                    *maximumChannels=advertised[i];
                }
        }
    }
    ReleaseSoundInterfaces();
    return result;
}
}

namespace {
int SoundOutputLatency()
{
    if (!soundOutput.device) return 0;
    DWORD playPosition=0;
    if (FAILED(soundOutput.secondary->GetCurrentPosition(&playPosition,0))) return 0;
    const unsigned int channels=sndgs.sso.set.outputchannels+sndgs.sso.set.outputlfe;
    const unsigned int played=(playPosition>>1)/channels;
    int frames=static_cast<int>(soundOutput.writePosition-played);
    if (frames<0) frames+=soundOutput.bufferFrames;
    return frames*1000/sndgs.sso.set.outputrate;
}
}
extern "C" int SNDPROFILE_outputlatency()
{
    if (!sndgs.installed) return 0;
    SNDSYS_entercritical();const int latency=SoundOutputLatency();SNDSYS_leavecritical();return latency;
}
