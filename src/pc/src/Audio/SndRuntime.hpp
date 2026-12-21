#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "../../../indep/src/EAXSound/CsisRuntime.hpp"
#include "../../../indep/src/EAXSound/RealStream/src/stream.hpp"

// Original SND9.06 public records: PS2 FDR192/SDK own type records. The PC
// consumers independently retain these extents and field positions.
struct SNDSAMPLEFORMAT {
    unsigned short samplerate;
    unsigned char channels, samplerep;
};
struct SNDSAMPLEDESC { unsigned int totalframes; void* psamples[6]; };
struct TAGGEDPATCH { short id; unsigned char platform,flags; int hdrsize; };
namespace Sndgendef { struct GENTAGGEDPATCH { unsigned char id[4],MajorVersion,MinorVersion,PatchVersion; char pad; }; }
struct SNDTAGINFO {
    const unsigned char* ptag;
    int tagtype,tagval;
    const unsigned char* tagptr;
    unsigned int tagsize;
};
struct SNDSAMPLEATTR {
    short detune;
    signed char priority, vol, pan, fxlevel0, bendrange;
    unsigned char platformver;
    unsigned short rendermode;
    char padchar[2];
    unsigned short azimuth[6];
    void* ptsdata[6];
    int tsdatasize[6];
    void* puserdata[4];
    int userdatasize[4];
};
struct SNDPLAYOPTS {
    signed char vol, bend, keynum, velocity, drylevel, fxlevel0;
    char pad[2];
    unsigned short azimuth;
    short elevation;
    unsigned short pitchmult, timemult, tempomult, pad2;
    unsigned short lowpasscutoff, highpasscutoff;
};
struct SNDPACKET {
    SNDSAMPLEFORMAT ssf;
    unsigned int numframes : 31;
    unsigned int continuation : 1;
    int sizeofsamples;
    void* psamples[6];
};
struct SNDSTREAMSTATUS { int outstandingrequests, currentrequest, timebuffered; };
struct SNDREQUESTSTATUS { int state, currenttime, timetoend, timebuffered; };
struct SNDPACKETENTRY {
    int handle;
    signed int numframes:31;
    unsigned int continuation:1;
    void* psamples[6];
};
struct SNDPACKETCHAN {
    int shandle, lastpackethandle;
    unsigned int masterReleasePacket, masterCurrentPacket, numPacketsProcessed[6];
    short playpacket[6], outstandingpackets[6], maxpackets;
    signed char masterpacketchan;
    short releasepacket, submitpacket;
    unsigned int outstandingframes, outstandingplatformframes;
    void* pplatformmem;
    void (*preleasefunc)(void*,void*);
    void (*pframesfunc)(int,int,void*);
    void* pclientdata;
    SNDSAMPLEFORMAT sampleformat;
    void* ptsdata[6];
    SNDPACKETENTRY* pe;
};
struct SNDIPACKETCALLBACK {
    unsigned short type, chan;
    union { unsigned int frames; void* psamples; } u;
};
struct SNDPACKETSTATE {
    int callbackindex;
    SNDIPACKETCALLBACK spcb[96];
    SNDPACKETCHAN* ppc[32];
};
extern SNDPACKETSTATE sndpps;
struct SNDLINKNODE { SNDLINKNODE *pnext, *pprev; };
struct SNDLINKLIST { SNDLINKNODE *phead, *ptail; int items; };
struct SNDSTREAMREQUEST {
    SNDLINKNODE node;
    STREAMREQUESTID streamrequestid;
    int sndrequesthandle;
    unsigned int avgdatarate, currentframe;
    int totalframes;
    unsigned int outstandingframes;
    int holdtime;
    unsigned char continuation, isgeneric;
    char pad[2];
};
struct SNDSTREAMFXVOLUME { float fxLevel; };
struct SFILTERNODE {
    int (*filterfn)(void*,int,void*,void*,int);
    void (*restorefn)(void*);
    SFILTERNODE *pfnnext, *pfnnext2, *pfnprev1, *pfnprev2;
    unsigned short priority;
    unsigned char requester, clean;
};
struct SNDFILTERDEF {
    int id, statesize, priority;
    void (*filterinit)(void*,int,int);
    int (*filter)(void*,int,void*,void*,int);
    void (*filterrestore)(void*);
};
struct UNPACKINITPARAMS
{
    void* psample;
    void* ploopstart;
    int numchan;
    int totalframes;
    int sustainstart;
    int sustainend;
    int bits16;
    int voice;
    int cpu;
    int platformver;
    int (*unpackgetframe)(void*);
};

struct UNPACKFSTATE
{
    SFILTERNODE sfn;
    const unsigned char* psample;
    unsigned int curframe;
    unsigned int totalframes;
    int bits16;
};

struct UNPACKLFSTATE
{
    SFILTERNODE sfn;
    const unsigned char* psample;
    unsigned int curframe;
    unsigned int sustainstart;
    unsigned int sustainend;
    int bits16;
};

