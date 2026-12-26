#include "../../../indep/src/Identifiers/Sound.hpp"
#include "SndRuntime.hpp"
#include <new>
#include <algorithm>
#include <cmath>
#include <stdexcept>

Snd::Result Snd::GlobalFxProcessor::CreateInstance(Device device,int bus,GlobalFxProcessor** output)
{
    SNDSYS_entercritical();
    void* memory=SNDMEMI_allocz(44);
    SNDSYS_leavecritical();
    if (!memory) return static_cast<Result>(-2);
    GlobalFxProcessor* processor=new(memory) GlobalFxProcessor();
    processor->data.fxBusTag=AUDIO_CHUNK_EFFECTS_BUS;
    processor->data.busId=bus;
    for (int channel=0;channel<6;++channel) processor->data.fxBusOutputLevel[channel]=1.0f;
    processor->data.device=device;
    processor->data.isReset=1;
    *output=processor;
    return static_cast<Result>(0);
}
Snd::Result Snd::GlobalFxProcessor::Reset()
{
    if (data.fxBusTag==AUDIO_CHUNK_EFFECTS_BUS)
    {
        if (!data.isReset) data.instanceHandle=static_cast<unsigned int>(SndRuntime::RemoveCustomEffects(&data));
        data.isReset=1;
    }
    return static_cast<Result>(0);
}
Snd::Result Snd::GlobalFxProcessor::SetCustom(void* definition)
{
    if (!data.isReset) Reset();
    const int handle=SndRuntime::InstallCustomEffects(&data,definition);
    data.isReset=0;
    data.instanceHandle=static_cast<unsigned int>(handle);
    return static_cast<Result>(0);
}
Snd::Result Snd::GlobalFxProcessor::Release()
{
    if (data.fxBusTag==AUDIO_CHUNK_EFFECTS_BUS)
    {
        if (!data.isReset) Reset();
        std::memset(&data,0,sizeof(data));
        this->~GlobalFxProcessor();
        SNDSYS_entercritical();
        SNDMEMI_free(this);
        SNDSYS_leavecritical();
    }
    return static_cast<Result>(0);
}

namespace {
void* effectDescriptorAllocation;
float** wetMixBuffers;
unsigned int* wetBusActive;
float* stoppedWetSamples;
void** effectProcessors;
bool effectsInstalled;
bool effectProcessingEnabled;
int wetMixClear;
void* AllocateEffectStorage(int bytes)
{
    void* memory=SNDMEMI_allocz(bytes);
    if (!memory) throw std::bad_alloc();
    return memory;
}
BUSNODE_INSTANCE* NextEffectInstance(BUSNODE_INSTANCE* instance)
{
    return reinterpret_cast<BUSNODE_INSTANCE*>(instance->ln.GetNext());
}
BUSNODE_INSTANCE* CreateEffectInstance(int outputRate,int bus,void* asset);
int RemoveEffectInstance(int bus,BUSNODE_INSTANCE* instance);
}
namespace SndRuntime {
void**& EffectProcessors() { return effectProcessors; }
float** WetMixBuffers() { return wetMixBuffers; }
unsigned int* WetBusActivity() { return wetBusActive; }
float* StoppedWetSamples() { return stoppedWetSamples; }
void MarkWetMixNonEmpty() { wetMixClear=0; }
bool HasMixerEffects() { return effectProcessingEnabled; }
void InitializeMixerEffects()
{
    effectDescriptorAllocation=AllocateEffectStorage(busCount*12);
    ClearMemory(effectDescriptorAllocation,busCount*12);
    unsigned char* memory=static_cast<unsigned char*>(effectDescriptorAllocation);
    wetMixBuffers=new(memory) float*[busCount];
    wetBusActive=new(memory+busCount*4) unsigned int[busCount];
    stoppedWetSamples=new(memory+busCount*8) float[busCount];
    void* processorMemory=AllocateEffectStorage(busCount*4);
    ClearMemory(processorMemory,busCount*4);
    effectProcessors=new(processorMemory) void*[busCount];
    effectsInstalled=true;
}
void RestoreMixerEffects()
{
    if (!effectsInstalled) return;
    SNDMEMI_free(effectDescriptorAllocation);
    for (int bus=0;bus<busCount;++bus)
    {
        BUSNODE_INSTANCE* instance=static_cast<BUSNODE_INSTANCE*>(effectProcessors[bus]);
        while (instance)
        {
            BUSNODE_INSTANCE* next=NextEffectInstance(instance);
            SNDMEMI_free(instance);
            instance=next;
        }
    }
    SNDMEMI_free(effectProcessors);
    effectsInstalled=false;
}
int InstallCustomEffects(Snd::GlobalFxProcessorData* processor,void* asset)
{
    SNDSYS_entercritical();
    BUSNODE_INSTANCE* instance=CreateEffectInstance(sndgs.sso.set.outputrate,processor->busId,asset);
    SNDSYS_leavecritical();
    return static_cast<int>(reinterpret_cast<std::uintptr_t>(instance));
}
int RemoveCustomEffects(Snd::GlobalFxProcessorData* processor)
{
    SNDSYS_entercritical();
    const int result=RemoveEffectInstance(processor->busId,reinterpret_cast<BUSNODE_INSTANCE*>(static_cast<std::uintptr_t>(processor->instanceHandle)));
    SNDSYS_leavecritical();
    return result;
}
}

