#include "../../../indep/src/Identifiers/MediaLimits.hpp"
#include <VC71Round.h>
#include "SndRuntime.hpp"
#include <algorithm>
#include <cmath>
#include <new>
#include <xmmintrin.h>

namespace {
struct MixerState {
    MIXCONFIG config;
    unsigned short outputFrameIncrement;
    void* temporaryAllocations[2];
    float* temporary[2];
    void* mixAllocations[6];
    float* mix[6];
    short* interleavedSamples;
    float stoppedDry[6];
    SFILTERNODE* outputFilters[6];
    LPFRCSTATE* masterLowpass[6];
    FT16STATE outputConversion[6];
    SNDMIXVOICE* voices;
};
MixerState mixer={};
void* AllocateMixerStorage(int bytes)
{
    void* memory=SNDMEMI_allocz(bytes);
    if (!memory) throw std::bad_alloc();
    return memory;
}
float* AlignMixerBuffer(void* memory,unsigned int prefix)
{
    const std::uintptr_t address=reinterpret_cast<std::uintptr_t>(memory)+prefix;
    return reinterpret_cast<float*>((address+63u)&~std::uintptr_t(63u));
}
}

namespace SndRuntime {
void MixScaled(int frames,float gain,const float* input,float* output)
{
    if (sndgs.cputypes&2u)
    {
        const __m128 gainVector=_mm_set1_ps(gain);
        int remaining=frames;
        while (remaining>0 && ((remaining&15)!=0 ||
            (reinterpret_cast<std::uintptr_t>(input)&15u)!=0 ||
            (reinterpret_cast<std::uintptr_t>(output)&15u)!=0))
        {
            --remaining;
            const __m128 product=_mm_mul_ss(_mm_load_ss(input+remaining),gainVector);
            _mm_store_ss(output+remaining,_mm_add_ss(product,_mm_load_ss(output+remaining)));
        }
        while (remaining>0)
        {
            remaining-=16;
            const __m128 first=_mm_mul_ps(_mm_load_ps(input+remaining),gainVector);
            const __m128 second=_mm_mul_ps(_mm_load_ps(input+remaining+4),gainVector);
            const __m128 third=_mm_mul_ps(_mm_load_ps(input+remaining+8),gainVector);
            const __m128 fourth=_mm_mul_ps(_mm_load_ps(input+remaining+12),gainVector);
            _mm_store_ps(output+remaining,_mm_add_ps(first,_mm_load_ps(output+remaining)));
            _mm_store_ps(output+remaining+4,_mm_add_ps(second,_mm_load_ps(output+remaining+4)));
            _mm_store_ps(output+remaining+8,_mm_add_ps(third,_mm_load_ps(output+remaining+8)));
            _mm_store_ps(output+remaining+12,_mm_add_ps(fourth,_mm_load_ps(output+remaining+12)));
        }
    }
    else
        for (int i=frames-1;i>=0;--i)
            output[i]=static_cast<float>(static_cast<double>(input[i])*gain+output[i]);
}
void MixGainTransition(float previous,float next,const float* input,float* output)
{
    const double delta=(static_cast<double>(next)-previous)*0.05882352963089943f;
    for (int i=0;i<16;++i)
        output[i]=static_cast<float>(input[i]*(static_cast<double>(previous)+delta*(i+1))+output[i]);
}
}