struct UNPACKPFSTATE
{
    SFILTERNODE sfn;
    const unsigned char* psample;
    int totalframes;
    int curframe;
    int packetinstancehandle;
    unsigned int prevframesunpacked;
    unsigned char bits16;
    unsigned char samplechan;
    char pad[2];
};

int SFILTER_unpackfgetframe(void*);
int SFILTER_unpacklfgetframe(void*);
int SFILTER_unpackf(void*,int,void*,void*,int);
int SFILTER_unpacklf(void*,int,void*,void*,int);
int SFILTER_unpackpf(void*,int,void*,void*,int);
void SFILTER_unpackfinit(void*,UNPACKINITPARAMS*);
void SFILTER_unpacklfinit(void*,UNPACKINITPARAMS*);
void SFILTER_unpackpfinit(void*,UNPACKINITPARAMS*);

namespace SndRuntime { void InitializePcmByteLookup();
double AudioSine(float);
double AudioCosine(float); }


class CListNode {
public:
    void SetNext(CListNode* node) { pnext=node; }
    CListNode* GetNext() { return pnext; }
private:
    CListNode* pnext;
};
struct MIXFXFILTHEADER {
    char id[2];
    unsigned char ver;
    char pad1;
    char totalfilesize[4];
    char numfiltersstruct[6][4],numconnectsstruct[6][4];
};
struct BUSNODE_INSTANCE {
    CListNode ln;
    MIXFXFILTHEADER headerInfo;
    SFILTERNODE** pfilterlist;
    void** phead;
    int lastoutputchannels,validstructoutputs,indexToSrcModule;
    float outputLevelcur[6],outputLevelnew[6];
    int outputLevelChanged;
};

struct TIMESTRETCHSTATE {
    SFILTERNODE sfn;
    unsigned char* psideband;
    int packetinstancehandle;
    float stretchratio,sampleerror;
    int windowsize,framesleft,inputsamples,outputsamples,outputstart;
    float input[510],output[1020];
    float* plocalsrc;
    int srcBufSize,staticPingPongBufSize;
};
void SFILTER_timestretchsetratio(TIMESTRETCHSTATE*,int);
int SFILTER_timestretch(void*,int,void*,void*,int);
void SFILTER_timestretchrestore(void*);
int SFILTER_timestretchinit(TIMESTRETCHSTATE*,unsigned char*,int);
struct RSFSTATE {
    SFILTERNODE sfn;
    unsigned int incr16_16,acc16_16;
    void (*resample)(int,const float*,float*,unsigned int*,unsigned int*,unsigned int,unsigned int);
    short firstdone,centersample;
    float history[4];
};
void SFILTER_rsfsetpitch(RSFSTATE*,int);
int SFILTER_rsf(void*,int,void*,void*,int);
void SFILTER_rsfinit(RSFSTATE*,int,int);
struct SNDFIRSTATE {
    float history[8],coef[5],cutLow,cutHigh;
};
struct HPFSTATE { SFILTERNODE sfn; SNDFIRSTATE fir; };
int SFILTER_hpfFIR8(void*,int,void*,void*,int);
int SFILTER_createHPFFIR8(HPFSTATE*);
void SFILTER_modifyHPFFIR8(HPFSTATE*,int*);
struct FT16STATE { SFILTERNODE sfn; };
struct LPFRC { float accumulator,leakage,inverse; };
struct LPFRCSTATE { SFILTERNODE sfn; LPFRC lpf; };
struct SNDMIXVOICE {
    char status;
    signed char gainchanged;
    short pad;
    float drybusgainprev[6],drybusgain[6];
    float *wetbusgainprev,*wetbusgain;
    float lastmixed;
    SFILTERNODE* filterhead;
    int (*unpackgetframe)(void*);
    void* pups;
    SFILTERNODE *ptss,*prss,*plps,*phps;
};
void SFILTER_ft16init(FT16STATE*);
int SFILTER_ft16(void*,int,void*,void*,int);
int SFILTER_createLPFRC(LPFRCSTATE*);
void SFILTER_modifyLPFRC(LPFRCSTATE*,int*);
int SFILTER_lpfRC(void*,int,void*,void*,int);