namespace {
int RequestEffectInput(SFILTERNODE& filter,int frames,void* source,void* destination)
{
    SFILTERNODE* next=filter.pfnnext;
    return next ? next->filterfn(next,frames,destination,source,filter.requester) : frames;
}
void InitializeEffectNode(SFILTERNODE& node,int (*filter)(void*,int,void*,void*,int),void (*restore)(void*)=0)
{
    node=SFILTERNODE();node.filterfn=filter;node.restorefn=restore;
}
float* AllocateEffectSamples(int count)
{
    return new(AllocateEffectStorage(count*4)) float[count];
}
double ResonanceRootApproximation(float value)
{
    const double first=0.5f*static_cast<double>(value);
    const double second=first*value*-0.25f;
    const double third=second*value*-0.5f;
    const double fourth=third*value*-0.625f;
    const double fifth=fourth*value*-0.699999988079071f;
    const double sixth=fifth*value*-0.75f;
    const double seventh=sixth*value*-0.7857000231742859f;
    return seventh+sixth+fifth+fourth+third+second+first+1.0;
}
int EchoDelaySamples(int rate,int milliseconds)
{
    const unsigned int product=static_cast<unsigned int>(rate/16)*static_cast<unsigned int>(milliseconds);
    int candidate=static_cast<int>(product)/1000;
    candidate=std::max(candidate,3);
    for (;;++candidate)
    {
        int divisor=2;
        for (;static_cast<__int64>(divisor)*divisor<=candidate;++divisor)
            if (candidate%divisor==0) break;
        if (static_cast<__int64>(divisor)*divisor>candidate) return candidate*16;
    }
}
}
int SFILTER_src(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    SRCSTATE& state=*static_cast<SRCSTATE*>(memory);
    SndRuntime::CopyBytes(destination,state.pdata,frames*4);state.pdata+=frames;return frames;
}
int SFILTER_createSOURCE(SRCSTATE* state)
{
    state->sfn.pfnnext=0;state->sfn.pfnnext2=0;
    state->sfn.pfnprev1=0;state->sfn.pfnprev2=0;
    state->sfn.clean=0;state->pdata=0;return 0;
}
void SFILTER_initSOURCE(SRCSTATE* state,void* input)
{
    state->sfn.restorefn=0;state->sfn.filterfn=SFILTER_src;state->pdata=static_cast<float*>(input);
}
int SFILTER_connect(SFILTERNODE* source,SFILTERNODE* destination,int sourceOutput,int destinationInput)
{
    if (sourceOutput!=1 && sourceOutput!=2) return -1;
    SFILTERNODE** input=destinationInput==1 ? &destination->pfnnext : destinationInput==2 ? &destination->pfnnext2 : 0;
    if (!input || *input) return -1;
    SFILTERNODE*& previous=sourceOutput==1 ? source->pfnprev1 : source->pfnprev2;
    previous=destination;*input=source;destination->requester=static_cast<unsigned char>(sourceOutput);return 0;
}
int SFILTER_splitter(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    SPLITSTATE& state=*static_cast<SPLITSTATE*>(memory);
    if (state.mustempty) { state.mustempty=0;state.isempty=1; }
    if (state.sizebuf<frames)
    {
        if (state.pdatabuf) SNDMEMI_free(state.pdatabuf);
        state.pdatabuf=AllocateEffectSamples(frames);state.sizebuf=frames;
    }
    if (state.isempty)
    {
        SFILTERNODE* next=state.sfn.pfnnext;
        const int result=next->filterfn(next,frames,destination,source,1);
        if (result<=0) return result;
        SndRuntime::CopyBytes(destination,source,frames*4);
        SndRuntime::CopyBytes(state.pdatabuf,source,frames*4);
        state.isempty=0;
    }
    else
    {
        SndRuntime::CopyBytes(destination,state.pdatabuf,frames*4);state.mustempty=1;
    }
    return frames;
}
void SFILTER_splitrestore(void* memory)
{
    SPLITSTATE& state=*static_cast<SPLITSTATE*>(memory);if (state.pdatabuf) SNDMEMI_free(state.pdatabuf);
}
int SFILTER_createSPLIT(SPLITSTATE* state)
{
    InitializeEffectNode(state->sfn,SFILTER_splitter,SFILTER_splitrestore);
    state->pdatabuf=0;state->sizebuf=0;state->mustempty=0;state->isempty=1;return 0;
}
int SFILTER_mixer(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    MIXERSTATE& state=*static_cast<MIXERSTATE*>(memory);
    if (state.tempbufframes<frames)
    {
        if (state.ptempbuf) SNDMEMI_free(state.ptempbuf);
        state.tempbufframes=frames;state.ptempbuf=AllocateEffectSamples(frames);
    }
    SFILTERNODE* first=state.sfn.pfnnext;
    int result=first->filterfn(first,frames,source,destination,1);
    if (result<=0) return result;
    SFILTERNODE* second=state.sfn.pfnnext2;
    result=second->filterfn(second,frames,source,state.ptempbuf,2);
    if (result<=0) return result;
    float* output=static_cast<float*>(destination);
    for (int i=0;i<frames;++i) output[i]+=state.ptempbuf[i];
    return frames;
}
void SFILTER_mixerrestore(void* memory)
{
    MIXERSTATE& state=*static_cast<MIXERSTATE*>(memory);if (state.ptempbuf) SNDMEMI_free(state.ptempbuf);
}
int SFILTER_createMIX(MIXERSTATE* state)
{
    InitializeEffectNode(state->sfn,SFILTER_mixer,SFILTER_mixerrestore);
    state->ptempbuf=0;state->tempbufframes=0;return 0;
}
int SFILTER_amplf(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    AMPLFSTATE& state=*static_cast<AMPLFSTATE*>(memory);
    const int result=RequestEffectInput(state.sfn,frames,source,destination);
    if (result<=0) return result;
    const float* input=static_cast<float*>(source);float* output=static_cast<float*>(destination);
    for (int i=0;i<frames;++i) output[i]=static_cast<float>(static_cast<double>(input[i])*state.gain);
    return frames;
}
int SFILTER_createAMPLF(AMPLFSTATE* state)
{
    InitializeEffectNode(state->sfn,SFILTER_amplf);state->gain=0.0f;return 0;
}
void SFILTER_modifyAMPLF(AMPLFSTATE* state,int* parameters) { state->gain=parameters[0]*0.00390625f; }
int SFILTER_echo(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    ECHOSTATE& state=*static_cast<ECHOSTATE*>(memory);
    const int result=RequestEffectInput(state.sfn,frames,source,destination);
    if (result<=0) return result;
    const float* input=static_cast<float*>(source);float* output=static_cast<float*>(destination);
    int remaining=frames;
    while (remaining>0)
    {
        if (state.sampleindex>=state.bufsamples) state.sampleindex=0;
        const int count=std::min(remaining,state.bufsamples-state.sampleindex);
        float* delay=state.pdelaybuf+state.sampleindex;
        for (int i=0;i<count;i+=4)
        {
            double feedback[4];
            for (int j=0;j<4;++j)
            {
                feedback[j]=static_cast<double>(state.fblevels)*delay[i+j]+input[i+j]+9.999999682655225e-21f;
                if (j>=2) feedback[j]=static_cast<float>(feedback[j]);
            }
            for (int j=0;j<4;++j) output[i+j]=static_cast<float>(feedback[j]*state.fbneglevels+delay[i+j]);
            for (int j=0;j<4;++j) delay[i+j]=static_cast<float>(feedback[j]);
        }
        state.sampleindex+=count;input+=count;output+=count;remaining-=count;
    }
    return frames;
}
void SFILTER_echorestore(void* memory)
{
    ECHOSTATE& state=*static_cast<ECHOSTATE*>(memory);
    if (state.punaligneddelaybuf)
    {
        SNDMEMI_free(state.punaligneddelaybuf);state.punaligneddelaybuf=0;state.pdelaybuf=0;
    }
}
int SFILTER_createECHO(ECHOSTATE* state)
{
    InitializeEffectNode(state->sfn,SFILTER_echo,SFILTER_echorestore);
    state->pdelaybuf=0;state->punaligneddelaybuf=0;return 0;
}
void SFILTER_modifyECHO(ECHOSTATE* state,int* parameters)
{
    const int feedback=parameters[0]>>1;
    SFILTER_echorestore(state);
    state->fblevels=feedback*0.007874015718698502f;state->fbneglevels=-state->fblevels;
    state->bufsamples=EchoDelaySamples(parameters[1]>>8,parameters[2]>>8);
    state->punaligneddelaybuf=static_cast<float*>(AllocateEffectStorage(state->bufsamples*4+16));
    state->pdelaybuf=reinterpret_cast<float*>((reinterpret_cast<std::uintptr_t>(state->punaligneddelaybuf)+15u)&~std::uintptr_t(15u));
    SndRuntime::ClearMemory(state->pdelaybuf,state->bufsamples*4);state->sampleindex=0;
}
int SFILTER_reson(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    RESONSTATE& state=*static_cast<RESONSTATE*>(memory);
    frames=RequestEffectInput(state.sfn,frames,source,destination);
    if (frames<=0) return frames;
    const float* input=static_cast<float*>(source);float* output=static_cast<float*>(destination);
    if (state.bw<state.samplerate*static_cast<double>(0.6366197466850281f) && state.resonfreq>0.0f && state.resonfreq<(state.samplerate>>1))
    {
        for (int i=0;i<frames;++i)
        {
            output[i]=static_cast<float>((static_cast<double>(input[i])+9.999999682655225e-21f)*state.a0+
                2.0*state.r*state.costheta*state.ynminus1-static_cast<double>(state.r)*state.r*state.ynminus2);
            state.ynminus2=state.ynminus1;state.ynminus1=output[i];
        }
    }
    else for (int i=0;i<frames;++i) output[i]=input[i];
    return frames;
}
int SFILTER_createRESON(RESONSTATE* state)
{
    InitializeEffectNode(state->sfn,SFILTER_reson);state->xn=0;state->ynminus1=0;state->ynminus2=0;return 0;
}
void SFILTER_modifyRESON(RESONSTATE* state,int* parameters)
{
    state->samplerate=parameters[1]>>8;state->resonfreq=static_cast<float>(parameters[0]>>8);state->bw=static_cast<float>(parameters[2]>>8);
    state->r=static_cast<float>(1.0-state->bw*static_cast<double>(3.1415927410125732f)/state->samplerate);
    const float square=state->r*state->r;
    const float phase=static_cast<float>(state->resonfreq*static_cast<double>(6.2831854820251465f)/state->samplerate);
    state->costheta=static_cast<float>(2.0*state->r/(static_cast<double>(square)+1.0)*SndRuntime::AudioCosine(phase));
    const float rootArgument=static_cast<float>(-static_cast<double>(state->costheta)*state->costheta);
    const float gain=parameters[3]*0.00390625f;
    state->a0=static_cast<float>((1.0-square)*ResonanceRootApproximation(rootArgument)*gain);
}