namespace {
using SndRuntime::MixScaled;
using SndRuntime::MixGainTransition;

const float stoppedTail[16]={0.9411764740943909f,0.8823529481887817f,0.8235294222831726f,0.7647058963775635f,0.7058823704719543f,0.6470588445663452f,0.5882353186607361f,0.529411792755127f,0.47058823704719543f,0.4117647111415863f,0.3529411852359772f,0.29411765933036804f,0.23529411852359772f,0.1764705926179886f,0.11764705926179886f,0.05882352963089943f};
void MixStoppedTail(float& sample,float* output)
{
    for (int i=0;i<16;++i) output[i]=static_cast<float>(static_cast<double>(sample)*stoppedTail[i]+output[i]);
    sample=0.0f;
}
int MixChangedGains(SNDMIXVOICE& voice)
{
    const int result=voice.filterhead->filterfn(voice.filterhead,16,mixer.temporary[0],mixer.temporary[1],0);
    if (result<=0)
    {
        for (int bus=0;bus<SndRuntime::busCount;++bus) voice.wetbusgainprev[bus]=voice.wetbusgain[bus];
        for (int channel=0;channel<mixer.config.outputchannels;++channel) voice.drybusgainprev[channel]=voice.drybusgain[channel];
        return 0;
    }
    voice.lastmixed=mixer.temporary[1][15];
    for (int bus=0;bus<SndRuntime::busCount;++bus)
    {
        if (!SndRuntime::WetBusActivity()[bus]) continue;
        float& previous=voice.wetbusgainprev[bus];
        const float gain=voice.wetbusgain[bus];
        if (previous!=gain) { MixGainTransition(previous,gain,mixer.temporary[1],SndRuntime::WetMixBuffers()[bus]);previous=gain; }
        else if (gain!=0.0f) MixScaled(16,gain,mixer.temporary[1],SndRuntime::WetMixBuffers()[bus]);
    }
    for (int channel=0;channel<mixer.config.outputchannels;++channel)
    {
        float& previous=voice.drybusgainprev[channel];
        const float gain=voice.drybusgain[channel];
        if (previous!=gain) { MixGainTransition(previous,gain,mixer.temporary[1],mixer.mix[channel]);previous=gain; }
        else if (gain!=0.0f) MixScaled(16,gain,mixer.temporary[1],mixer.mix[channel]);
    }
    return 16;
}
void ReleaseFinishedVoice(int voice)
{
    SndRuntime::StopMixerVoice(voice);
    mixer.config.chanovercallback(voice);
}
void MixAudioSlice(void** outputs,int frames)
{
    for (int bus=0;bus<SndRuntime::busCount;++bus)
        if (SndRuntime::WetBusActivity()[bus] && SndRuntime::StoppedWetSamples()[bus]!=0.0f)
            MixStoppedTail(SndRuntime::StoppedWetSamples()[bus],SndRuntime::WetMixBuffers()[bus]);
    for (int channel=0;channel<mixer.config.outputchannels;++channel)
    {
        SndRuntime::ClearMemory(mixer.mix[channel],frames*4);
        if (mixer.stoppedDry[channel]!=0.0f) MixStoppedTail(mixer.stoppedDry[channel],mixer.mix[channel]);
    }
    for (int index=0;index<mixer.config.inputchannels;++index)
    {
        SNDMIXVOICE& voice=mixer.voices[index];
        if (voice.status!=2 || !voice.filterhead) continue;
        int offset=0;
        if (voice.gainchanged)
        {
            offset=MixChangedGains(voice);
            voice.gainchanged=0;
        }
        const int remaining=frames-offset;
        if (remaining<=0) continue;
        const int result=voice.filterhead->filterfn(voice.filterhead,remaining,mixer.temporary[0],mixer.temporary[1],0);
        if (result<0) { ReleaseFinishedVoice(index);continue; }
        if (!result) continue;
        voice.lastmixed=mixer.temporary[1][result-1];
        for (int channel=0;channel<mixer.config.outputchannels;++channel)
            if (voice.drybusgain[channel]!=0.0f)
                MixScaled(result,voice.drybusgain[channel],mixer.temporary[1],mixer.mix[channel]+offset);
        for (int bus=0;bus<SndRuntime::busCount;++bus)
            if (SndRuntime::WetBusActivity()[bus] && voice.wetbusgain[bus]!=0.0f)
            {
                MixScaled(result,voice.wetbusgain[bus],mixer.temporary[1],SndRuntime::WetMixBuffers()[bus]+offset);
                SndRuntime::MarkWetMixNonEmpty();
            }
    }
    if (SndRuntime::HasMixerEffects()) SndRuntime::ProcessMixerEffects(frames);
    for (int channel=0;channel<mixer.config.outputchannels;++channel)
    {
        SFILTERNODE* output=mixer.outputFilters[channel];
        if (mixer.masterLowpass[channel])
        {
            LPFRCSTATE* lowpass=mixer.masterLowpass[channel];
            lowpass->sfn.filterfn(lowpass,frames,mixer.mix[channel],mixer.temporary[0],0);
            output->filterfn(output,frames,mixer.temporary[0],outputs[channel],0);
        }
        else output->filterfn(output,frames,mixer.mix[channel],outputs[channel],0);
    }
}
void ConfigureLowpass(LPFRCSTATE& filter,float cutoff)
{
    const int rate=sndgs.sso.set.outputrate;
    const float scaled=static_cast<float>(rate*static_cast<double>(cutoff));
    int parameters[3]={static_cast<int>(static_cast<unsigned int>(static_cast<int>(::RoundSampleToLong(scaled)))<<7),rate<<8,256};
    SFILTER_modifyLPFRC(&filter,parameters);
}
void SetMasterLowpass(float cutoff)
{
    for (int channel=0;channel<mixer.config.outputchannels;++channel)
    {
        LPFRCSTATE*& filter=mixer.masterLowpass[channel];
        if (cutoff<1.0f)
        {
            if (!filter) { filter=new(AllocateMixerStorage(40)) LPFRCSTATE();SFILTER_createLPFRC(filter); }
            ConfigureLowpass(*filter,cutoff);
        }
        else if (filter) { SNDMEMI_free(filter);filter=0; }
    }
}
}