struct FXVOLUME { float fxLevel; };
struct ENVELOPE { int duration, targetvol; };
struct SCALINGTABLE { signed char xlate[128]; };
// Original CHANPUB typedef01B7C658/664; native consumers and allocation retain
// its complete144-byte extent, including the original named pad members.
struct CHANPUB {
    int handle;
    short voices[6];
    unsigned short patnum;
    short bhandle;
    unsigned int frames;
    int sustainend;
    unsigned short azimuth;
    short elevation;
    unsigned short samplerate;
    unsigned char samplerep, numchan;
    unsigned short rendermode;
    unsigned char patchkey, ismaster;
    short masterchan;
    unsigned char priority;
    signed char builtinvol;
    unsigned int timestamp;
    float fadePer100Hz, fadeTargetVol, programmedVol;
    int envpertick, envvol, envduration;
    float finalvol;
    unsigned short builtinazimuth;
    unsigned char isLfe;
    char pad[1];
    unsigned short azimuthOffsets[6];
    signed char numenvelopes, curenvelope, releaseenvelope, drylevel, progfxlevel;
    char pad1[3];
    FXVOLUME* pFxVolume;
    signed char pitchbend;
    unsigned char vollfolength, pitchlfolength, curvollfoentry, curpitchlfoentry;
    signed char status;
    unsigned short timemult;
    ENVELOPE* paenvelope;
    SCALINGTABLE *pvoltable, *pbendtable, *pvollfo, *ppitchlfo;
    short pitchlfodepth, bendrange, initialdetune;
    unsigned short detunepitch, progpitch, finalpitch;
};
struct SNDMEMREC { unsigned int addr; int size; };
struct SNDMEMSTATE {
    char* pheap;
    SNDMEMREC* r;
    int heapsize;
    unsigned int endaddr;
    int lowmark, nummallocs;
};
struct SNDSYSCAP {
    unsigned short outputratemin, outputratemax;
    unsigned char outputchannelsmin, outputchannelsmax;
    unsigned char voicesmaincpumax, voicesiopcpumax, voicesspumax;
    unsigned char voicesds2dhwmax, voicesdspmax, eax, numrendermodes;
    unsigned short rendermode[6];
};
struct SNDSYSSET {
    int packetbufsize;
    unsigned int randomseed;
    unsigned short maxbanks, outputrate, outputrateiopcpu;
    unsigned char voicesmaincpu, voicesiopcpu, voicesspu, voicesds2dhw, voicesdsp;
    char compatibility;
    float updateperiod;
    unsigned char stealequalpriorityvoices, usesse, useeax, loadiopmodules;
    unsigned char resamplequality, iopcpuresamplequality;
    unsigned char routemaincpufxtoiopcpu, routespufxtoiopcpu;
    unsigned char emulationsubtype, initaram, maxstreams, outputchannels;
    unsigned char outputlfe, outputspdifmode, dtsquality, sndheapthreshold;
    unsigned char numrendermodes, useASIOdriver;
    unsigned short rendermode[6];
    unsigned int arampooladdr;
    int arampoolsize;
    void* fastramaddr;
    int fastramsize;
    char* iopmodulepath;
    char* ASIOconfig;
    void* snd2asio;
    unsigned short virtualspkrcfg3d[6][6];
};
struct SNDSYSVEC {
    unsigned int (*aramalloc)();
    void (*aramfree)();
    void (*abortmsg)();
    void (*profileenter)();
    void (*profileleave)();
};
struct SNDSYSOPTS { SNDSYSCAP cap; SNDSYSSET set; SNDSYSVEC vec; };
struct MIXCONFIG {
    int outputrate;
    void (*chanovercallback)(int);
    unsigned char inputchannels, outputchannels, outputinterleaved;
};

struct SNDUSERDATACBINFO {
    int type;
    void* pdata;
    int size, shandle, sndstrmrequest;
};
struct SNDPROFVOICES {
    unsigned short currentmaincpu;
    unsigned char currentiopcpu, currentspu;
    unsigned short currentdsp, currentds2dhw, currentds3dhw;
    char pad[2];
};
struct BANKLIST;
struct SNDGLOBALSTATE {
    SNDSYSOPTS sso;
    SNDSYSSET prevset;
    signed char installed, incritical, numserverclients100hz, numserverclients;
    short voicestotal;
    signed char numuserdataclients;
    unsigned char cputypes;
    unsigned int audiotick;
    void (*serverclient100hz[6])();
    void (*serverclient[6])();
    void (*userdataclient[4])(SNDUSERDATACBINFO*);
    void (*aemsrestore)();
    int (*aemsstopmodulebanks)();
    int (*aemsstreamrestore)();
    int (*eventrestore)();
    int (*bankremove)(int);
    int (*midirestore)();
    int (*streamrestore)();
    int (*aemsstreampurge)();
    CHANPUB* chan;
    BANKLIST* banklist;
    SNDMEMSTATE* mm;
    unsigned short srcchancfg3d[6][6];
    void (*profileenter)();
    void (*profileleave)();
    char aborted, logmixing;
    void (*logcallbackfn)();
    char debugpad[2];
};
extern SNDGLOBALSTATE sndgs;