namespace {
const signed char EffectOutputDuplicates[1296]={
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,2,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,2,3,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,2,3,4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,2,3,4,5,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,3,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,2,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,2,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,3,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,2,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,2,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
};

const unsigned char EffectHeadChannels[217]={
    255,
    1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,
    0,0,0,0,0,0,1,2,0,0,0,0,1,3,0,0,0,0,1,3,0,0,0,0,1,4,0,0,0,0,1,4,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,0,0,0,1,0,3,0,0,0,2,1,4,0,0,0,2,1,4,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,4,0,0,1,3,4,5,0,0,1,3,4,5,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,4,5,0,1,2,3,4,5,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,4,5,6
};

const int EffectModuleBytes[10]={4,8,4,4,8,8,4,8,4,4};
unsigned int ReadEffectUnsigned(const unsigned char* bytes,int count)
{
    unsigned int result=0;
    for (int i=0;i<count;++i) result=(result<<8)|bytes[i];
    return result;
}
int ReadEffectSigned(const unsigned char* bytes,int count)
{
    unsigned int result=ReadEffectUnsigned(bytes,count);
    if (count<4 && (result&(1u<<(count*8-1)))) result|=(~0u)<<(count*8);
    return static_cast<int>(result);
}
int EffectFilterCount(const BUSNODE_INSTANCE& instance,int channels)
{
    return ReadEffectSigned(reinterpret_cast<const unsigned char*>(instance.headerInfo.numfiltersstruct[channels-1]),4);
}
int EffectConnectionCount(const BUSNODE_INSTANCE& instance,int channels)
{
    return ReadEffectSigned(reinterpret_cast<const unsigned char*>(instance.headerInfo.numconnectsstruct[channels-1]),4);
}
int EffectHeadChannel(int sourceChannels,int outputChannels,int selector)
{
    if (sourceChannels<1 || sourceChannels>6 || outputChannels<1 || outputChannels>6 || selector<0 || selector>6)
        throw std::invalid_argument("Invalid effect channel selector");
    const int row=(sourceChannels-1)*6+outputChannels-1;
    const int channel=EffectHeadChannels[row*6+selector];
    if (channel>6) throw std::invalid_argument("Invalid effect head");
    return channel;
}
int ShiftEffectParameter(int value) { return static_cast<int>(static_cast<unsigned int>(value)<<8); }
template<class T> T* AllocateEffectNode(int bytes)
{
    return new(AllocateEffectStorage(bytes)) T();
}
SFILTERNODE* CreateEffectModule(int outputRate,const unsigned char* module)
{
    int parameters[4]={};
    switch (module[0])
    {
    case 0:
    {
        SRCSTATE* state=AllocateEffectNode<SRCSTATE>(32);SFILTER_createSOURCE(state);return &state->sfn;
    }
    case 1:
    {
        LPFRCSTATE* state=AllocateEffectNode<LPFRCSTATE>(40);
        parameters[0]=ShiftEffectParameter(ReadEffectSigned(module+4,2));
        parameters[1]=ShiftEffectParameter(outputRate);parameters[2]=ReadEffectSigned(module+6,2);
        SFILTER_createLPFRC(state);SFILTER_modifyLPFRC(state,parameters);return &state->sfn;
    }
    case 2:
    {
        LPFSTATE* state=AllocateEffectNode<LPFSTATE>(88);
        parameters[0]=ShiftEffectParameter(ReadEffectSigned(module+2,2));parameters[1]=ShiftEffectParameter(outputRate);
        SFILTER_createLPFFIR8(state);SFILTER_modifyLPFFIR8(state,parameters);return &state->sfn;
    }
    case 3:
    {
        HPFSTATE* state=AllocateEffectNode<HPFSTATE>(88);
        parameters[0]=ShiftEffectParameter(ReadEffectSigned(module+2,2));parameters[1]=ShiftEffectParameter(outputRate);
        SFILTER_createHPFFIR8(state);SFILTER_modifyHPFFIR8(state,parameters);return &state->sfn;
    }
    case 4:
    {
        BPFSTATE* state=AllocateEffectNode<BPFSTATE>(88);
        parameters[0]=ShiftEffectParameter(ReadEffectSigned(module+4,2));parameters[1]=ShiftEffectParameter(ReadEffectSigned(module+6,2));
        parameters[2]=ShiftEffectParameter(outputRate);
        SFILTER_createBPFFIR8(state);SFILTER_modifyBPFFIR8(state,parameters);return &state->sfn;
    }
    case 5:
    {
        RESONSTATE* state=AllocateEffectNode<RESONSTATE>(64);
        parameters[0]=ShiftEffectParameter(ReadEffectSigned(module+2,2));parameters[1]=ShiftEffectParameter(outputRate);
        parameters[2]=ShiftEffectParameter(ReadEffectSigned(module+4,2));parameters[3]=ReadEffectSigned(module+6,2);
        SFILTER_createRESON(state);SFILTER_modifyRESON(state,parameters);return &state->sfn;
    }
    case 6:
    {
        AMPLFSTATE* state=AllocateEffectNode<AMPLFSTATE>(32);parameters[0]=ReadEffectSigned(module+2,2);
        SFILTER_createAMPLF(state);SFILTER_modifyAMPLF(state,parameters);return &state->sfn;
    }
    case 7:
    {
        ECHOSTATE* state=AllocateEffectNode<ECHOSTATE>(52);
        parameters[0]=ReadEffectSigned(module+2,2);parameters[1]=ShiftEffectParameter(outputRate);
        parameters[2]=ShiftEffectParameter(ReadEffectSigned(module+4,2));
        SFILTER_createECHO(state);SFILTER_modifyECHO(state,parameters);return &state->sfn;
    }
    case 8:
    {
        MIXERSTATE* state=AllocateEffectNode<MIXERSTATE>(36);SFILTER_createMIX(state);return &state->sfn;
    }
    case 9:
    {
        SPLITSTATE* state=AllocateEffectNode<SPLITSTATE>(40);SFILTER_createSPLIT(state);return &state->sfn;
    }
    default:throw std::invalid_argument("Invalid effect module type");
    }
}
void CreateEffectGraph(int outputRate,int bus,BUSNODE_INSTANCE& instance,const unsigned char* modules,const unsigned char* connections)
{
    const int count=EffectFilterCount(instance,instance.validstructoutputs);
    instance.phead=new(AllocateEffectStorage(28)) void*[7]();
    instance.pfilterlist=new(AllocateEffectStorage(count*4)) SFILTERNODE*[count];
    const unsigned char* module=modules;
    instance.indexToSrcModule=-1;
    for (int index=0;index<count;++index)
    {
        SFILTERNODE* filter=CreateEffectModule(outputRate,module);instance.pfilterlist[index]=filter;
        if (module[0]==0 && instance.indexToSrcModule<0) instance.indexToSrcModule=index;
        const unsigned int selector=module[1];
        if (selector)
        {
            if (module[0]==9)
            {
                instance.phead[EffectHeadChannel(instance.validstructoutputs,SndRuntime::outputChannelCount,selector&15u)]=filter;
                instance.phead[EffectHeadChannel(instance.validstructoutputs,SndRuntime::outputChannelCount,selector>>4)]=filter;
            }
            else instance.phead[EffectHeadChannel(instance.validstructoutputs,SndRuntime::outputChannelCount,selector)]=filter;
        }
        module+=EffectModuleBytes[module[0]];
    }
    const int connectionCount=EffectConnectionCount(instance,instance.validstructoutputs);
    for (int index=0;index<connectionCount;++index,connections+=12)
    {
        const unsigned int first=ReadEffectUnsigned(connections,4),second=ReadEffectUnsigned(connections+4,4);
        if (first>=static_cast<unsigned int>(count) || second>=static_cast<unsigned int>(count)) throw std::invalid_argument("Invalid effect connection");
        SFILTER_connect(instance.pfilterlist[first],instance.pfilterlist[second],connections[8],connections[9]);
    }
    wetMixClear=3000;
    SndRuntime::ClearMemory(wetMixBuffers[bus],1024);
    if (instance.indexToSrcModule<0) throw std::invalid_argument("Effect source is missing");
    for (int channel=0;channel<6;++channel) instance.outputLevelcur[channel]=instance.outputLevelnew[channel]=1.0f;
    instance.outputLevelChanged=0;
}
void DestroyEffectGraph(int bus,BUSNODE_INSTANCE& instance)
{
    if (!wetBusActive[bus]) return;
    const int count=EffectFilterCount(instance,instance.lastoutputchannels);
    for (int index=0;index<count;++index)
    {
        SFILTERNODE* node=instance.pfilterlist[index];
        if (node->restorefn) { node->restorefn(node);node->restorefn=0; }
        if (node) { SNDMEMI_free(node);instance.pfilterlist[index]=0; }
    }
    if (instance.pfilterlist) { SNDMEMI_free(instance.pfilterlist);instance.pfilterlist=0; }
    for (int channel=0;channel<6;++channel) instance.phead[channel]=0;
    if (instance.phead) { SNDMEMI_free(instance.phead);instance.phead=0; }
    SndRuntime::ClearMemory(wetMixBuffers[bus],1024);
}
BUSNODE_INSTANCE* CreateEffectInstance(int outputRate,int bus,void* asset)
{
    if (!effectProcessors[bus]) wetMixBuffers[bus]=AllocateEffectSamples(256);
    void* memory=SNDMEMI_allocz(132);
    if (!memory) return 0;
    BUSNODE_INSTANCE* instance=new(memory) BUSNODE_INSTANCE();
    instance->ln.SetNext(static_cast<CListNode*>(effectProcessors[bus]));effectProcessors[bus]=instance;
    std::memcpy(&instance->headerInfo,asset,56);
    int selected=SndRuntime::outputChannelCount;
    while (selected>0 && !EffectFilterCount(*instance,selected)) --selected;
    if (!selected) throw std::invalid_argument("Effect has no output structure");
    instance->lastoutputchannels=selected;instance->validstructoutputs=selected;
    const unsigned char* modules=static_cast<const unsigned char*>(asset)+56;
    for (int structure=1;structure<selected;++structure)
    {
        const int count=EffectFilterCount(*instance,structure);
        for (int index=0;index<count;++index)
        {
            if (modules[0]>=10) throw std::invalid_argument("Invalid effect module type");
            modules+=EffectModuleBytes[modules[0]];
        }
        modules+=EffectConnectionCount(*instance,structure)*12;
    }
    const unsigned char* connections=modules;
    for (int index=0;index<EffectFilterCount(*instance,selected);++index)
    {
        if (connections[0]>=10) throw std::invalid_argument("Invalid effect module type");
        connections+=EffectModuleBytes[connections[0]];
    }
    CreateEffectGraph(outputRate,bus,*instance,modules,connections);
    effectProcessingEnabled=true;wetBusActive[bus]=1;return instance;
}
int RemoveEffectInstance(int bus,BUSNODE_INSTANCE* instance)
{
    DestroyEffectGraph(bus,*instance);
    BUSNODE_INSTANCE* current=static_cast<BUSNODE_INSTANCE*>(effectProcessors[bus]);
    BUSNODE_INSTANCE* previous=0;
    while (current && current!=instance) { previous=current;current=NextEffectInstance(current); }
    if (current)
    {
        BUSNODE_INSTANCE* next=NextEffectInstance(current);
        if (previous) previous->ln.SetNext(next ? &next->ln : 0);else effectProcessors[bus]=next;
        SNDMEMI_free(instance);
    }
    if (!effectProcessors[bus])
    {
        wetBusActive[bus]=0;
        if (wetMixBuffers[bus]) { SNDMEMI_free(wetMixBuffers[bus]);wetMixBuffers[bus]=0; }
    }
    return 0;
}
void AddEffectOutput(int frames,float oldGain,float gain,bool changed,const float* input,float* output)
{
    if (changed)
    {
        SndRuntime::MixGainTransition(oldGain,gain,input,output);
        input+=16;
        output+=16;
        frames-=16;
    }
    SndRuntime::MixScaled(frames,gain,input,output);
}
}
namespace SndRuntime {
void ProcessMixerEffects(int frames)
{
    if (++wetMixClear>=3000) return;
    for (int bus=0;bus<busCount;++bus)
    {
        BUSNODE_INSTANCE* instance=static_cast<BUSNODE_INSTANCE*>(effectProcessors[bus]);
        if (!instance) continue;
        do
        {
            BUSNODE_INSTANCE* next=NextEffectInstance(instance);
            bool mixed[6]={};
            if (EffectFilterCount(*instance,instance->validstructoutputs))
            {
                SRCSTATE* source=reinterpret_cast<SRCSTATE*>(instance->pfilterlist[instance->indexToSrcModule]);
                SFILTER_initSOURCE(source,wetMixBuffers[bus]);
                for (int channel=0;channel<outputChannelCount;++channel)
                {
                    SFILTERNODE* head=static_cast<SFILTERNODE*>(instance->phead[channel+1]);
                    if (mixed[channel] || !head) continue;
                    head->filterfn(head,frames,MixerTemporaryBuffer(0),MixerTemporaryBuffer(1),channel+1);
                    const bool changed=instance->outputLevelChanged==1;
                    const float gain=instance->outputLevelnew[channel],previous=instance->outputLevelcur[channel];
                    AddEffectOutput(frames,previous,gain,changed,MixerTemporaryBuffer(1),MixerOutputBuffer(channel));
                    mixed[channel]=true;
                    const int row=(((instance->validstructoutputs-1)*6+outputChannelCount-1)*6+channel)*6;
                    for (int target=0;target<outputChannelCount;++target)
                    {
                        const int duplicate=EffectOutputDuplicates[row+target];
                        if (duplicate<0) continue;
                        const float duplicateGain=changed ? gain : instance->outputLevelnew[target];
                        AddEffectOutput(frames,previous,duplicateGain,changed,MixerTemporaryBuffer(1),MixerOutputBuffer(duplicate));
                        mixed[duplicate]=true;
                    }
                    if (changed) instance->outputLevelcur[channel]=gain;
                }
            }
            instance->outputLevelChanged=0;instance=next;
        } while (instance);
        ClearMemory(wetMixBuffers[bus],frames*4);
    }
}
}
