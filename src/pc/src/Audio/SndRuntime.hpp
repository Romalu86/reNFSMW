#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "../../../indep/src/EAXSound/CsisRuntime.hpp"
#include "../../../indep/src/EAXSound/RealStream/src/stream.hpp"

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

int SFILTER_unpackfgetframe(void* memory);
int SFILTER_unpacklfgetframe(void* memory);
int SFILTER_unpackf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags);
int SFILTER_unpacklf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags);
int SFILTER_unpackpf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags);
void SFILTER_unpackfinit(void* memory,UNPACKINITPARAMS* parameters);
void SFILTER_unpacklfinit(void* memory,UNPACKINITPARAMS* parameters);
void SFILTER_unpackpfinit(void* memory,UNPACKINITPARAMS* parameters);

namespace SndRuntime { void InitializePcmByteLookup();
double AudioSine(float angle);
double AudioCosine(float angle); }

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
void SFILTER_timestretchsetratio(TIMESTRETCHSTATE* state,int ratio);
int SFILTER_timestretch(void* memory,int frames,void* source,void* destination,int filterFlags);
void SFILTER_timestretchrestore(void* memory);
int SFILTER_timestretchinit(TIMESTRETCHSTATE* state,unsigned char* data,int voice);
struct RSFSTATE {
    SFILTERNODE sfn;
    unsigned int incr16_16,acc16_16;
    void (*resample)(int,const float*,float*,unsigned int*,unsigned int*,unsigned int,unsigned int);
    short firstdone,centersample;
    float history[4];
};
void SFILTER_rsfsetpitch(RSFSTATE* state,int pitch);
int SFILTER_rsf(void* memory,int frames,void* source,void* destination,int filterFlags);
void SFILTER_rsfinit(RSFSTATE* state,int cpu,int cubic);
struct SNDFIRSTATE {
    float history[8],coef[5],cutLow,cutHigh;
};
struct HPFSTATE { SFILTERNODE sfn; SNDFIRSTATE fir; };
int SFILTER_hpfFIR8(void* memory,int frames,void* source,void* destination,int filterFlags);
int SFILTER_createHPFFIR8(HPFSTATE* state);
void SFILTER_modifyHPFFIR8(HPFSTATE* state,int* parameters);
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
void SFILTER_ft16init(FT16STATE* state);
int SFILTER_ft16(void* memory,int frames,void* source,void* destination,int filterFlags);
int SFILTER_createLPFRC(LPFRCSTATE* state);
void SFILTER_modifyLPFRC(LPFRCSTATE* state,int* parameters);
int SFILTER_lpfRC(void* memory,int frames,void* source,void* destination,int filterFlags);

struct FXVOLUME { float fxLevel; };
struct ENVELOPE { int duration, targetvol; };
struct SCALINGTABLE { signed char xlate[128]; };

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
    static Result CapOutputMode(OutputMode mode, bool* supported);
    static Result VectorToCsisMutex();
    static Result VectorToReal6();
    static Result SetMaxBanks(int banks);
    static Result SetOutputSampleRate(Device device, int rate);
    static Result GetVoices(Device device, int* voices);
    static Result SetVoices(Device device, int voices);
    static Result SetUpdateRate(float rate);
    static Result Init(int flags);
    static Result Restore();
    static Result ReInit();
    static Result SetOutputMode(OutputMode mode);
};
class Memory {
public:
    static Result SetHeap(Device device, void* memory, int bytes);
    static Result SetHeapThreshold(Device device, float threshold);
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
    static Result CreateInstance(Device device, int bus, GlobalFxProcessor** output);
    Result Release();
    Result Reset();
    Result SetCustom(void* definition);
private:
    GlobalFxProcessor() {}