namespace Snd {
enum Result;
enum Device {
    DEVICE_MAIN=0, DEVICE_IOP=1, DEVICE_HARDWARE=2, DEVICE_HARDWARE3D=3,
    DEVICE_MAX=4
};
enum OutputMode {
    OUTPUTMODE_MONO=0, OUTPUTMODE_STEREO=1, OUTPUTMODE_4POINT0=2,
    OUTPUTMODE_5POINT1=3, OUTPUTMODE_DTS4POINT0=4, OUTPUTMODE_DTS5POINT1=5,
    OUTPUTMODE_DD5POINT1=6, OUTPUTMODE_PROLOGIC=7, OUTPUTMODE_PROLOGIC2=8,
    OUTPUTMODE_MAX=9
};
enum Channel {
    CHANNEL_ALL=-1, CHANNEL_CENTER=0, CHANNEL_LEFT=1, CHANNEL_RIGHT=2,
    CHANNEL_LEFTSURROUND=3, CHANNEL_RIGHTSURROUND=4, CHANNEL_LFE=5,
    CHANNEL_MAX=6
};
struct VoicesNext { unsigned char value; int changed; };
struct OutputSampleRateNext { unsigned short value; int changed; };
struct OutputModeNext { OutputMode value; int changed; };
struct VariableTimerClient {
    CListDNode ln;
    void (*pClientFunc)(void*);
    void* pClientData;
};
struct Fader {
    VariableTimerClient variableTimerClient;
    float targetVol, incrementPerUpdate;
};
struct StreamSourceChannelState {
    float azimuth;
    unsigned char isDirect, sourceChannel;
    char pad[2];
    float vol;
    Fader fader;
};
extern signed char gVoiceIndexToChannelLut[6][6];
class System {
public:
    static Result CapOutputMode(OutputMode, bool*);
    static Result VectorToCsisMutex();
    static Result VectorToReal6();
    static Result SetMaxBanks(int);
    static Result SetOutputSampleRate(Device, int);
    static Result GetVoices(Device, int*);
    static Result SetVoices(Device, int);
    static Result SetUpdateRate(float);
    static Result Init(int);
    static Result Restore();
    static Result ReInit();
    static Result SetOutputMode(OutputMode);
};
class Memory {
public:
    static Result SetHeap(Device, void*, int);
    static Result SetHeapThreshold(Device, float);
};
struct GlobalFxProcessorData {
    int fxBusTag, busId;
    float fxBusOutputLevel[6];
    Device device;
    int isReset;
    unsigned int instanceHandle;
};
class GlobalFxProcessor {
public:
    static Result CreateInstance(Device, int, GlobalFxProcessor**);
    Result Release();
    Result Reset();
    Result SetCustom(void*);
private:
    GlobalFxProcessor() {}
    
    GlobalFxProcessor(const GlobalFxProcessor&);
    GlobalFxProcessor& operator=(const GlobalFxProcessor&);
    GlobalFxProcessorData data;
};
}

struct SNDSTREAMCHANNEL {
    STREAMHANDLE streamhandle;
    int shandle, packetinstancehandle, lastsndrequesthandle;
    signed char state, fromtap;
    unsigned char useOldAzimuthBehaviour;
    SNDSAMPLEFORMAT cursf, newsf;
    SNDSAMPLEATTR cursa, newsa;
    SNDPLAYOPTS po;
    SNDSTREAMFXVOLUME* pFxVolume;
    SNDFILTERDEF filter[1];
    SNDLINKLIST allocatedrequests, freerequests;
    SNDSTREAMREQUEST* parsingrequest;
    Snd::StreamSourceChannelState sourceChannelState[6];
};
struct SNDSTREAMSTATE { SNDSTREAMCHANNEL* pssc[32]; };
extern SNDSTREAMSTATE sndss;

void SNDLINKI_init(SNDLINKLIST*);
void SNDLINKI_push(SNDLINKLIST*,SNDLINKNODE*);
void SNDLINKI_pushtail(SNDLINKLIST*,SNDLINKNODE*);
SNDLINKNODE* SNDLINKI_pop(SNDLINKLIST*);
void SNDLINKI_remove(SNDLINKLIST*,SNDLINKNODE*);