namespace SndRuntime {
void InsertFilter(SFILTERNODE** head,SFILTERNODE* filter)
{
    SFILTERNODE* previous=0;
    SFILTERNODE* current=*head;
    while (current && current->priority<filter->priority) { previous=current;current=current->pfnnext; }
    filter->pfnnext=current;
    filter->pfnprev1=previous;
    if (current) current->pfnprev1=filter;
    if (previous) previous->pfnnext=filter;
    else *head=filter;
}
void RemoveFilter(SFILTERNODE** head,SFILTERNODE* filter)
{
    if (*head==filter) { *head=filter->pfnnext;return; }
    for (SFILTERNODE* previous=*head;previous;previous=previous->pfnnext)
        if (previous->pfnnext==filter)
        {
            previous->pfnnext=filter->pfnnext;
            if (filter->pfnnext) filter->pfnnext->pfnprev1=previous;
            return;
        }
}
void InitializeMixer(const MIXCONFIG* config)
{
    mixer.config=*config;
    SNDSYS_entercritical();
    InitializeMixerEffects();
    for (int bus=0;bus<busCount;++bus) WetBusActivity()[bus]=0;
    for (int i=0;i<2;++i)
    {
        mixer.temporaryAllocations[i]=AllocateMixerStorage(SOUND_PING_PONG_BUFFER_BYTES);
        mixer.temporary[i]=AlignMixerBuffer(mixer.temporaryAllocations[i],8);
    }
    if (config->outputinterleaved)
        mixer.interleavedSamples=static_cast<short*>(AllocateMixerStorage(config->outputchannels*512));
    for (int channel=0;channel<config->outputchannels;++channel)
    {
        mixer.mixAllocations[channel]=AllocateMixerStorage(SOUND_MIX_CHANNEL_BUFFER_BYTES);
        mixer.mix[channel]=AlignMixerBuffer(mixer.mixAllocations[channel],0);
    }
    if (config->inputchannels)
    {
        const int bytes=(92+busCount*8)*config->inputchannels;
        void* memory=AllocateMixerStorage(bytes);
        ClearMemory(memory,bytes);
        mixer.voices=new(memory) SNDMIXVOICE[config->inputchannels]();
        float* gains=reinterpret_cast<float*>(static_cast<unsigned char*>(memory)+92*config->inputchannels);
        for (int voice=0;voice<config->inputchannels;++voice)
        {
            mixer.voices[voice].wetbusgainprev=new(gains) float[busCount];gains+=busCount;
            mixer.voices[voice].wetbusgain=new(gains) float[busCount];gains+=busCount;
        }
    }
    SNDSYS_leavecritical();
    InitializePcmByteLookup();
    mixer.outputFrameIncrement=config->outputinterleaved ? static_cast<unsigned short>(config->outputchannels*512) : 512;
    for (int channel=0;channel<config->outputchannels;++channel)
    {
        mixer.outputFilters[channel]=0;
        FT16STATE& filter=mixer.outputConversion[channel];
        SFILTER_ft16init(&filter);
        filter.sfn.priority=0;
        filter.sfn.requester=0;
        InsertFilter(&mixer.outputFilters[channel],&filter.sfn);
        ClearMemory(mixer.mix[channel],1024);
    }
}
void RestoreMixer()
{
    SNDSYS_entercritical();
    RestoreMixerEffects();
    if (mixer.interleavedSamples) { SNDMEMI_free(mixer.interleavedSamples);mixer.interleavedSamples=0; }
    if (mixer.voices) { SNDMEMI_free(mixer.voices);mixer.voices=0; }
    for (int i=0;i<2;++i)
        if (mixer.temporaryAllocations[i]) { SNDMEMI_free(mixer.temporaryAllocations[i]);mixer.temporaryAllocations[i]=0; }
    for (int channel=0;channel<mixer.config.outputchannels;++channel)
        if (mixer.mixAllocations[channel]) { SNDMEMI_free(mixer.mixAllocations[channel]);mixer.mixAllocations[channel]=0; }
    SetMasterLowpass(1.0f);
    SNDSYS_leavecritical();
}
void StartMixerVoice(int index,int representation,int renderMode,void* samples,void* loop,void* timeData,
    int channels,int frames,int sustainStart,int sustainEnd,void* reservedVoiceData,int reservedVoiceValue,int platformVersion,int requester)
{
    SNDMIXVOICE& voice=mixer.voices[index];
    voice.filterhead=0;voice.pups=0;voice.ptss=0;voice.prss=0;voice.plps=0;voice.phps=0;
    UNPACKINITPARAMS parameters={samples,loop,channels,frames,sustainStart,sustainEnd,representation!=9,index,sndgs.cputypes,platformVersion,0};
    const int mode=renderMode==0 ? 2 : (renderMode==1 && sustainEnd>0 ? 1 : 0);
    SFILTERNODE* unpack=CreateUnpackFilter(representation,mode,parameters);
    voice.pups=unpack;
    voice.unpackgetframe=parameters.unpackgetframe;
    if (unpack)
    {
        unpack->priority=240;unpack->requester=static_cast<unsigned char>(requester);
        InsertFilter(&voice.filterhead,unpack);
    }
    if (timeData)
    {
        voice.ptss=CreateTimeStretchFilter(timeData,renderMode ? -1 : index,static_cast<unsigned char>(requester));
        voice.ptss->priority=200;
        InsertFilter(&voice.filterhead,voice.ptss);
    }
    voice.status=1;
}
void ActivateMixerVoice(int index)
{
    SNDMIXVOICE& voice=mixer.voices[index];
    voice.gainchanged=0;voice.lastmixed=0.0f;
    for (int bus=0;bus<busCount;++bus) voice.wetbusgainprev[bus]=voice.wetbusgain[bus];
    for (int channel=0;channel<mixer.config.outputchannels;++channel) voice.drybusgainprev[channel]=voice.drybusgain[channel];
    voice.status=2;
}
void StopMixerVoice(int index)
{
    SNDMIXVOICE& voice=mixer.voices[index];
    for (int bus=0;bus<busCount;++bus)
        StoppedWetSamples()[bus]=static_cast<float>(static_cast<double>(voice.wetbusgainprev[bus])*voice.lastmixed+StoppedWetSamples()[bus]);
    for (int channel=0;channel<mixer.config.outputchannels;++channel)
        mixer.stoppedDry[channel]=static_cast<float>(static_cast<double>(voice.drybusgainprev[channel])*voice.lastmixed+mixer.stoppedDry[channel]);
    while (voice.filterhead)
    {
        SFILTERNODE* filter=voice.filterhead;
        if (filter->restorefn) filter->restorefn(filter);
        SFILTERNODE* next=filter->pfnnext;
        SNDMEMI_free(filter);voice.filterhead=next;
    }
    voice.status=0;
}
void ConfigureMixerPitch(int index,int pitch)
{
    if (pitch>262144) pitch=262144;
    SNDMIXVOICE& voice=mixer.voices[index];
    if (!voice.prss)
    {
        voice.prss=CreateResampleFilter(sndgs.cputypes,resamplingQuality>=50);
        voice.prss->priority=160;voice.prss->requester=0;
        InsertFilter(&voice.filterhead,voice.prss);
    }
    SetResamplePitch(voice.prss,pitch);
}
void SetMixerTimeMultiplier(int index,int ratio)
{
    if (mixer.voices[index].ptss) SetTimeStretchRatio(mixer.voices[index].ptss,ratio);
}
void SetMixerLowpass(int index,float cutoff)
{
    SNDMIXVOICE& voice=mixer.voices[index];
    if (cutoff<1.0f)
    {
        if (!voice.plps)
        {
            LPFRCSTATE* filter=new(AllocateMixerStorage(40)) LPFRCSTATE();
            SFILTER_createLPFRC(filter);
            filter->sfn.priority=40;filter->sfn.requester=0;
            voice.plps=&filter->sfn;InsertFilter(&voice.filterhead,voice.plps);
        }
        ConfigureLowpass(*reinterpret_cast<LPFRCSTATE*>(voice.plps),cutoff);
    }
    else if (voice.plps) { RemoveFilter(&voice.filterhead,voice.plps);SNDMEMI_free(voice.plps);voice.plps=0; }
}
void SetMixerHighpass(int index,int frequency)
{
    SNDMIXVOICE& voice=mixer.voices[index];
    if (frequency>0)
    {
        if (!voice.phps)
        {
            voice.phps=CreateHighpassFilter();voice.phps->priority=80;voice.phps->requester=0;
            InsertFilter(&voice.filterhead,voice.phps);
        }
        int parameters[2]={static_cast<int>(static_cast<unsigned int>(frequency)<<8),static_cast<int>(sndgs.sso.set.outputrate)<<8};
        SetHighpassParameters(voice.phps,parameters);
    }
    else if (voice.phps) { RemoveFilter(&voice.filterhead,voice.phps);SNDMEMI_free(voice.phps);voice.phps=0; }
}
int MixerVoicePosition(int index)
{
    SNDMIXVOICE& voice=mixer.voices[index];
    return voice.unpackgetframe ? voice.unpackgetframe(voice.pups) : -1;
}
void AddPlatformVoiceFilter(int index,const SNDFILTERDEF* definition)
{
    const CHANPUB& owner=sndgs.chan[index];
    for (int source=0;source<owner.numchan;++source)
    {
        void* state=AllocateMixerStorage(definition->statesize);
        SFILTERNODE* filter=new(state) SFILTERNODE;
        definition->filterinit(state,definition->id,source);
        filter->priority=static_cast<unsigned short>(definition->priority);
        filter->filterfn=definition->filter;filter->restorefn=definition->filterrestore;filter->requester=0;
        InsertFilter(&mixer.voices[owner.voices[source]].filterhead,filter);
    }
}
void MixAudio(void** outputBuffers,int frames)
{
    if (mixer.config.outputinterleaved)
    {
        short* output=static_cast<short*>(outputBuffers[0]);
        const unsigned char stereo[2]={1,0},quad[4]={3,0,2,1},surround[6]={4,1,0,5,3,2};
        const unsigned char* mapping=mixer.config.outputchannels==2 ? stereo : mixer.config.outputchannels==4 ? quad : surround;
        while (frames>0)
        {
            const int count=std::min(frames,256);
            void* planar[6];
            for (int channel=0;channel<mixer.config.outputchannels;++channel) planar[channel]=mixer.interleavedSamples+channel*count;
            MixAudioSlice(planar,count);
            if (mixer.config.outputchannels==2 || mixer.config.outputchannels==4 || mixer.config.outputchannels==6)
                for (int sample=0;sample<count;++sample)
                    for (int channel=0;channel<mixer.config.outputchannels;++channel)
                        *output++=static_cast<short*>(planar[mapping[channel]])[sample];
            frames-=256;
        }
    }
    else
    {
        unsigned char* output[6];
        for (int channel=0;channel<mixer.config.outputchannels;++channel) output[channel]=static_cast<unsigned char*>(outputBuffers[channel]);
        while (frames>0)
        {
            const int count=std::min(frames,256);
            void* planar[6];
            for (int channel=0;channel<mixer.config.outputchannels;++channel) planar[channel]=output[channel];
            MixAudioSlice(planar,count);
            for (int channel=0;channel<mixer.config.outputchannels;++channel) output[channel]+=mixer.outputFrameIncrement;
            frames-=256;
        }
    }
}
}
extern "C" void SNDMIX_setdrygain(int index,int channel,float gain)
{
    mixer.voices[index].drybusgain[channel]=gain;mixer.voices[index].gainchanged=1;
}
extern "C" void SNDMIX_setwetgain(int index,int bus,float gain)
{
    mixer.voices[index].wetbusgain[bus]=gain;mixer.voices[index].gainchanged=1;
}

extern "C" void SNDMIX_setmasterlowpass(float cutoff)
{
    SetMasterLowpass(cutoff);
}

namespace SndRuntime {
float* MixerTemporaryBuffer(int index) { return mixer.temporary[index]; }
float* MixerOutputBuffer(int index) { return mixer.mix[index]; }
}