    GlobalFxProcessor(const GlobalFxProcessor& globalFxProcessor);
    GlobalFxProcessor& operator=(const GlobalFxProcessor& other);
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

void SNDLINKI_init(SNDLINKLIST* list);
void SNDLINKI_push(SNDLINKLIST* list,SNDLINKNODE* node);
void SNDLINKI_pushtail(SNDLINKLIST* list,SNDLINKNODE* node);
SNDLINKNODE* SNDLINKI_pop(SNDLINKLIST* list);
void SNDLINKI_remove(SNDLINKLIST* list,SNDLINKNODE* node);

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
int GetOptions(SNDSYSOPTS* destination);
int SetOptions(SNDSYSOPTS* source);
int QueryOutputCapabilities(SNDSYSOPTS* sndsysopts, unsigned char* modes);
int ProbeOutputCapabilities(unsigned char* maximumChannels,unsigned char* modes);
int InitializeCommon(void* memory, int bytes, int platformOption);
int RestoreCommon();
int InitializePlatform(int startMode);
int RestorePlatform(int startMode);
void InitializePublicVoices();
void ReleaseSpeakerTable();
void ConfigureSpeakerAngles();
void PrepareSpeakerTable();
int CountActiveVoices(SNDPROFVOICES* destination);
extern int variableTimerTick;
extern CListDStack variableTimerClients;
void ServiceVariableTimers();
void Tick100Hz();
void DispatchPacketCallbacks();
void AddService(ServiceCallback callback);
void RemoveService(ServiceCallback callback);
void OnVoiceFinished(int voice);
int GetVoiceIndex(int handle);
int RemainingVoiceTime(int handle);
void ClearMemory(void* destination,int bytes);
void* CopyBytes(void* destination,const void* source,unsigned int bytes);
int PacketBufferedFrames(int handle);
void NotifyPacketConsumed(int handle,int source,int frames);
void* NextPacketSamples(int handle,int source,int* frames,int* continuation);
void InitializeMixer(const MIXCONFIG* config);
int InstallCustomEffects(Snd::GlobalFxProcessorData* processor,void* asset);
int RemoveCustomEffects(Snd::GlobalFxProcessorData* processor);
void RestoreMixer();
void MixAudio(void** outputBuffers,int frames);
void ConfigureMixerPitch(int index,int pitch);
void StopMixerVoice(int index);
void SetMixerTimeMultiplier(int index,int ratio);
void SetMixerLowpass(int index,float cutoff);
void SetMixerHighpass(int index,int frequency);
int MixerVoicePosition(int index);
void UpdateVoiceVolume(int voice);
void UpdateVoiceDryGain(int voice);
void UpdateVoiceWetGain(int voice,int bus);
void UpdateVoicePitch(int voice);
void ComputeVoiceVolume(int voice);
void ComputeVoicePitch(int voice);
void UpdateVoicePan(int voice);
void StopPlatformVoice(int voice);
int StopVoiceHandle(int handle);
int AllocateVoices(int wanted,int priority,int* handle,int first,int end);
SNDSTREAMCHANNEL* FindStream(int handle);
SNDSTREAMREQUEST* FindStreamRequest(int handle);
void ServiceStreams();
bool ReadSampleDescription(void* base,const void* bytes,std::size_t count,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDSAMPLEDESC* description,unsigned char* isGeneric);
void AddPlatformVoiceFilter(int index,const SNDFILTERDEF* definition);
void InsertFilter(SFILTERNODE** head,SFILTERNODE* filter);
void RemoveFilter(SFILTERNODE** head,SFILTERNODE* filter);
SFILTERNODE* CreateUnpackFilter(int representation,int mode,UNPACKINITPARAMS& parameters);
SFILTERNODE* CreateCompressedUnpackFilter(int representation,int mode,UNPACKINITPARAMS& parameters);
SFILTERNODE* CreateTimeStretchFilter(void* data,int voice,unsigned char requester);
void SetTimeStretchRatio(SFILTERNODE* filter,int ratio);
SFILTERNODE* CreateResampleFilter(unsigned int cpu,bool cubic);
void SetResamplePitch(SFILTERNODE* filter,int pitch);
SFILTERNODE* CreateHighpassFilter();
void SetHighpassParameters(SFILTERNODE* filter,int* parameters);
void InitializeMixerEffects();
void RestoreMixerEffects();
float** WetMixBuffers();
unsigned int* WetBusActivity();
float* StoppedWetSamples();
void MarkWetMixNonEmpty();
bool HasMixerEffects();
void MixScaled(int frames,float gain,const float* input,float* output);
void MixGainTransition(float previous,float duration,const float* input,float* output);
void ProcessMixerEffects(int frames);

void RemoveStreamFaders(SNDSTREAMCHANNEL* channel);
int RestoreStreams();
int CreateStream(SNDPLAYOPTS* options,int requests,int packets,void* memory,int bytes,STREAMHANDLE tap,bool fromTap);
void StartMixerVoice(int index,int representation,int renderMode,void* samples,void* loop,void* timeData,int channels,int frames,int sustainStart,int sustainEnd,void* reservedVoiceData,int reservedVoiceValue,int platformVersion,int requester);
void ActivateMixerVoice(int index);
int StartPlatformVoice(int voice,int loopStart,int loopEnd,int lowpass,int highpass,void* const* samples,void* const* loopData,void* const* timeData,int platformVersion);
void SetMultichannelAzimuths(int voice);
unsigned short ConfiguredSourceAzimuth(int channels,int source);
unsigned short DefaultSourceAzimuth(int channels,int source);
void ApplyPendingSettings(SNDSYSOPTS* options);
void ApplyOutputMode(SNDSYSOPTS* options,int mode);
unsigned int DetectProcessorTypes();
Snd::Result ConvertResult(int result);
}