namespace SndRuntime {
typedef void (*ServiceCallback)();
struct MixerVoiceGroup {
    unsigned char count;
    short voices[6];
    unsigned short azimuths[6];
};
struct PlatformVoice {
    float dryGains[6];
    MixerVoiceGroup group;
};
extern PlatformVoice* platformVoices;
extern Snd::VoicesNext pendingVoiceCounts[4];
extern Snd::OutputSampleRateNext pendingSampleRates[4];
extern Snd::OutputModeNext outputModeNext;
extern void* configuredHeap;
extern int configuredHeapBytes;
extern int configuredOutputMode;
extern int busCount;
extern float masterLevel, effectiveUpdatePeriod, inverseUpdatePeriod;
extern unsigned char outputChannelCount, resamplingQuality;
extern int speakerLayout;
extern unsigned int randomStateWords[6];
extern unsigned char volumeCurve[257];
SNDSYSOPTS& Options();
SNDSYSSET& PreviousSettings();
signed char& Installed();
signed char& CriticalDepth();
SNDMEMSTATE*& Heap();
CHANPUB*& Channels();
void**& EffectProcessors();
int GetOptions(SNDSYSOPTS*);
int SetOptions(SNDSYSOPTS*);
int QueryOutputCapabilities(SNDSYSOPTS*, unsigned char* modes);
int ProbeOutputCapabilities(unsigned char* maximumChannels,unsigned char* modes);
int InitializeCommon(void*, int, int);
int RestoreCommon();
int InitializePlatform(int startMode);
int RestorePlatform(int startMode);
void InitializePublicVoices();
void ReleaseSpeakerTable();
void ConfigureSpeakerAngles();
void PrepareSpeakerTable();
int CountActiveVoices(SNDPROFVOICES*);
extern int variableTimerTick;
extern CListDStack variableTimerClients;
void ServiceVariableTimers();
void Tick100Hz();
void DispatchPacketCallbacks();
void AddService(ServiceCallback);
void RemoveService(ServiceCallback);
void OnVoiceFinished(int);
int GetVoiceIndex(int);
int RemainingVoiceTime(int);
void ClearMemory(void*,int);
void* CopyBytes(void*,const void*,unsigned int);
int PacketBufferedFrames(int);
void NotifyPacketConsumed(int,int,int);
void* NextPacketSamples(int,int,int*,int*);
void InitializeMixer(const MIXCONFIG*);
int InstallCustomEffects(Snd::GlobalFxProcessorData*,void*);
int RemoveCustomEffects(Snd::GlobalFxProcessorData*);
void RestoreMixer();
void MixAudio(void**,int);
void ConfigureMixerPitch(int,int);
void StopMixerVoice(int);
void SetMixerTimeMultiplier(int,int);
void SetMixerLowpass(int,float);
void SetMixerHighpass(int,int);
int MixerVoicePosition(int);
void UpdateVoiceVolume(int);
void UpdateVoiceDryGain(int);
void UpdateVoiceWetGain(int,int);
void UpdateVoicePitch(int);
void ComputeVoiceVolume(int);
void ComputeVoicePitch(int);
void UpdateVoicePan(int);
void StopPlatformVoice(int);
int StopVoiceHandle(int);
int AllocateVoices(int,int,int*,int,int);
SNDSTREAMCHANNEL* FindStream(int);
SNDSTREAMREQUEST* FindStreamRequest(int);
void ServiceStreams();
bool ReadSampleDescription(void*,const void*,std::size_t,SNDSAMPLEFORMAT*,SNDSAMPLEATTR*,SNDSAMPLEDESC*,unsigned char*);
void AddPlatformVoiceFilter(int,const SNDFILTERDEF*);
void InsertFilter(SFILTERNODE**,SFILTERNODE*);
void RemoveFilter(SFILTERNODE**,SFILTERNODE*);
SFILTERNODE* CreateUnpackFilter(int,int,UNPACKINITPARAMS&);
SFILTERNODE* CreateCompressedUnpackFilter(int,int,UNPACKINITPARAMS&);
SFILTERNODE* CreateTimeStretchFilter(void*,int,unsigned char);
void SetTimeStretchRatio(SFILTERNODE*,int);
SFILTERNODE* CreateResampleFilter(unsigned int,bool);
void SetResamplePitch(SFILTERNODE*,int);
SFILTERNODE* CreateHighpassFilter();
void SetHighpassParameters(SFILTERNODE*,int*);
void InitializeMixerEffects();
void RestoreMixerEffects();
float** WetMixBuffers();
unsigned int* WetBusActivity();
float* StoppedWetSamples();
void MarkWetMixNonEmpty();
bool HasMixerEffects();
void MixScaled(int,float,const float*,float*);
void MixGainTransition(float,float,const float*,float*);
void ProcessMixerEffects(int);

void RemoveStreamFaders(SNDSTREAMCHANNEL*);
int RestoreStreams();
int CreateStream(SNDPLAYOPTS*,int,int,void*,int,STREAMHANDLE,bool);
void StartMixerVoice(int,int,int,void*,void*,void*,int,int,int,int,void*,int,int,int);
void ActivateMixerVoice(int);
int StartPlatformVoice(int,int,int,int,int,void* const*,void* const*,void* const*,int);
void SetMultichannelAzimuths(int);
unsigned short ConfiguredSourceAzimuth(int,int);
unsigned short DefaultSourceAzimuth(int,int);
void ApplyPendingSettings(SNDSYSOPTS*);
void ApplyOutputMode(SNDSYSOPTS*,int);
unsigned int DetectProcessorTypes();
Snd::Result ConvertResult(int);
}

void SNDMEMI_constrain(unsigned int*, int*);
void SNDMEMI_init(void*, int);
void* SNDMEMI_allocz(int);
void SNDMEMI_free(void*);
int SNDMEMI_restore();
int SNDI_gettag(SNDTAGINFO*);
void SNDI_patchtohdr(void*,TAGGEDPATCH*,SNDSAMPLEFORMAT*,SNDSAMPLEATTR*,SNDSAMPLEDESC*,unsigned char*);
void SNDI_patchtohdrgen(void*,Sndgendef::GENTAGGEDPATCH*,SNDSAMPLEFORMAT*,SNDSAMPLEATTR*,SNDSAMPLEDESC*);
extern "C" int SNDMEM_gethighwater();
extern "C" {
int SNDvol(int,int);
int SND3dpos(int,int,int);
int SNDpitchmult(int,int);
int SNDCTRL_lowpass(int,int);
int SNDCTRL_drylevel(int,int);
int SNDCTRL_timemult(int,int);
int SNDfxlevel(int,int,int);
int SNDAEMS_asyncloadmodulebank(const char*,int,const char*,int,void*,int,void* (*)(int));
int SNDAEMS_asyncloadmodulebankdone();
int SNDAEMS_asyncloadmodulebankmemdone();
int SNDAEMS_removemodulebank(int);
int PcSndLoadModuleBankMemory(void*,const char*,int,void* (*)(void*,int,int));
int SNDAEMS_asyncloadmodulebankmem(void*,const char*,int,void* (*)(int));
void SNDMIX_setdrygain(int,int,float);
void SNDMIX_setwetgain(int,int,float);
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
void SNDSYS_service();
int SNDplaysetdef(SNDPLAYOPTS*);
int SND_attrsetdef(SNDSAMPLEATTR*);
int SNDPKTPLAY_overhead(int);
int SNDPKTPLAY_create(void (*)(void*,void*),void*,void*,void*,int);
int SNDPKTPLAY_destroy(int);
int SNDPKTPLAY_start(int,SNDSAMPLEFORMAT*,SNDSAMPLEATTR*,SNDPLAYOPTS*);
int SNDPKTPLAY_stop(int);
int SNDPKTPLAY_submit(int,SNDPACKET*);
int SNDPKTPLAY_submitspace(int);
int SNDCTRL_filteradd(int,const SNDFILTERDEF*);
int SNDSTRM_overhead(int,int);
int SNDSTRM_create(SNDPLAYOPTS*,int,int,void*,int);
int SNDSTRM_destroy(int);
int SNDSTRM_status(int,SNDSTREAMSTATUS*);
int SNDSTRM_requeststatus(int,SNDREQUESTSTATUS*);
int SNDSTRM_purge(int);
int SNDSTRM_queuefile(int,int,char*,int);
int SNDSTRM_queuemem(int,int,void*,int);
int SNDSTRM_modifyhold(int,int);
int SNDSTRM_autovol(int,int,int);
int SNDSTRM_setvol(int,Snd::Channel,float);
int SNDSTRM_setazimuth(int,Snd::Channel,float);
int SNDSTRM_fxlevel(int,int,int);
int SNDSTRM_drylevel(int,int);
int SNDSTRM_pitchmult(int,int);
int SNDSTRM_timemult(int,int);
int SNDSTRM_lowpass(int,int);
int SNDSTRM_setgreedylevel(int,int);
}

#if defined(_M_IX86)
static_assert(sizeof(SNDSAMPLEFORMAT)==4 && sizeof(SNDSAMPLEATTR)==104,"SND sample ABI");
static_assert(sizeof(SNDPLAYOPTS)==24 && sizeof(SNDPACKET)==36,"SND packet ABI");
static_assert(sizeof(SNDPACKETENTRY)==32 && sizeof(SNDIPACKETCALLBACK)==8 && sizeof(SNDPACKETSTATE)==900,"SND packet state ABI");
static_assert(sizeof(SNDMEMSTATE)==24 && sizeof(SNDMEMREC)==8,"SND heap ABI");
static_assert(sizeof(CHANPUB)==144 && offsetof(CHANPUB,status)==109 && offsetof(CHANPUB,pFxVolume)==100,"SND public channel ABI");
static_assert(sizeof(SNDSYSCAP)==26 && sizeof(SNDSYSSET)==156,"SND config ABI");
static_assert(sizeof(SNDSYSOPTS)==204 && offsetof(SNDSYSOPTS,vec)==184,"SND options ABI");
static_assert(sizeof(SNDUSERDATACBINFO)==20,"SND user data callback ABI");
static_assert(sizeof(SNDPROFVOICES)==12 && sizeof(Snd::VariableTimerClient)==16,"SND timer and profile ABI");
static_assert(offsetof(SNDGLOBALSTATE,installed)==360 && offsetof(SNDGLOBALSTATE,voicestotal)==364,"SND common counters ABI");
static_assert(offsetof(SNDGLOBALSTATE,serverclient)==396 && offsetof(SNDGLOBALSTATE,userdataclient)==420,"SND callback arrays ABI");
static_assert(offsetof(SNDGLOBALSTATE,chan)==468 && offsetof(SNDGLOBALSTATE,mm)==476,"SND resource owners ABI");
static_assert(offsetof(SNDGLOBALSTATE,profileleave)==556 && offsetof(SNDGLOBALSTATE,logmixing)==561,"SND Windows state ABI");
static_assert(offsetof(SNDGLOBALSTATE,logcallbackfn)==564 && sizeof(SNDGLOBALSTATE)==572,"SND Windows state extent");
static_assert(sizeof(Snd::VoicesNext)==8 && sizeof(Snd::OutputSampleRateNext)==8 && sizeof(Snd::OutputModeNext)==8,"SND pending settings ABI");
static_assert(sizeof(Snd::GlobalFxProcessorData)==44 && sizeof(Snd::GlobalFxProcessor)==44,"SND effect object allocation");
static_assert(sizeof(SNDLINKNODE)==8 && sizeof(SNDLINKLIST)==12 && sizeof(SNDSTREAMREQUEST)==40,"SND request list ABI");
static_assert(sizeof(Snd::Fader)==24 && sizeof(Snd::StreamSourceChannelState)==36,"SND source fade ABI");
static_assert(sizeof(SFILTERNODE)==28 && sizeof(SNDFILTERDEF)==24,"SND filter callback ABI");
static_assert(sizeof(SNDSTREAMCHANNEL)==532 && offsetof(SNDSTREAMCHANNEL,allocatedrequests)==288 && offsetof(SNDSTREAMCHANNEL,sourceChannelState)==316,"SND stream channel ABI");
#endif

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(UNPACKINITPARAMS)==44,"Unpack initialization fields");
static_assert(offsetof(UNPACKINITPARAMS,bits16)==24,"Unpack source representation");
static_assert(offsetof(UNPACKINITPARAMS,voice)==28,"Unpack source voice");
static_assert(offsetof(UNPACKINITPARAMS,unpackgetframe)==40,"Unpack position callback");
static_assert(sizeof(UNPACKFSTATE)==44,"Finite PCM fields");
static_assert(offsetof(UNPACKFSTATE,psample)==28,"Finite PCM sample pointer");
static_assert(offsetof(UNPACKFSTATE,curframe)==32,"Finite PCM position");
static_assert(offsetof(UNPACKFSTATE,totalframes)==36,"Finite PCM length");
static_assert(offsetof(UNPACKFSTATE,bits16)==40,"Finite PCM representation");
static_assert(sizeof(UNPACKLFSTATE)==48,"Looping PCM fields");
static_assert(offsetof(UNPACKLFSTATE,sustainstart)==36,"Looping PCM start");
static_assert(offsetof(UNPACKLFSTATE,sustainend)==40,"Looping PCM inclusive end");
static_assert(offsetof(UNPACKLFSTATE,bits16)==44,"Looping PCM representation");
static_assert(sizeof(UNPACKPFSTATE)==52,"Packet PCM fields");
static_assert(offsetof(UNPACKPFSTATE,packetinstancehandle)==40,"Packet PCM handle");
static_assert(offsetof(UNPACKPFSTATE,prevframesunpacked)==44,"Packet PCM consumed count");
static_assert(offsetof(UNPACKPFSTATE,bits16)==48,"Packet PCM representation");
static_assert(offsetof(UNPACKPFSTATE,samplechan)==49,"Packet PCM source channel");
#endif