void SNDMEMI_constrain(unsigned int* offset, int* bytes);
void SNDMEMI_init(void* memory, int bytes);
void* SNDMEMI_allocz(int bytes);
void SNDMEMI_free(void* memory);
int SNDMEMI_restore();
int SNDI_gettag(SNDTAGINFO* tag);
void SNDI_patchtohdr(void* base,TAGGEDPATCH* patch,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDSAMPLEDESC* description,unsigned char* isGeneric);
void SNDI_patchtohdrgen(void* base,Sndgendef::GENTAGGEDPATCH* patch,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDSAMPLEDESC* description);
extern "C" int SNDMEM_gethighwater();
extern "C" {
int SNDvol(int handle,int volume);
int SND3dpos(int handle,int azimuth,int elevation);
int SNDpitchmult(int handle,int pitch);
int SNDCTRL_lowpass(int handle,int cutoff);
int SNDCTRL_drylevel(int handle,int level);
int SNDCTRL_timemult(int handle,int rate);
int SNDfxlevel(int handle,int bus,int level);
int SNDAEMS_asyncloadmodulebank(const char* filename,int fileoffset,const char* streamname,int streamoffset,void* buffer,int bytes,void* (*allocate)(int));
int SNDAEMS_asyncloadmodulebankdone();
int SNDAEMS_asyncloadmodulebankmemdone();
int SNDAEMS_removemodulebank(int handle);
int PcSndLoadModuleBankMemory(void* memory,const char* streamname,int streamoffset,void* (*allocate)(void*,int,int));
int SNDAEMS_asyncloadmodulebankmem(void* memory,const char* streamname,int streamoffset,void* (*allocate)(int));
void SNDMIX_setdrygain(int index,int channel,float gain);
void SNDMIX_setwetgain(int index,int bus,float gain);
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
void SNDSYS_service();
int SNDplaysetdef(SNDPLAYOPTS* options);
int SND_attrsetdef(SNDSAMPLEATTR* attributes);
int SNDPKTPLAY_overhead(int packets);
int SNDPKTPLAY_create(void (*release)(void*,void*),void* framesCallback,void* client,void* memory,int bytes);
int SNDPKTPLAY_destroy(int handle);
int SNDPKTPLAY_start(int handle,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDPLAYOPTS* options);
int SNDPKTPLAY_stop(int handle);
int SNDPKTPLAY_submit(int handle,SNDPACKET* packet);
int SNDPKTPLAY_submitspace(int handle);
int SNDCTRL_filteradd(int handle,const SNDFILTERDEF* filter);
int SNDSTRM_overhead(int requests,int packets);
int SNDSTRM_create(SNDPLAYOPTS* options,int requests,int packets,void* memory,int bytes);
int SNDSTRM_destroy(int handle);
int SNDSTRM_status(int handle,SNDSTREAMSTATUS* result);
int SNDSTRM_requeststatus(int handle,SNDREQUESTSTATUS* result);
int SNDSTRM_purge(int handle);
int SNDSTRM_queuefile(int handle,int hold,char* filename,int offset);
int SNDSTRM_queuemem(int handle,int hold,void* address,int offset);
int SNDSTRM_modifyhold(int handle,int hold);
int SNDSTRM_autovol(int handle,int duration,int volume);
int SNDSTRM_setvol(int handle,Snd::Channel selected,float level);
int SNDSTRM_setazimuth(int handle,Snd::Channel selected,float degrees);
int SNDSTRM_fxlevel(int handle,int bus,int level);
int SNDSTRM_drylevel(int handle,int level);
int SNDSTRM_pitchmult(int handle,int pitch);
int SNDSTRM_timemult(int handle,int rate);
int SNDSTRM_lowpass(int handle,int cutoff);
int SNDSTRM_setgreedylevel(int handle,int level);
}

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
    int Feed(void* samples,int sampleBytes,int frames);
    int Decode(float** output,int frames);
    XAFSTATE GetState() const;
    void SetState(const XAFSTATE* state);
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
int SFILTER_createSOURCE(SRCSTATE* state);
int SFILTER_createLPFFIR8(LPFSTATE* state);
void SFILTER_modifyLPFFIR8(LPFSTATE* state,int* parameters);
int SFILTER_createBPFFIR8(BPFSTATE* state);
void SFILTER_modifyBPFFIR8(BPFSTATE* state,int* parameters);
int SFILTER_createRESON(RESONSTATE* state);
void SFILTER_modifyRESON(RESONSTATE* state,int* parameters);
int SFILTER_createAMPLF(AMPLFSTATE* state);
void SFILTER_modifyAMPLF(AMPLFSTATE* state,int* parameters);
int SFILTER_createECHO(ECHOSTATE* state);
void SFILTER_modifyECHO(ECHOSTATE* state,int* parameters);
int SFILTER_createMIX(MIXERSTATE* state);
int SFILTER_createSPLIT(SPLITSTATE* state);
int SFILTER_connect(SFILTERNODE* source,SFILTERNODE* destination,int sourceOutput,int destinationInput);
namespace SndRuntime {
float* MixerTemporaryBuffer(int index);
float* MixerOutputBuffer(int index);
}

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
    static void initmut(const unsigned char* data,UTALKSTATE_CODA* state,int whole);
public:
    CMTBLKDecf();
    int Feed(void* samples,int sampleBytes,int frames);
    int Decode(float** output,int frames);
    MTFSTATE GetState() const;
    void SetState(const MTFSTATE* state,int ignoreSamples);
    void SetCodecVersion(int version);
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

extern "C" int SNDSTRM_createtap(STREAMHANDLE stream,SNDPLAYOPTS* options,int requests,int packets,void* memory,int bytes);
extern "C" int SNDSTRM_queuetap(int handle,int hold,STREAMREQUESTID request);
extern "C" int SNDPROFILE_outputlatency();