#if defined(_M_IX86)
static_assert(sizeof(SNDMIXVOICE)==92 && offsetof(SNDMIXVOICE,filterhead)==64,"Mixer voice fields");
static_assert(sizeof(FT16STATE)==28 && sizeof(LPFRCSTATE)==40,"Mixer output filter fields");
#endif

#if defined(_M_IX86)
static_assert(sizeof(CListNode)==4 && sizeof(MIXFXFILTHEADER)==56 && sizeof(BUSNODE_INSTANCE)==132,"Mixer effect fields");
#endif

#if defined(_M_IX86)
static_assert(sizeof(RSFSTATE)==60 && offsetof(RSFSTATE,history)==44,"PC resample state fields");
#endif

#if defined(_M_IX86)
static_assert(sizeof(SNDFIRSTATE)==60 && sizeof(HPFSTATE)==88,"PC finite impulse filter fields");
#endif

#if defined(_M_IX86)
static_assert(sizeof(TIMESTRETCHSTATE)==6196 && offsetof(TIMESTRETCHSTATE,output)==0x838,"Time stretch sample buffers");
#endif

namespace Snd {
struct XAFSTATE { float sample1,sample2; };
struct MXAPACKETF {
    int numframes;
    float sample1,sample2;
    const unsigned char* psrc;
    float* pdst;
};
struct EAXAVARSF {
    int residual,numsamples,sampledatasize;
    float* presidue;
    float xablockprev[2],xablock[30];
};
class CEAXABLKDecf {
    void (*decodexa)(MXAPACKETF*);
    EAXAVARSF xav;
    MXAPACKETF xap;
public:
    CEAXABLKDecf();
    int Feed(void*,int,int);
    int Decode(float**,int);
    XAFSTATE GetState() const;
    void SetState(const XAFSTATE*);
};
}
struct UNPACKXAFSTATE {
    SFILTERNODE sfn;
    Snd::CEAXABLKDecf* pDecoder;
    unsigned char* psample;
    int totalframes,curframe;
};
struct UNPACKXALFSTATE {
    SFILTERNODE sfn;
    Snd::CEAXABLKDecf* pDecoder;
    int curframe,loopstart,loopend;
    void* ploop;
    int platformver;
    unsigned char* psample;
    int totalframes,startblockmet,feddatabeforess,sustainstart,sustainend;
    float sustainstarts1,sustainstarts2;
};
struct UNPACKXAPFSTATE {
    SFILTERNODE sfn;
    Snd::CEAXABLKDecf* pDecoder;
    unsigned char* psample;
    int totalframes,curframe,platformver,packetinstancehandle;
    unsigned int prevframesunpacked;
    unsigned char samplechan;
    char pad[2];
};
#if defined(_M_IX86)
static_assert(sizeof(Snd::CEAXABLKDecf)==168 && sizeof(Snd::EAXAVARSF)==144 && sizeof(Snd::MXAPACKETF)==20,"EA-XA decoder state");
static_assert(sizeof(UNPACKXAFSTATE)==44 && sizeof(UNPACKXALFSTATE)==84 && sizeof(UNPACKXAPFSTATE)==60,"EA-XA filter states");
#endif

struct SRCSTATE { SFILTERNODE sfn;float* pdata; };
struct LPFSTATE { SFILTERNODE sfn;SNDFIRSTATE fir; };
struct BPFSTATE { SFILTERNODE sfn;SNDFIRSTATE fir; };
struct RESONSTATE {
    SFILTERNODE sfn;
    int samplerate;
    float resonfreq,bw,r,costheta,a0,xn,ynminus1,ynminus2;
};
struct AMPLFSTATE { SFILTERNODE sfn;float gain; };
struct MIXERSTATE { SFILTERNODE sfn;float* ptempbuf;int tempbufframes; };
struct ECHOSTATE {
    SFILTERNODE sfn;
    float *pdelaybuf,*punaligneddelaybuf;
    int sampleindex,bufsamples;
    float fblevels,fbneglevels;
};
struct SPLITSTATE {
    SFILTERNODE sfn;
    void* pdatabuf;
    int sizebuf;
    short mustempty,isempty;
};
int SFILTER_createSOURCE(SRCSTATE*);
int SFILTER_createLPFFIR8(LPFSTATE*);
void SFILTER_modifyLPFFIR8(LPFSTATE*,int*);
int SFILTER_createBPFFIR8(BPFSTATE*);
void SFILTER_modifyBPFFIR8(BPFSTATE*,int*);
int SFILTER_createRESON(RESONSTATE*);
void SFILTER_modifyRESON(RESONSTATE*,int*);
int SFILTER_createAMPLF(AMPLFSTATE*);
void SFILTER_modifyAMPLF(AMPLFSTATE*,int*);
int SFILTER_createECHO(ECHOSTATE*);
void SFILTER_modifyECHO(ECHOSTATE*,int*);
int SFILTER_createMIX(MIXERSTATE*);
int SFILTER_createSPLIT(SPLITSTATE*);
int SFILTER_connect(SFILTERNODE*,SFILTERNODE*,int,int);
namespace SndRuntime {
float* MixerTemporaryBuffer(int);
float* MixerOutputBuffer(int);
}
#if defined(_M_IX86)
static_assert(sizeof(SRCSTATE)==32 && sizeof(LPFSTATE)==88 && sizeof(BPFSTATE)==88,"PC effect filter fields");
static_assert(sizeof(RESONSTATE)==64 && sizeof(AMPLFSTATE)==32 && sizeof(MIXERSTATE)==36,"PC effect arithmetic fields");
static_assert(sizeof(ECHOSTATE)==52 && sizeof(SPLITSTATE)==40,"PC effect delay and fanout fields");
#endif

namespace Snd {
struct MTFSTATE { unsigned int shiftreg,bufframes;int doWholeInit; };
struct UTALKSTATE_CODA {
    const unsigned char* dataptr;
    unsigned int shiftreg;
    int bitcount,mode,voicing_threshold;
    float stepval[64],coeff[12],output[12],history[324],data[432];
};
class CMTBLKDecf {
    UTALKSTATE_CODA mutstate;
    unsigned int mbufframes;
    const unsigned char* mpSrc;
    float* mpDst;
    short mRawframes,mOffset;
    int mRemainingSamples,mSampleDataSize,mdoWholeInit,mHasPCMData,mCodecVersion;
    static void initmut(const unsigned char*,UTALKSTATE_CODA*,int);
public:
    CMTBLKDecf();
    int Feed(void*,int,int);
    int Decode(float**,int);
    MTFSTATE GetState() const;
    void SetState(const MTFSTATE*,int);
    void SetCodecVersion(int);
};
}
struct UNPACKMTFSTATE {
    SFILTERNODE sfn;
    unsigned int totalframes,curframe;
    int platformver;
    Snd::CMTBLKDecf* pDecoder;
};
struct UNPACKMTLFSTATE {
    SFILTERNODE sfn;
    Snd::CMTBLKDecf* pDecoder;
    int curframe,loopstart,loopend;
    void* ploop;
};
struct UNPACKMTPFSTATE {
    SFILTERNODE sfn;
    unsigned char* psample;
    int totalframes,packetinstancehandle;
    unsigned int prevframesunpacked;
    unsigned short curframe;
    int platformver;
    Snd::CMTBLKDecf* pDecoder;
    unsigned char samplechan;
    char pad[3];
};
#if defined(_M_IX86)
static_assert(sizeof(Snd::UTALKSTATE_CODA)==3396 && sizeof(Snd::CMTBLKDecf)==3432,"MT decoder fields");
static_assert(sizeof(UNPACKMTFSTATE)==44 && sizeof(UNPACKMTLFSTATE)==48 && sizeof(UNPACKMTPFSTATE)==60,"MT filter fields");
#endif

extern "C" int SNDSTRM_createtap(STREAMHANDLE,SNDPLAYOPTS*,int,int,void*,int);
extern "C" int SNDSTRM_queuetap(int,int,STREAMREQUESTID);
extern "C" int SNDPROFILE_outputlatency();
