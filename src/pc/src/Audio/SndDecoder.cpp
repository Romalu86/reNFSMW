#include "../../../indep/src/Identifiers/AudioValues.hpp"
#include "../../../indep/src/Identifiers/MediaLimits.hpp"
#include "../../../indep/src/Identifiers/Sound.hpp"
#include "SndRuntime.hpp"
#include <new>
#include <cmath>
#include <xmmintrin.h>
#include <algorithm>
#include <stdexcept>

namespace {
unsigned int ReadBigEndian(const unsigned char* data,unsigned int count)
{
    unsigned int result=0;
    for (unsigned int i=0;i<count;++i) result=(result<<8)|data[i];
    if (count && count<4 && (result&(1u<<(count*8-1)))) result|=(~0u)<<(count*8);
    return result;
}
bool ReadTaggedValue(SNDTAGINFO& tag,const unsigned char* end)
{
    while ((!end || tag.ptag<end) && *tag.ptag==AUDIO_PATCH_TAG_PADDING) ++tag.ptag;
    if ((end && tag.ptag>=end) || *tag.ptag==AUDIO_PATCH_TAG_PATCH_END) return false;
    tag.tagtype=*tag.ptag++;
    if (tag.tagtype==AUDIO_PATCH_TAG_SECTION_END || tag.tagtype==AUDIO_PATCH_TAG_PATCH_BOUNDARY) return true;
    if (end && tag.ptag>=end) return false;
    tag.tagsize=*tag.ptag++;
    if (tag.tagsize==AUDIO_PATCH_TAG_PATCH_END)
    {
        if (end && end-tag.ptag<4) return false;
        tag.tagsize=ReadBigEndian(tag.ptag,4);
        tag.ptag+=4;
    }
    if (end && tag.tagsize>static_cast<std::size_t>(end-tag.ptag)) return false;
    tag.tagptr=tag.ptag;
    if (tag.tagsize<=4) tag.tagval=static_cast<int>(ReadBigEndian(tag.ptag,tag.tagsize));
    tag.ptag+=tag.tagsize;
    return true;
}
bool ReadSampleHeader(void* base,const unsigned char* data,const unsigned char* end,
    SNDSAMPLEFORMAT& format,SNDSAMPLEATTR& attributes,SNDSAMPLEDESC& description,unsigned char* isGeneric)
{
    format=SNDSAMPLEFORMAT();
    attributes=SNDSAMPLEATTR();
    description=SNDSAMPLEDESC();
    if (end && end-data<4) return false;
    const bool generic=std::memcmp(data,"GSTR",4)==0;
    if (isGeneric) *isGeneric=generic ? 1 : 0;
    if (end && end-data<(generic ? 8 : 4)) return false;
    SND_attrsetdef(&attributes);
    format.samplerate=generic ? 48000 : 22050;
    format.channels=1;
    format.samplerep=10;
    unsigned short renderMode=0;
    int userdata=0;
    SNDTAGINFO tag={data+(generic ? 8 : 4),0,0,0,0};
    while (ReadTaggedValue(tag,end))
    {
        if (generic)
        {
            switch (tag.tagtype)
            {
            case AUDIO_PATCH_TAG_CHANNEL_COUNT: format.channels=static_cast<unsigned char>(tag.tagval);break;
            case AUDIO_PATCH_TAG_SAMPLE_RATE: format.samplerate=static_cast<unsigned short>(tag.tagval);break;
            case AUDIO_PATCH_TAG_FRAME_COUNT: description.totalframes=static_cast<unsigned int>(tag.tagval);break;
            case AUDIO_PATCH_TAG_SAMPLE_REPRESENTATION: format.samplerep=static_cast<unsigned char>(tag.tagval);break;
            case AUDIO_PATCH_TAG_USER_DATA:
                if (userdata<4) { attributes.puserdata[userdata]=const_cast<unsigned char*>(tag.tagptr);attributes.userdatasize[userdata++]=static_cast<int>(tag.tagsize); }
                break;
            default: break;
            }
            if (tag.tagtype==AUDIO_PATCH_TAG_PATCH_BOUNDARY) break;
            continue;
        }
        if (tag.tagtype==AUDIO_PATCH_TAG_SAMPLE_REPRESENTATION) format.samplerep=static_cast<unsigned char>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_CHANNEL_COUNT) format.channels=static_cast<unsigned char>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_SAMPLE_RATE) format.samplerate=static_cast<unsigned short>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_FRAME_COUNT) description.totalframes=static_cast<unsigned int>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_PLATFORM_VERSION) attributes.platformver=static_cast<unsigned char>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_EFFECT_LEVEL) attributes.fxlevel0=static_cast<signed char>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_PITCH_BEND_RANGE) attributes.bendrange=static_cast<signed char>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_PRIORITY) attributes.priority=static_cast<signed char>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_RENDER_MODE) renderMode=static_cast<unsigned short>(tag.tagval);
        else if (tag.tagtype==AUDIO_PATCH_TAG_USER_DATA)
        {
            if (userdata<4) { attributes.puserdata[userdata]=const_cast<unsigned char*>(tag.tagptr);attributes.userdatasize[userdata++]=static_cast<int>(tag.tagsize); }
        }
        else
        {
            int source=-1;
            if (tag.tagtype>=AUDIO_PATCH_TAG_AZIMUTH_FIRST && tag.tagtype<=AUDIO_PATCH_TAG_AZIMUTH_FOURTH) source=tag.tagtype-AUDIO_PATCH_TAG_AZIMUTH_FIRST;
            else if (tag.tagtype==AUDIO_PATCH_TAG_AZIMUTH_FIFTH || tag.tagtype==AUDIO_PATCH_TAG_AZIMUTH_SIXTH) source=tag.tagtype-AUDIO_PATCH_TAG_AZIMUTH_FIFTH_INDEX_BASE;
            if (source>=0) attributes.azimuth[source]=static_cast<unsigned short>(tag.tagval);
            else
            {
                if (tag.tagtype>=AUDIO_PATCH_TAG_TIME_SCALE_DATA_FIRST && tag.tagtype<=AUDIO_PATCH_TAG_TIME_SCALE_DATA_FOURTH) source=tag.tagtype-AUDIO_PATCH_TAG_TIME_SCALE_DATA_FIRST;
                else if (tag.tagtype==AUDIO_PATCH_TAG_TIME_SCALE_DATA_FIFTH || tag.tagtype==AUDIO_PATCH_TAG_TIME_SCALE_DATA_SIXTH) source=tag.tagtype-AUDIO_PATCH_TAG_TIME_SCALE_DATA_FIFTH_INDEX_BASE;
                if (source>=0)
                {
                    void* storage=SNDMEMI_allocz(static_cast<int>(tag.tagsize));
                    if (!storage) return false;
                    SndRuntime::CopyBytes(storage,tag.tagptr,tag.tagsize);
                    attributes.ptsdata[source]=storage;
                    attributes.tsdatasize[source]=static_cast<int>(tag.tagsize);
                }
                else
                {
                    if (tag.tagtype==AUDIO_PATCH_TAG_SAMPLES_FIRST) source=0;
                    else if (tag.tagtype==AUDIO_PATCH_TAG_SAMPLES_SECOND) source=1;
                    else if (tag.tagtype==AUDIO_PATCH_TAG_SAMPLES_THIRD || tag.tagtype==AUDIO_PATCH_TAG_SAMPLES_FOURTH) source=tag.tagtype-AUDIO_PATCH_TAG_SAMPLES_THIRD_INDEX_BASE;
                    else if (tag.tagtype==AUDIO_PATCH_TAG_SAMPLES_FIFTH || tag.tagtype==AUDIO_PATCH_TAG_SAMPLES_SIXTH) source=tag.tagtype-AUDIO_PATCH_TAG_SAMPLES_FIFTH_INDEX_BASE;
                    if (source>=0) description.psamples[source]=reinterpret_cast<void*>(static_cast<std::uintptr_t>(static_cast<unsigned int>(tag.tagval)));
                }
            }
        }
    }
    if (format.channels>6) return false;
    attributes.rendermode=generic ? 4 : renderMode;
    if (generic) attributes.platformver=2;
    for (int source=0;source<format.channels;++source)
    {
        if (!generic && SndRuntime::speakerLayout==1 && format.channels==2) attributes.azimuth[source]=0;
        attributes.azimuth[source]=static_cast<unsigned short>(attributes.azimuth[source]+SndRuntime::ConfiguredSourceAzimuth(format.channels,source));
        if (!generic && (!renderMode || (renderMode&4)))
            description.psamples[source]=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(base)+reinterpret_cast<std::uintptr_t>(description.psamples[source]));
    }
    return true;
}
}

int SNDI_gettag(SNDTAGINFO* tag) { return ReadTaggedValue(*tag,0) ? 1 : 0; }
void SNDI_patchtohdr(void* base,TAGGEDPATCH* patch,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDSAMPLEDESC* description,unsigned char* isGeneric)
{
    ReadSampleHeader(base,reinterpret_cast<const unsigned char*>(patch),0,*format,*attributes,*description,isGeneric);
}
void SNDI_patchtohdrgen(void* base,Sndgendef::GENTAGGEDPATCH* patch,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDSAMPLEDESC* description)
{
    ReadSampleHeader(base,reinterpret_cast<const unsigned char*>(patch),0,*format,*attributes,*description,0);
}
namespace SndRuntime {
bool ReadSampleDescription(void* base,const void* bytes,std::size_t count,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDSAMPLEDESC* description,unsigned char* isGeneric)
{
    const unsigned char* begin=static_cast<const unsigned char*>(bytes);
    return ReadSampleHeader(base,begin,begin+count,*format,*attributes,*description,isGeneric);
}
}

#include <cstring>

namespace
{
float PcmByteValues[256];

int MasterVoiceIndex(int voice)
{
    const short master=SndRuntime::Channels()[voice].masterchan;
    return master==-1 ? voice : master;
}

int SourceChannelIndex(int voice)
{
    const short master=SndRuntime::Channels()[voice].masterchan;
    if (master!=-1)
        for (int channel=1;channel<6;++channel)
            if (SndRuntime::Channels()[master].voices[channel]==voice)
                return channel;
    return 0;
}

int FindPacketForVoice(int voice)
{
    for (int packet=0;packet<SndRuntime::Options().set.maxstreams;++packet)
    {
        SNDPACKETCHAN* channel=sndpps.ppc[packet];
        if (channel && SndRuntime::GetVoiceIndex(channel->shandle)==voice)
            return packet;
    }
    return -1;
}

float ReadPcmShort(const unsigned char* source,int index)
{
    std::int16_t sample;
    std::memcpy(&sample,source+index*2,sizeof(sample));
    return static_cast<float>(sample);
}

void ConvertPcmShorts(int count,const unsigned char* source,float* output)
{
    while ((count&7)!=0)
    {
        --count;
        output[count]=ReadPcmShort(source,count);
    }
    while (count>0)
    {
        const int base=count-8;
        float samples[8];
        for (int i=0;i<8;++i) samples[i]=ReadPcmShort(source,base+i);
        output[base]=samples[0];
        for (int i=6;i>=1;--i) output[base+i]=samples[i];
        output[base+7]=samples[7];
        count-=8;
    }
}

void ConvertPcmBytes(int count,const unsigned char* source,float* output)
{
    while ((count&3)!=0)
    {
        --count;
        output[count]=PcmByteValues[source[count]];
    }
    while (count>0)
    {
        const int base=count-4;
        const unsigned char first=source[base];
        const unsigned char second=source[base+1];
        const unsigned char third=source[base+2];
        const unsigned char fourth=source[base+3];
        output[base]=PcmByteValues[first];
        output[base+1]=PcmByteValues[second];
        output[base+2]=PcmByteValues[third];
        output[base+3]=PcmByteValues[fourth];
        count-=4;
    }
}

void ConvertPcmSamples(int count,const unsigned char* samples,unsigned int frame,
    bool bits16,float* output)
{
    if (bits16) ConvertPcmShorts(count,samples+frame*2u,output);
    else ConvertPcmBytes(count,samples+frame,output);
}
}

void SndRuntime::InitializePcmByteLookup()
{
    for (int sample=-128;sample<=127;++sample)
        PcmByteValues[static_cast<unsigned char>(sample)]=static_cast<float>(sample)*256.0f;
}

int SFILTER_unpackfgetframe(void* memory)
{
    return static_cast<int>(static_cast<UNPACKFSTATE*>(memory)->curframe);
}

int SFILTER_unpacklfgetframe(void* memory)
{
    return static_cast<int>(static_cast<UNPACKLFSTATE*>(memory)->curframe);
}

int SFILTER_unpackf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKFSTATE& state=*static_cast<UNPACKFSTATE*>(memory);
    const unsigned int current=state.curframe;
    if (current>=state.totalframes) return -1;
    state.curframe=current+static_cast<unsigned int>(frames);
    float* output=static_cast<float*>(destination);
    if (state.curframe<state.totalframes)
        ConvertPcmSamples(frames,state.psample,current,state.bits16!=0,output);
    else
    {
        const unsigned int available=state.totalframes-current;
        ConvertPcmSamples(static_cast<int>(available),state.psample,current,state.bits16!=0,output);
        SndRuntime::ClearMemory(output+available,(frames-static_cast<int>(available))*4);
    }
    return 1;
}

int SFILTER_unpacklf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKLFSTATE& state=*static_cast<UNPACKLFSTATE*>(memory);
    float* output=static_cast<float*>(destination);
    while (frames>0)
    {
        int chunk=static_cast<int>(state.sustainend-state.curframe+1u);
        if (frames<chunk) chunk=frames;
        ConvertPcmSamples(chunk,state.psample,state.curframe,state.bits16!=0,output);
        state.curframe+=static_cast<unsigned int>(chunk);
        frames-=chunk;
        output+=chunk;
        if (state.curframe>state.sustainend) state.curframe=state.sustainstart;
    }
    return 1;
}

int SFILTER_unpackpf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKPFSTATE& state=*static_cast<UNPACKPFSTATE*>(memory);
    float* output=static_cast<float*>(destination);
    if (state.prevframesunpacked)
    {
        SndRuntime::NotifyPacketConsumed(state.packetinstancehandle,state.samplechan,
            static_cast<int>(state.prevframesunpacked));
        state.prevframesunpacked=0;
    }
    while (frames>0)
    {
        if (state.curframe>=state.totalframes)
        {
            int packetFrames;
            int continuation;
            state.psample=static_cast<const unsigned char*>(SndRuntime::NextPacketSamples(
                state.packetinstancehandle,state.samplechan,&packetFrames,&continuation));
            if (!state.psample)
            {
                if (state.prevframesunpacked) SndRuntime::ClearMemory(output,frames*4);
                break;
            }
            if (reinterpret_cast<std::uintptr_t>(state.psample)==~std::uintptr_t(0)) return -1;
            state.totalframes=packetFrames;
            state.curframe=0;
        }
        int chunk=state.totalframes-state.curframe;
        if (frames<chunk) chunk=frames;
        ConvertPcmSamples(chunk,state.psample,static_cast<unsigned int>(state.curframe),state.bits16!=0,output);
        state.curframe+=chunk;
        frames-=chunk;
        state.prevframesunpacked+=static_cast<unsigned int>(chunk);
        output+=chunk;
    }
    return static_cast<int>(state.prevframesunpacked);
}

void SFILTER_unpackfinit(void* memory,UNPACKINITPARAMS* parameters)
{
    UNPACKFSTATE& state=*static_cast<UNPACKFSTATE*>(memory);
    state.sfn.filterfn=SFILTER_unpackf;
    state.psample=static_cast<const unsigned char*>(parameters->psample);
    state.curframe=0;
    state.totalframes=static_cast<unsigned int>(parameters->totalframes);
    state.bits16=parameters->bits16;
    parameters->unpackgetframe=SFILTER_unpackfgetframe;
    state.sfn.restorefn=0;
}

void SFILTER_unpacklfinit(void* memory,UNPACKINITPARAMS* parameters)
{
    UNPACKLFSTATE& state=*static_cast<UNPACKLFSTATE*>(memory);
    state.sfn.filterfn=SFILTER_unpacklf;
    state.psample=static_cast<const unsigned char*>(parameters->psample);
    state.curframe=0;
    state.sustainstart=static_cast<unsigned int>(parameters->sustainstart);
    state.sustainend=static_cast<unsigned int>(parameters->sustainend);
    state.bits16=parameters->bits16;
    parameters->unpackgetframe=SFILTER_unpacklfgetframe;
}

void SFILTER_unpackpfinit(void* memory,UNPACKINITPARAMS* parameters)
{
    UNPACKPFSTATE& state=*static_cast<UNPACKPFSTATE*>(memory);
    state.sfn.filterfn=SFILTER_unpackpf;
    state.packetinstancehandle=FindPacketForVoice(MasterVoiceIndex(parameters->voice));
    state.samplechan=static_cast<unsigned char>(SourceChannelIndex(parameters->voice));
    state.totalframes=-1;
    state.psample=0;
    state.curframe=0;
    state.bits16=static_cast<unsigned char>(parameters->bits16);
    state.prevframesunpacked=0;
}

int SFILTER_ft16(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    FT16STATE& state=*static_cast<FT16STATE*>(memory);
    if (state.sfn.pfnnext)
    {
        SFILTERNODE* next=state.sfn.pfnnext;
        const int result=next->filterfn(next,frames,destination,source,state.sfn.requester);
        if (result<=0) return result;
    }
    float* samples=static_cast<float*>(source);
    short* output=static_cast<short*>(destination);
    for (int i=0;i<frames;++i)
    {
        samples[i]+=12582912.0f;
        unsigned int bits;
        std::memcpy(&bits,&samples[i],sizeof(bits));
        bits&=SOUND_FT16_SAMPLE_MASK;
        if (bits>SOUND_PCM16_POSITIVE_LIMIT && bits<SOUND_FT16_NEGATIVE_LIMIT) bits=bits<SOUND_FT16_SIGN_BIT ? SOUND_PCM16_POSITIVE_LIMIT : SOUND_PCM16_NEGATIVE_LIMIT_BITS;
        const unsigned short word=static_cast<unsigned short>(bits);
        std::memcpy(output+i,&word,sizeof(word));
    }
    return frames;
}
void SFILTER_ft16init(FT16STATE* state)
{
    state->sfn.restorefn=0;
    state->sfn.filterfn=SFILTER_ft16;
}
int SFILTER_createLPFRC(LPFRCSTATE* state)
{
    state->lpf.accumulator=0.0f;
    state->sfn.pfnnext=0;state->sfn.pfnnext2=0;
    state->sfn.pfnprev1=0;state->sfn.pfnprev2=0;
    state->sfn.clean=0;state->sfn.restorefn=0;
    state->sfn.filterfn=SFILTER_lpfRC;
    return 0;
}
void SFILTER_modifyLPFRC(LPFRCSTATE* state,int* parameters)
{
    const double ratio=2.0*parameters[0]/parameters[1];
    state->lpf.inverse=static_cast<float>(ratio);
    state->lpf.leakage=static_cast<float>(1.0-ratio);
    state->lpf.inverse=static_cast<float>(parameters[2]*static_cast<double>(state->lpf.inverse)*0.00390625f);
    state->lpf.leakage=static_cast<float>(parameters[2]*static_cast<double>(state->lpf.leakage)*0.00390625f);
}
int SFILTER_lpfRC(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    LPFRCSTATE& state=*static_cast<LPFRCSTATE*>(memory);
    if (state.sfn.pfnnext)
    {
        SFILTERNODE* next=state.sfn.pfnnext;
        const int result=next->filterfn(next,frames,destination,source,state.sfn.requester);
        if (result<=0) return result;
    }
    const float* input=static_cast<const float*>(source);
    float* output=static_cast<float*>(destination);
    double accumulator=state.lpf.accumulator;
    for (int i=0;i<frames;++i)
    {
        accumulator=accumulator*state.lpf.leakage+state.lpf.inverse*static_cast<double>(input[i]);
        output[i]=static_cast<float>(accumulator);
    }
    state.lpf.accumulator=static_cast<float>(accumulator);
    return frames;
}
namespace SndRuntime {
SFILTERNODE* CreateUnpackFilter(int representation,int mode,UNPACKINITPARAMS& parameters)
{
    if (representation!=8 && representation!=9) return CreateCompressedUnpackFilter(representation,mode,parameters);
    if (mode==2)
    {
        void* memory=SNDMEMI_allocz(52);
        if (!memory) throw std::bad_alloc();
        UNPACKPFSTATE* state=new(memory) UNPACKPFSTATE();
        SFILTER_unpackpfinit(state,&parameters);
        return &state->sfn;
    }
    if (mode==1)
    {
        void* memory=SNDMEMI_allocz(48);
        if (!memory) throw std::bad_alloc();
        UNPACKLFSTATE* state=new(memory) UNPACKLFSTATE();
        SFILTER_unpacklfinit(state,&parameters);
        return &state->sfn;
    }
    void* memory=SNDMEMI_allocz(44);
    if (!memory) throw std::bad_alloc();
    UNPACKFSTATE* state=new(memory) UNPACKFSTATE();
    SFILTER_unpackfinit(state,&parameters);
    return &state->sfn;
}
}

namespace {
void AdvanceResamplePosition(unsigned int& index,unsigned int& fraction,unsigned int whole,unsigned int fractional)
{
    const unsigned __int64 sum=static_cast<unsigned __int64>(fraction)+fractional;
    fraction=static_cast<unsigned int>(sum);
    index+=whole+static_cast<unsigned int>(sum>>32);
}
void ResampleLinear(int frames,const float* input,float* output,unsigned int* index,unsigned int* fraction,
    unsigned int whole,unsigned int fractional)
{
    unsigned int position=*index,phase=*fraction;
    for (int i=0;i<frames;++i)
    {
        const double t=static_cast<double>(phase)*0.00000000023283064365386962890625;
        output[i]=static_cast<float>((static_cast<double>(input[position+1])-input[position])*t+input[position]);
        AdvanceResamplePosition(position,phase,whole,fractional);
    }
    *index=position;*fraction=phase;
}
void ResampleCubic(int frames,const float* input,float* output,unsigned int* index,unsigned int* fraction,
    unsigned int whole,unsigned int fractional)
{
    unsigned int position=*index,phase=*fraction;
    for (int i=0;i<frames;++i)
    {
        const float* sample=input+position;
        const double t=static_cast<double>(phase)*0.00000000023283064365386962890625;
        const double squared=t*t;
        const double cubic=squared*t;
        const double a=sample[-1],b=sample[0],c=sample[1],d=sample[2];
        output[i]=static_cast<float>((-a+3.0*b-3.0*c+d)*0.5*cubic+
            (a-2.5*b+2.0*c-0.5*d)*squared+(c-a)*0.5*t+b);
        AdvanceResamplePosition(position,phase,whole,fractional);
    }
    *index=position;*fraction=phase;
}
}
void SFILTER_rsfsetpitch(RSFSTATE* state,int pitch)
{
    state->incr16_16=static_cast<unsigned int>(pitch);
}
void SFILTER_rsfinit(RSFSTATE* state,int cpu,int cubic)
{
    state->sfn.filterfn=SFILTER_rsf;
    state->sfn.restorefn=0;
    state->acc16_16=0;
    state->firstdone=0;
    state->centersample=cubic ? 1 : 0;
    state->resample=cubic ? ResampleCubic : ResampleLinear;
    for (int i=0;i<4;++i) state->history[i]=0.0f;
}
int SFILTER_rsf(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    RSFSTATE& state=*static_cast<RSFSTATE*>(memory);
    if (frames<=0) return 0;
    SFILTERNODE* next=state.sfn.pfnnext;
    if (!next) return -1;
    float* input=static_cast<float*>(source);
    float* output=static_cast<float*>(destination);
    int result=frames;
    if (state.incr16_16==65536u)
    {
        float* target=output;
        int requested=frames;
        if (!state.firstdone) requested+=4-state.centersample;
        else
            for (int i=state.centersample;i<4;++i) *target++=state.history[i];
        if (next) result=next->filterfn(next,requested,input,target,state.sfn.requester);
        if (result>0)
        {
            const float* history=state.firstdone ? target+frames-4 : target+frames-state.centersample;
            state.firstdone=1;
            for (int i=0;i<4;++i) state.history[i]=history[i];
            return frames;
        }
    }
    else
    {
        int requested=static_cast<int>((state.incr16_16*static_cast<unsigned int>(frames)+state.acc16_16)>>16);
        float* target=input;
        if (!state.firstdone)
        {
            requested+=4-state.centersample;
            for (int i=0;i<state.centersample;++i) *target++=0.0f;
        }
        else for (int i=0;i<4;++i) *target++=state.history[i];
        if (requested>0 && next) result=next->filterfn(next,requested,output,target,state.sfn.requester);
        if (result>0)
        {
            const float* samples=state.firstdone ? target+state.centersample-4 : target;
            state.firstdone=1;
            unsigned int index=0,fraction=state.acc16_16<<16;
            state.resample(frames,samples,output,&index,&fraction,state.incr16_16>>16,state.incr16_16<<16);
            state.acc16_16=(index<<16)|(fraction>>16);
            const float* history=samples+static_cast<std::ptrdiff_t>(index)-state.centersample;
            for (int i=0;i<4;++i) state.history[i]=history[i];
            state.acc16_16&=SOUND_RESAMPLE_FRACTION_MASK;
            return frames;
        }
    }
    state.firstdone=1;
    for (int i=0;i<4;++i) state.history[i]=0.0f;
    return result;
}
namespace SndRuntime {
SFILTERNODE* CreateResampleFilter(unsigned int cpu,bool cubic)
{
    void* memory=SNDMEMI_allocz(60);
    if (!memory) throw std::bad_alloc();
    RSFSTATE* state=new(memory) RSFSTATE();
    SFILTER_rsfinit(state,static_cast<int>(cpu),cubic ? 1 : 0);
    return &state->sfn;
}
void SetResamplePitch(SFILTERNODE* filter,int pitch)
{
    SFILTER_rsfsetpitch(reinterpret_cast<RSFSTATE*>(filter),pitch);
}
}

namespace {
void InitializeFirHistory(SNDFIRSTATE& filter)
{
    for (int i=0;i<8;++i) filter.history[i]=0.0f;
}
void ConfigureHighpassCoefficients(SNDFIRSTATE& filter)
{
    if (filter.cutLow>0.800000011920929f) filter.cutLow=0.800000011920929f;
    filter.coef[4]=filter.cutLow;
    for (int step=1;step<=4;++step)
    {
        const float phase=step*3.1415927410125732f;
        const float angle=phase*filter.cutLow;
        filter.coef[4-step]=static_cast<float>(SndRuntime::AudioSine(angle)/phase);
    }
    float sum=0.0f;
    for (int i=0;i<5;++i)
    {
        const float phase=i*0.7853981852531433f;
        const double window=0.5400000214576721f-SndRuntime::AudioCosine(phase)*0.46000000834465027f;
        filter.coef[i]=static_cast<float>(-window*filter.coef[i]);
        sum=(i&1) ? sum-filter.coef[i] : sum+filter.coef[i];
    }
    filter.coef[4]+=1.0f;
    sum+=1.0f;
    const double normalization=1.0/std::fabs(2.0*sum-filter.coef[4]);
    for (int i=0;i<5;++i) filter.coef[i]=static_cast<float>(filter.coef[i]*normalization);
}
void ApplyFir(SNDFIRSTATE& filter,int frames,const float* input,float* output)
{
    for (int frame=0;frame<frames;++frame)
    {
        const double first=(static_cast<double>(filter.history[7])+input[frame])*filter.coef[0];
        const double second=(static_cast<double>(filter.history[2])+filter.history[4])*filter.coef[3];
        const double third=(static_cast<double>(filter.history[5])+filter.history[1])*filter.coef[2];
        const double fourth=(static_cast<double>(filter.history[0])+filter.history[6])*filter.coef[1];
        output[frame]=static_cast<float>(first+second+third+fourth+static_cast<double>(filter.history[3])*filter.coef[4]);
        for (int i=7;i>0;--i) filter.history[i]=filter.history[i-1];
        filter.history[0]=input[frame];
    }
}
}
int SFILTER_hpfFIR8(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    HPFSTATE& state=*static_cast<HPFSTATE*>(memory);
    if (state.sfn.pfnnext)
    {
        SFILTERNODE* next=state.sfn.pfnnext;
        frames=next->filterfn(next,frames,destination,source,state.sfn.requester);
        if (frames<=0) return frames;
    }
    ApplyFir(state.fir,frames,static_cast<const float*>(source),static_cast<float*>(destination));
    return frames;
}
int SFILTER_createHPFFIR8(HPFSTATE* state)
{
    state->sfn.pfnnext=0;state->sfn.pfnnext2=0;
    state->sfn.pfnprev1=0;state->sfn.pfnprev2=0;
    state->sfn.clean=0;state->sfn.restorefn=0;
    state->sfn.filterfn=SFILTER_hpfFIR8;
    InitializeFirHistory(state->fir);
    return 0;
}
void SFILTER_modifyHPFFIR8(HPFSTATE* state,int* parameters)
{
    state->fir.cutLow=static_cast<float>(static_cast<double>(parameters[0]>>7)/(parameters[1]>>8));
    ConfigureHighpassCoefficients(state->fir);
}
namespace SndRuntime {
SFILTERNODE* CreateHighpassFilter()
{
    void* memory=SNDMEMI_allocz(88);
    if (!memory) throw std::bad_alloc();
    HPFSTATE* state=new(memory) HPFSTATE();
    SFILTER_createHPFFIR8(state);
    return &state->sfn;
}
void SetHighpassParameters(SFILTERNODE* filter,int* parameters)
{
    SFILTER_modifyHPFFIR8(reinterpret_cast<HPFSTATE*>(filter),parameters);
}
}

namespace {
int ChooseStretchOffset(int window,float ratio,unsigned char*& sideband,float& error)
{
    const int distance=window/2+*sideband;
    if (distance>window) throw std::invalid_argument("Invalid time stretch window");
    const float target=static_cast<float>(window*static_cast<double>(ratio));
    const double unchanged=static_cast<double>(window)+error-target;
    if (ratio<1.0f)
    {
        const float dropped=static_cast<float>((2*window-distance)+static_cast<double>(error)-2.0*target);
        if (std::fabs(unchanged)<std::fabs(static_cast<double>(dropped)))
        { ++sideband;error=static_cast<float>(unchanged);return 0; }
        sideband+=2;error=dropped;return -distance;
    }
    const double originalError=static_cast<double>(window)+error-window*static_cast<double>(ratio);
    const float repeated=static_cast<float>((window+distance)+static_cast<double>(error)-target);
    ++sideband;
    if (std::fabs(originalError)<std::fabs(static_cast<double>(repeated)))
    { error=static_cast<float>(originalError);return 0; }
    error=repeated;return distance;
}
void BlendStretchWindow(const float* first,const float* second,float* output,int window,int offset)
{
    const int distance=offset>0 ? offset : -offset;
    if (distance>window || window<=0) throw std::invalid_argument("Invalid time stretch window");
    double gain=offset>0 ? 1.0 : 0.0;
    const double step=(offset>0 ? -1.0 : 1.0)/window;
    int destination=0;
    for (int i=distance;i<window;++i)
    {
        output[destination]=static_cast<float>((1.0-gain)*first[destination]+gain*first[i]);
        ++destination;gain+=step;
    }
    for (int i=0;i<distance;++i)
    {
        output[destination]=static_cast<float>((1.0-gain)*first[destination]+gain*second[i]);
        ++destination;gain+=step;
    }
}
void PrepareStretchWindow(TIMESTRETCHSTATE& state,int offset,const float*& source)
{
    const int window=state.windowsize;
    const float* first;
    const float* second=source;
    if (state.inputsamples>0) first=state.input;
    else { first=source;second=source+window; }
    if (!offset)
    {
        SndRuntime::CopyBytes(state.output,first,window*4);
        state.framesleft-=window;
        state.outputsamples=window;
        source=second;
    }
    else if (offset>0)
    {
        SndRuntime::CopyBytes(state.output,first,offset*4);
        BlendStretchWindow(first,second,state.output+offset,window,offset);
        state.framesleft-=window;
        state.outputsamples=window+offset;
        source=second;
    }
    else
    {
        BlendStretchWindow(first,second,state.output,window,offset);
        SndRuntime::CopyBytes(state.output+window,second-offset,(window+offset)*4);
        state.framesleft-=window*2;
        state.outputsamples=window*2+offset;
        source=second+window;
    }
    state.inputsamples=0;state.outputstart=0;
}
int CopyStretchOutput(TIMESTRETCHSTATE& state,int& frames,float*& output)
{
    const int count=std::min(frames,state.outputsamples);
    SndRuntime::CopyBytes(output,state.output+state.outputstart,count*4);
    state.outputstart+=count;state.outputsamples-=count;
    frames-=count;output+=count;
    return count;
}
int RequiredStretchInput(const TIMESTRETCHSTATE& state,int frames)
{
    int desired=frames-state.outputsamples;
    if (desired<=0) return 0;
    unsigned char* sideband=state.psideband;
    float error=state.sampleerror;
    int available=state.framesleft;
    int required=0,offset=0;
    const int window=state.windowsize;
    while (desired>0 && available>=window)
    {
        offset=available<window*2 ? 0 : ChooseStretchOffset(window,state.stretchratio,sideband,error);
        const int consumed=offset<0 ? window*2 : window;
        required+=consumed;available-=consumed;
        const int produced=consumed+offset;
        desired=desired>produced ? desired-produced : 0;
    }
    if (offset>0) required+=window;
    if (desired>0) required+=std::min(desired,available);
    return required>state.inputsamples ? required-state.inputsamples : 0;
}
int ProduceStretchedSamples(TIMESTRETCHSTATE& state,int frames,const float* input,float* output)
{
    int produced=CopyStretchOutput(state,frames,output);
    if (!frames) return produced;
    int offset=0;
    const int window=state.windowsize;
    while (frames>0 && state.framesleft>=window)
    {
        offset=state.framesleft<window*2 ? 0 : ChooseStretchOffset(window,state.stretchratio,state.psideband,state.sampleerror);
        PrepareStretchWindow(state,offset,input);
        produced+=CopyStretchOutput(state,frames,output);
    }
    if (offset>0)
    {
        SndRuntime::CopyBytes(state.input,input,window*4);
        state.inputsamples=window;
        input+=window;
    }
    if (frames>0)
    {
        const int count=std::min(frames,state.framesleft);
        SndRuntime::CopyBytes(output,input,count*4);
        state.framesleft-=count;
        produced+=count;
    }
    return produced;
}
void GrowStretchInput(TIMESTRETCHSTATE& state,int required)
{
    if (required<=state.srcBufSize) return;
    const int previous=state.srcBufSize;
    int capacity=previous ? previous : required;
    while (capacity<required) capacity*=2;
    void* memory=SNDMEMI_allocz(capacity*4);
    if (!memory) throw std::bad_alloc();
    float* samples=new(memory) float[capacity];
    if (state.plocalsrc)
    {
        SndRuntime::CopyBytes(samples,state.plocalsrc,previous*4);
        SNDMEMI_free(state.plocalsrc);
    }
    state.plocalsrc=samples;state.srcBufSize=capacity;
}
}
void SFILTER_timestretchsetratio(TIMESTRETCHSTATE* state,int ratio)
{
    state->stretchratio=ratio*0.000244140625f;
}
int SFILTER_timestretch(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    TIMESTRETCHSTATE& state=*static_cast<TIMESTRETCHSTATE*>(memory);
    SFILTERNODE* next=state.sfn.pfnnext;
    if (!next) return -1;
    if (!state.framesleft) return next->filterfn(next,200,destination,source,state.sfn.requester);
    const int required=RequiredStretchInput(state,frames);
    if (state.packetinstancehandle>=0 && required>SndRuntime::PacketBufferedFrames(state.packetinstancehandle)) return 0;
    float* input=static_cast<float*>(source);
    if (required>0)
    {
        if (required*4>state.staticPingPongBufSize)
        {
            GrowStretchInput(state,(required&~63)+64);
            input=state.plocalsrc;
        }
        const int result=next->filterfn(next,required,destination,input,state.sfn.requester);
        if (result<=0) return result;
    }
    const int produced=ProduceStretchedSamples(state,frames,input,static_cast<float*>(destination));
    if (produced<frames) SndRuntime::ClearMemory(static_cast<float*>(destination)+produced,(frames-produced)*4);
    return frames;
}
void SFILTER_timestretchrestore(void* memory)
{
    TIMESTRETCHSTATE& state=*static_cast<TIMESTRETCHSTATE*>(memory);
    if (state.plocalsrc)
    { SNDMEMI_free(state.plocalsrc);state.plocalsrc=0;state.srcBufSize=0; }
}
int SFILTER_timestretchinit(TIMESTRETCHSTATE* state,unsigned char* data,int voice)
{
    state->sfn.filterfn=SFILTER_timestretch;
    state->sfn.restorefn=SFILTER_timestretchrestore;
    state->packetinstancehandle=voice<0 ? -1 : FindPacketForVoice(MasterVoiceIndex(voice));
    state->stretchratio=1.0f;state->sampleerror=0.0f;
    state->psideband=data+6;
    state->windowsize=data[1]*2;
    state->framesleft=static_cast<int>(ReadBigEndian(data+2,4));
    if (!state->windowsize && state->framesleft) throw std::invalid_argument("Invalid time stretch window");
    state->inputsamples=0;state->outputsamples=0;state->outputstart=0;
    state->plocalsrc=0;state->srcBufSize=0;state->staticPingPongBufSize=SOUND_PING_PONG_BUFFER_BYTES;
    return 0;
}
namespace SndRuntime {
SFILTERNODE* CreateTimeStretchFilter(void* data,int voice,unsigned char requester)
{
    void* memory=SNDMEMI_allocz(6196);
    if (!memory) throw std::bad_alloc();
    TIMESTRETCHSTATE* state=new(memory) TIMESTRETCHSTATE();
    state->sfn.requester=requester;
    SFILTER_timestretchinit(state,static_cast<unsigned char*>(data),voice);
    return &state->sfn;
}
void SetTimeStretchRatio(SFILTERNODE* filter,int ratio)
{
    SFILTER_timestretchsetratio(reinterpret_cast<TIMESTRETCHSTATE*>(filter),ratio);
}
}

namespace {
const unsigned int codecProcessorTypes=SndRuntime::DetectProcessorTypes();
int ReadXaSignedShort(const unsigned char* sample)
{
    const unsigned int value=(static_cast<unsigned int>(sample[0])<<8)|sample[1];
    return value<0x8000u ? static_cast<int>(value) : static_cast<int>(value)-65536;
}
void DecodeXaLiteralBlock(Snd::MXAPACKETF& packet)
{
    ++packet.psrc;
    packet.sample1=static_cast<float>(ReadXaSignedShort(packet.psrc));packet.psrc+=2;
    packet.sample2=static_cast<float>(ReadXaSignedShort(packet.psrc));packet.psrc+=2;
    for (int i=0;i<28;++i)
    {
        *packet.pdst++=static_cast<float>(ReadXaSignedShort(packet.psrc));
        packet.psrc+=2;
    }
}
template<bool SinglePrecision> void DecodeXaBlocks(Snd::MXAPACKETF* packet)
{
    static const float predictor1[4]={0.0f,0.9375f,1.796875f,1.53125f};
    static const float predictor2[4]={0.0f,0.0f,-0.8125f,-0.859375f};
    while (packet->numframes>0)
    {
        packet->numframes-=28;
        if (*packet->psrc==AUDIO_PATCH_TAG_XA_LITERAL_BLOCK) { DecodeXaLiteralBlock(*packet);continue; }
        const unsigned int header=*packet->psrc++;
        const unsigned int predictor=header>>4;
        if (predictor>=4) throw std::invalid_argument("Invalid XA predictor");
        const float coefficient1=predictor1[predictor],coefficient2=predictor2[predictor];
        const int exponent=12-static_cast<int>(header&15u);
        for (int i=0;i<14;++i)
        {
            const unsigned int packed=*packet->psrc++;
            for (int nibbleIndex=0;nibbleIndex<2;++nibbleIndex)
            {
                const unsigned int nibble=nibbleIndex ? packed&15u : packed>>4;
                const int signedNibble=nibble<8 ? static_cast<int>(nibble) : static_cast<int>(nibble)-16;
                const float delta=std::ldexp(static_cast<float>(signedNibble),exponent);
                float output;
                if (SinglePrecision)
                {
                    const __m128 feedback=_mm_mul_ss(_mm_set_ss(packet->sample1),_mm_set_ss(coefficient1));
                    const __m128 older=_mm_mul_ss(_mm_set_ss(packet->sample2),_mm_set_ss(coefficient2));
                    _mm_store_ss(&output,_mm_add_ss(_mm_add_ss(feedback,_mm_set_ss(delta)),older));
                }
                else output=static_cast<float>((static_cast<double>(packet->sample1)*coefficient1+delta)+static_cast<double>(packet->sample2)*coefficient2);
                *packet->pdst++=output;
                packet->sample2=packet->sample1;
                packet->sample1=output;
            }
        }
    }
}
Snd::CEAXABLKDecf* AllocateXaDecoder()
{
    void* memory=SNDMEMI_allocz(168);
    if (!memory) throw std::bad_alloc();
    return new(memory) Snd::CEAXABLKDecf;
}
void ReleaseXaDecoder(Snd::CEAXABLKDecf* decoder)
{
    if (decoder) { decoder->~CEAXABLKDecf();SNDMEMI_free(decoder); }
}
}
namespace Snd {
CEAXABLKDecf::CEAXABLKDecf()
    :decodexa((codecProcessorTypes&2u) ? static_cast<void (*)(MXAPACKETF*)>(&DecodeXaBlocks<true>)
                                  : static_cast<void (*)(MXAPACKETF*)>(&DecodeXaBlocks<false>)),xav(),xap()
{
}
int CEAXABLKDecf::Feed(void* samples,int sampleBytes,int frames)
{
    if (!samples || xav.numsamples) return -1;
    xav.numsamples=frames;xav.sampledatasize=sampleBytes;
    xap.psrc=static_cast<const unsigned char*>(samples);
    return 0;
}
int CEAXABLKDecf::Decode(float** output,int frames)
{
    if (frames<=0 || !xav.numsamples) return 0;
    xap.pdst=*output;
    int requested=std::min(frames,xav.numsamples),produced=0;
    if (xav.residual)
    {
        const int count=std::min(xav.residual,requested);
        for (int i=0;i<count;++i) *xap.pdst++=*xav.presidue++;
        xav.numsamples-=count;xav.residual-=count;
        requested-=count;produced=count;
    }
    const int whole=(requested/28)*28;
    xap.numframes=whole;
    requested-=whole;
    if (whole>0)
    {
        decodexa(&xap);xav.numsamples-=whole;produced+=whole;
    }
    if (requested>0)
    {
        float* destination=xap.pdst;
        float* block=xav.xablock+2;
        xap.pdst=block;xap.numframes=requested;
        decodexa(&xap);
        xav.numsamples-=requested;
        xav.presidue=xap.pdst+xap.numframes;
        xav.residual=-xap.numframes;
        xap.pdst=block;
        for (int i=0;i<requested;++i) destination[i]=block[i];
        produced+=requested;
    }
    if (xav.numsamples<=0) xav.residual=0;
    return produced;
}
XAFSTATE CEAXABLKDecf::GetState() const { const XAFSTATE state={xap.sample1,xap.sample2};return state; }
void CEAXABLKDecf::SetState(const XAFSTATE* state)
{
    xap.sample1=state->sample1;xap.sample2=state->sample2;
}
}
int SFILTER_unpackgetframexaf(void* memory) { return static_cast<UNPACKXAFSTATE*>(memory)->curframe; }
void SFILTER_unpackxafrestore(void* memory) { ReleaseXaDecoder(static_cast<UNPACKXAFSTATE*>(memory)->pDecoder); }
int SFILTER_unpackxaf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKXAFSTATE& state=*static_cast<UNPACKXAFSTATE*>(memory);
    if (state.curframe>=state.totalframes) return -1;
    float* output=static_cast<float*>(destination);
    const int count=state.pDecoder->Decode(&output,frames);
    state.curframe+=count;
    if (count<frames) SndRuntime::ClearMemory(output+count,(frames-count)*4);
    return frames;
}
void SFILTER_unpackxafinit(UNPACKXAFSTATE* state,UNPACKINITPARAMS* parameters)
{
    state->sfn.filterfn=SFILTER_unpackxaf;state->sfn.restorefn=SFILTER_unpackxafrestore;
    state->psample=static_cast<unsigned char*>(parameters->psample);
    state->totalframes=parameters->totalframes;state->curframe=0;
    state->pDecoder=AllocateXaDecoder();
    parameters->unpackgetframe=SFILTER_unpackgetframexaf;
    state->pDecoder->Feed(state->psample,state->totalframes*4,state->totalframes);
}
int SFILTER_unpackgetframexalf(void* memory) { return static_cast<UNPACKXALFSTATE*>(memory)->curframe; }
void SFILTER_unpackxalfrestore(void* memory) { ReleaseXaDecoder(static_cast<UNPACKXALFSTATE*>(memory)->pDecoder); }
int SFILTER_unpackxalf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKXALFSTATE& state=*static_cast<UNPACKXALFSTATE*>(memory);
    float* output=static_cast<float*>(destination);
    int produced=0;
    if (state.platformver<=1)
    {
        if (!state.feddatabeforess)
        {
            const int count=(state.sustainstart/28)*28;
            state.pDecoder->Feed(state.psample,count*4,count);
            state.feddatabeforess=1;
        }
        while (frames>0)
        {
            const int count=state.pDecoder->Decode(&output,frames);
            output+=count;produced+=count;state.curframe+=count;
            frames-=count;
            if (!frames) break;
            const int skip=state.sustainstart%28;
            const int first=state.sustainstart-skip;
            const int length=state.sustainend-state.sustainstart+skip+1;
            state.curframe=first;
            state.pDecoder->Feed(state.psample+(first/28)*15,length*4,length);
            if (!state.startblockmet)
            {
                const Snd::XAFSTATE saved=state.pDecoder->GetState();
                state.sustainstarts1=saved.sample1;state.sustainstarts2=saved.sample2;
                const int initial=state.pDecoder->Decode(&output,frames);
                output+=initial;produced+=initial;state.curframe+=initial;frames-=initial;
                state.startblockmet=1;
            }
            else
            {
                const Snd::XAFSTATE saved={state.sustainstarts1,state.sustainstarts2};
                state.pDecoder->SetState(&saved);
                float discarded[28];float* discard=discarded;
                state.curframe+=state.pDecoder->Decode(&discard,skip);
            }
        }
    }
    else
    {
        while (frames>0)
        {
            const int count=state.pDecoder->Decode(&output,frames);
            output+=count;produced+=count;state.curframe+=count;frames-=count;
            if (count<frames)
            {
                state.curframe=state.loopstart;
                const int length=state.loopend-state.loopstart+1;
                state.pDecoder->Feed(state.ploop,length*4,length);
            }
        }
    }
    return produced;
}
void SFILTER_unpackxalfinit(UNPACKXALFSTATE* state,UNPACKINITPARAMS* parameters)
{
    state->sfn.filterfn=SFILTER_unpackxalf;state->sfn.restorefn=SFILTER_unpackxalfrestore;
    state->curframe=0;state->ploop=parameters->ploopstart;state->platformver=parameters->platformver;
    state->loopstart=parameters->sustainstart;state->loopend=parameters->sustainend;
    state->pDecoder=AllocateXaDecoder();parameters->unpackgetframe=SFILTER_unpackgetframexalf;
    if (state->platformver<=1)
    {
        state->psample=static_cast<unsigned char*>(parameters->psample);state->totalframes=parameters->totalframes;
        state->startblockmet=0;state->feddatabeforess=0;
        state->sustainstart=parameters->sustainstart;state->sustainend=parameters->sustainend;
    }
    else state->pDecoder->Feed(parameters->psample,state->loopstart*4,state->loopstart);
}
void SFILTER_unpackxapfrestore(void* memory) { ReleaseXaDecoder(static_cast<UNPACKXAPFSTATE*>(memory)->pDecoder); }
int SFILTER_unpackxapf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKXAPFSTATE& state=*static_cast<UNPACKXAPFSTATE*>(memory);
    if (state.prevframesunpacked)
    {
        SndRuntime::NotifyPacketConsumed(state.packetinstancehandle,state.samplechan,state.prevframesunpacked);
        state.prevframesunpacked=0;
    }
    float* output=static_cast<float*>(destination);
    bool resetHistory=false;
    int produced=0;
    while (frames>0)
    {
        const int count=state.pDecoder->Decode(&output,frames);
        output+=count;state.curframe+=count;state.prevframesunpacked+=count;produced+=count;
        if (count>=frames) { frames-=count;continue; }
        frames-=count;
        int continuation=0;
        state.psample=static_cast<unsigned char*>(SndRuntime::NextPacketSamples(state.packetinstancehandle,state.samplechan,&state.totalframes,&continuation));
        if (!state.psample)
        {
            if (state.prevframesunpacked) SndRuntime::ClearMemory(output,frames*4);
            break;
        }
        if (reinterpret_cast<std::uintptr_t>(state.psample)==~std::uintptr_t(0)) return -1;
        if (state.platformver<=1) resetHistory=true;
        if (resetHistory)
        {
            short samples[2];std::memcpy(samples,state.psample,4);
            const Snd::XAFSTATE history={static_cast<float>(samples[0]),static_cast<float>(samples[1])};
            state.pDecoder->SetState(&history);state.psample+=4;
        }
        state.curframe=0;
        state.pDecoder->Feed(state.psample,state.totalframes*4,state.totalframes);
    }
    return produced;
}
void SFILTER_unpackxapfinit(UNPACKXAPFSTATE* state,UNPACKINITPARAMS* parameters)
{
    state->sfn.filterfn=SFILTER_unpackxapf;state->sfn.restorefn=SFILTER_unpackxapfrestore;
    state->packetinstancehandle=FindPacketForVoice(MasterVoiceIndex(parameters->voice));
    state->samplechan=static_cast<unsigned char>(SourceChannelIndex(parameters->voice));
    state->platformver=parameters->platformver;state->psample=0;
    state->totalframes=parameters->totalframes;state->curframe=0;state->prevframesunpacked=0;
    state->pDecoder=AllocateXaDecoder();
}
namespace SndRuntime {
SFILTERNODE* CreateCodaUnpackFilter(int representation,int mode,UNPACKINITPARAMS& parameters);
SFILTERNODE* CreateCompressedUnpackFilter(int representation,int mode,UNPACKINITPARAMS& parameters)
{
    if (representation!=10) return CreateCodaUnpackFilter(representation,mode,parameters);
    const int bytes=mode==2 ? 60 : (mode==1 ? 84 : 44);
    void* memory=SNDMEMI_allocz(bytes);
    if (!memory) throw std::bad_alloc();
    if (mode==2)
    {
        UNPACKXAPFSTATE* state=new(memory) UNPACKXAPFSTATE();
        SFILTER_unpackxapfinit(state,&parameters);return &state->sfn;
    }
    if (mode==1)
    {
        UNPACKXALFSTATE* state=new(memory) UNPACKXALFSTATE();
        SFILTER_unpackxalfinit(state,&parameters);return &state->sfn;
    }
    UNPACKXAFSTATE* state=new(memory) UNPACKXAFSTATE();
    SFILTER_unpackxafinit(state,&parameters);return &state->sfn;
}
}

namespace {
void ConfigureFirCoefficients(SNDFIRSTATE& filter,int type)
{
    if (type==3) { ConfigureHighpassCoefficients(filter);return; }
    if (type==4 && filter.cutLow>0.800000011920929f) filter.cutLow=0.800000011920929f;
    filter.coef[4]=type==4 ? filter.cutHigh-filter.cutLow : filter.cutHigh;
    for (int step=1;step<=4;++step)
    {
        const float phase=step*3.1415927410125732f;
        if (type==4)
        {
            const float sineAngle=static_cast<float>((static_cast<double>(filter.cutHigh)-filter.cutLow)*phase*0.5f);
            const float sine=static_cast<float>(SndRuntime::AudioSine(sineAngle)/phase);
            const float cosineAngle=static_cast<float>((static_cast<double>(filter.cutHigh)+filter.cutLow)*phase*0.5f);
            filter.coef[4-step]=static_cast<float>(2.0*SndRuntime::AudioCosine(cosineAngle)*sine);
        }
        else filter.coef[4-step]=static_cast<float>(SndRuntime::AudioSine(phase*filter.cutHigh)/phase);
    }
    float sum=0.0f;
    for (int i=0;i<5;++i)
    {
        const float phase=i*0.7853981852531433f;
        const double window=0.5400000214576721f-SndRuntime::AudioCosine(phase)*0.46000000834465027f;
        const double coefficient=window*filter.coef[i];
        filter.coef[i]=static_cast<float>(coefficient);
        sum=static_cast<float>(sum+coefficient);
    }
    const double normalization=1.0/std::fabs(2.0*sum-filter.coef[4]);
    for (int i=0;i<5;++i) filter.coef[i]=static_cast<float>(filter.coef[i]*normalization);
}
}
int SFILTER_lpfFIR8(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    LPFSTATE& state=*static_cast<LPFSTATE*>(memory);
    if (state.sfn.pfnnext)
    {
        SFILTERNODE* next=state.sfn.pfnnext;
        const int result=next->filterfn(next,frames,destination,source,state.sfn.requester);
        if (result<=0) return result;
    }
    ApplyFir(state.fir,frames,static_cast<float*>(source),static_cast<float*>(destination));
    return frames;
}
int SFILTER_createLPFFIR8(LPFSTATE* state)
{
    state->sfn=SFILTERNODE();state->sfn.filterfn=SFILTER_lpfFIR8;InitializeFirHistory(state->fir);return 0;
}
void SFILTER_modifyLPFFIR8(LPFSTATE* state,int* parameters)
{
    state->fir.cutHigh=static_cast<float>(2.0*(parameters[0]>>8)/(parameters[1]>>8));
    ConfigureFirCoefficients(state->fir,2);
}
int SFILTER_bpfFIR8(void* memory,int frames,void* source,void* destination,int filterFlags)
{
    BPFSTATE& state=*static_cast<BPFSTATE*>(memory);
    if (state.sfn.pfnnext)
    {
        SFILTERNODE* next=state.sfn.pfnnext;
        const int result=next->filterfn(next,frames,destination,source,state.sfn.requester);
        if (result<=0) return result;
    }
    ApplyFir(state.fir,frames,static_cast<float*>(source),static_cast<float*>(destination));return frames;
}
int SFILTER_createBPFFIR8(BPFSTATE* state)
{
    state->sfn=SFILTERNODE();state->sfn.filterfn=SFILTER_bpfFIR8;InitializeFirHistory(state->fir);return 0;
}
void SFILTER_modifyBPFFIR8(BPFSTATE* state,int* parameters)
{
    state->fir.cutLow=static_cast<float>(static_cast<double>(parameters[0]>>7)/(parameters[2]>>8));
    state->fir.cutHigh=static_cast<float>(static_cast<double>(parameters[1]>>7)/(parameters[2]>>8));
    ConfigureFirCoefficients(state->fir,4);
}

namespace {
const float MtReflectionValues[64]={
    0.0f,-0.9967759847640991f,-0.990327000617981f,-0.983879029750824f,-0.9774309992790222f,-0.970982015132904f,-0.9645339846611023f,-0.9580850005149841f,
    -0.9516370296478271f,-0.9307540059089661f,-0.9049599766731262f,-0.8791670203208923f,-0.8533729910850525f,-0.8275790214538574f,-0.8017860054969788f,-0.7759919762611389f,
    -0.7501980066299438f,-0.7244049906730652f,-0.6986110210418701f,-0.6706349849700928f,-0.619047999382019f,-0.5674600005149841f,-0.5158730149269104f,-0.4642859995365143f,
    -0.41269800066947937f,-0.36111098527908325f,-0.3095239996910095f,-0.2579370141029358f,-0.20634900033473969f,-0.15476199984550476f,-0.10317499935626984f,-0.051587000489234924f,
    0.0f,0.051587000489234924f,0.10317499935626984f,0.15476199984550476f,0.20634900033473969f,0.2579370141029358f,0.3095239996910095f,0.36111098527908325f,
    0.41269800066947937f,0.4642859995365143f,0.5158730149269104f,0.5674600005149841f,0.619047999382019f,0.6706349849700928f,0.6986110210418701f,0.7244049906730652f,
    0.7501980066299438f,0.7759919762611389f,0.8017860054969788f,0.8275790214538574f,0.8533729910850525f,0.8791670203208923f,0.9049599766731262f,0.9307540059089661f,
    0.9516370296478271f,0.9580850005149841f,0.9645339846611023f,0.970982015132904f,0.9774309992790222f,0.983879029750824f,0.990327000617981f,0.9967759847640991f
};
const unsigned char MtExcitationCodes[512]={
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,17,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,21,
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,18,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,25,
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,17,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,22,
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,18,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,0,
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,17,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,21,
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,18,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,26,
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,17,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,22,
    4,6,5,9,4,6,5,13,4,6,5,10,4,6,5,18,4,6,5,9,4,6,5,14,4,6,5,10,4,6,5,2,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,23,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,27,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,24,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,1,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,23,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,28,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,24,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,3,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,23,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,27,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,24,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,1,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,23,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,28,
    4,11,7,15,4,12,8,19,4,11,7,16,4,12,8,24,4,11,7,15,4,12,8,20,4,11,7,16,4,12,8,3
};
struct MtExcitationCode { int context,bits;float value; };
const MtExcitationCode MtCodeValues[29]={
    {1,8,0.0f},
    {1,7,0.0f},
    {0,8,0.0f},
    {0,7,0.0f},
    {0,2,0.0f},
    {0,2,-1.0f},
    {0,2,1.0f},
    {0,3,-1.0f},
    {0,3,1.0f},
    {1,4,-2.0f},
    {1,4,2.0f},
    {1,3,-2.0f},
    {1,3,2.0f},
    {1,5,-3.0f},
    {1,5,3.0f},
    {1,4,-3.0f},
    {1,4,3.0f},
    {1,6,-4.0f},
    {1,6,4.0f},
    {1,5,-4.0f},
    {1,5,4.0f},
    {1,7,-5.0f},
    {1,7,5.0f},
    {1,6,-5.0f},
    {1,6,5.0f},
    {1,8,-6.0f},
    {1,8,6.0f},
    {1,7,-6.0f},
    {1,7,6.0f}
};

unsigned int ReadMtBits(Snd::UTALKSTATE_CODA& state,int bits)
{
    const unsigned int result=state.shiftreg&((1u<<bits)-1u);
    state.shiftreg>>=bits;state.bitcount-=bits;
    if (state.bitcount<8)
    {
        state.shiftreg|=static_cast<unsigned int>(*state.dataptr++)<<state.bitcount;
        state.bitcount+=8;
    }
    return result;
}
void ReadMtExcitation(Snd::UTALKSTATE_CODA& state,bool voiced,float* samples,int stride)
{
    int position=0;
    if (!voiced)
    {
        while (position<108)
        {
            const unsigned int bits=state.shiftreg&3u;
            samples[position]=bits==1 ? -2.0f : bits==3 ? 2.0f : 0.0f;
            ReadMtBits(state,(bits==1 || bits==3) ? 2 : 1);
            position+=stride;
        }
        return;
    }
    int context=0;
    while (position<108)
    {
        const unsigned int symbol=MtExcitationCodes[context*256+(state.shiftreg&255u)];
        const MtExcitationCode& code=MtCodeValues[symbol];
        context=code.context;ReadMtBits(state,code.bits);
        if (symbol>3) { samples[position]=code.value;position+=stride; }
        else if (symbol>1)
        {
            int count=static_cast<int>(ReadMtBits(state,6))+7;
            if (count*stride+position>108) count=(108-position)/stride;
            while (count-->0) { samples[position]=0.0f;position+=stride; }
        }
        else
        {
            int value=7;
            if (ReadMtBits(state,1))
            {
                do { ++value; } while (ReadMtBits(state,1));
            }
            if (!ReadMtBits(state,1)) value=-value;
            samples[position]=static_cast<float>(value);position+=stride;
        }
    }
}
void ComputeMtPrediction(const Snd::UTALKSTATE_CODA& state,float* coefficients)
{
    float working[12],impulse[12];
    working[0]=1.0f;
    for (int i=1;i<12;++i) working[i]=state.coeff[i-1];
    for (int sample=0;sample<12;++sample)
    {
        double value=-static_cast<double>(working[11])*state.coeff[11];
        for (int i=10;i>=0;--i)
        {
            value-=static_cast<double>(working[i])*state.coeff[i];
            working[i+1]=static_cast<float>(value*state.coeff[i]+working[i]);
        }
        working[0]=static_cast<float>(value);impulse[sample]=static_cast<float>(value);
        for (int i=0;i<sample;++i) value-=static_cast<double>(coefficients[i])*impulse[sample-i-1];
        coefficients[sample]=static_cast<float>(value);
    }
}
void SynthesizeMtSamples(Snd::UTALKSTATE_CODA& state,int first,int blocks)
{
    float coefficients[12];ComputeMtPrediction(state,coefficients);
    float* samples=state.data+first;
    float* history=state.output;
    for (int block=0;block<blocks;++block,samples+=12)
    {
        history[11]=samples[0]=static_cast<float>(
            static_cast<double>(coefficients[8])*history[8]+
            static_cast<double>(coefficients[4])*history[4]+
            static_cast<double>(coefficients[0])*history[0]+
            static_cast<double>(coefficients[9])*history[9]+
            static_cast<double>(coefficients[5])*history[5]+
            static_cast<double>(coefficients[1])*history[1]+
            static_cast<double>(coefficients[11])*history[11]+
            static_cast<double>(coefficients[10])*history[10]+
            static_cast<double>(coefficients[6])*history[6]+
            static_cast<double>(coefficients[2])*history[2]+
            static_cast<double>(coefficients[7])*history[7]+
            static_cast<double>(coefficients[3])*history[3]+
            samples[0]);
        history[10]=samples[1]=static_cast<float>(
            static_cast<double>(coefficients[9])*history[8]+
            static_cast<double>(coefficients[5])*history[4]+
            static_cast<double>(coefficients[1])*history[0]+
            static_cast<double>(coefficients[10])*history[9]+
            static_cast<double>(coefficients[6])*history[5]+
            static_cast<double>(coefficients[2])*history[1]+
            static_cast<double>(coefficients[11])*history[10]+
            static_cast<double>(coefficients[7])*history[6]+
            static_cast<double>(coefficients[3])*history[2]+
            static_cast<double>(coefficients[0])*history[11]+
            static_cast<double>(coefficients[8])*history[7]+
            static_cast<double>(coefficients[4])*history[3]+
            samples[1]);
        history[9]=samples[2]=static_cast<float>(
            static_cast<double>(coefficients[10])*history[8]+
            static_cast<double>(coefficients[6])*history[4]+
            static_cast<double>(coefficients[2])*history[0]+
            static_cast<double>(coefficients[11])*history[9]+
            static_cast<double>(coefficients[7])*history[5]+
            static_cast<double>(coefficients[3])*history[1]+
            static_cast<double>(coefficients[8])*history[6]+
            static_cast<double>(coefficients[4])*history[2]+
            static_cast<double>(coefficients[1])*history[11]+
            static_cast<double>(coefficients[0])*history[10]+
            static_cast<double>(coefficients[9])*history[7]+
            static_cast<double>(coefficients[5])*history[3]+
            samples[2]);
        history[8]=samples[3]=static_cast<float>(
            static_cast<double>(coefficients[11])*history[8]+
            static_cast<double>(coefficients[7])*history[4]+
            static_cast<double>(coefficients[3])*history[0]+
            static_cast<double>(coefficients[8])*history[5]+
            static_cast<double>(coefficients[4])*history[1]+
            static_cast<double>(coefficients[0])*history[9]+
            static_cast<double>(coefficients[9])*history[6]+
            static_cast<double>(coefficients[5])*history[2]+
            static_cast<double>(coefficients[2])*history[11]+
            static_cast<double>(coefficients[1])*history[10]+
            static_cast<double>(coefficients[10])*history[7]+
            static_cast<double>(coefficients[6])*history[3]+
            samples[3]);
        history[7]=samples[4]=static_cast<float>(
            static_cast<double>(coefficients[8])*history[4]+
            static_cast<double>(coefficients[4])*history[0]+
            static_cast<double>(coefficients[0])*history[8]+
            static_cast<double>(coefficients[9])*history[5]+
            static_cast<double>(coefficients[5])*history[1]+
            static_cast<double>(coefficients[1])*history[9]+
            static_cast<double>(coefficients[10])*history[6]+
            static_cast<double>(coefficients[6])*history[2]+
            static_cast<double>(coefficients[3])*history[11]+
            static_cast<double>(coefficients[2])*history[10]+
            static_cast<double>(coefficients[11])*history[7]+
            static_cast<double>(coefficients[7])*history[3]+
            samples[4]);
        history[6]=samples[5]=static_cast<float>(
            static_cast<double>(coefficients[9])*history[4]+
            static_cast<double>(coefficients[5])*history[0]+
            static_cast<double>(coefficients[1])*history[8]+
            static_cast<double>(coefficients[10])*history[5]+
            static_cast<double>(coefficients[6])*history[1]+
            static_cast<double>(coefficients[2])*history[9]+
            static_cast<double>(coefficients[11])*history[6]+
            static_cast<double>(coefficients[7])*history[2]+
            static_cast<double>(coefficients[4])*history[11]+
            static_cast<double>(coefficients[3])*history[10]+
            static_cast<double>(coefficients[8])*history[3]+
            static_cast<double>(coefficients[0])*history[7]+
            samples[5]);
        history[5]=samples[6]=static_cast<float>(
            static_cast<double>(coefficients[10])*history[4]+
            static_cast<double>(coefficients[6])*history[0]+
            static_cast<double>(coefficients[2])*history[8]+
            static_cast<double>(coefficients[11])*history[5]+
            static_cast<double>(coefficients[7])*history[1]+
            static_cast<double>(coefficients[3])*history[9]+
            static_cast<double>(coefficients[8])*history[2]+
            static_cast<double>(coefficients[5])*history[11]+
            static_cast<double>(coefficients[4])*history[10]+
            static_cast<double>(coefficients[0])*history[6]+
            static_cast<double>(coefficients[9])*history[3]+
            static_cast<double>(coefficients[1])*history[7]+
            samples[6]);
        history[4]=samples[7]=static_cast<float>(
            static_cast<double>(coefficients[11])*history[4]+
            static_cast<double>(coefficients[7])*history[0]+
            static_cast<double>(coefficients[3])*history[8]+
            static_cast<double>(coefficients[8])*history[1]+
            static_cast<double>(coefficients[4])*history[9]+
            static_cast<double>(coefficients[0])*history[5]+
            static_cast<double>(coefficients[9])*history[2]+
            static_cast<double>(coefficients[6])*history[11]+
            static_cast<double>(coefficients[5])*history[10]+
            static_cast<double>(coefficients[1])*history[6]+
            static_cast<double>(coefficients[10])*history[3]+
            static_cast<double>(coefficients[2])*history[7]+
            samples[7]);
        history[3]=samples[8]=static_cast<float>(
            static_cast<double>(coefficients[8])*history[0]+
            static_cast<double>(coefficients[4])*history[8]+
            static_cast<double>(coefficients[0])*history[4]+
            static_cast<double>(coefficients[9])*history[1]+
            static_cast<double>(coefficients[5])*history[9]+
            static_cast<double>(coefficients[1])*history[5]+
            static_cast<double>(coefficients[10])*history[2]+
            static_cast<double>(coefficients[7])*history[11]+
            static_cast<double>(coefficients[6])*history[10]+
            static_cast<double>(coefficients[2])*history[6]+
            static_cast<double>(coefficients[11])*history[3]+
            static_cast<double>(coefficients[3])*history[7]+
            samples[8]);
        history[2]=samples[9]=static_cast<float>(
            static_cast<double>(coefficients[9])*history[0]+
            static_cast<double>(coefficients[5])*history[8]+
            static_cast<double>(coefficients[1])*history[4]+
            static_cast<double>(coefficients[10])*history[1]+
            static_cast<double>(coefficients[6])*history[9]+
            static_cast<double>(coefficients[2])*history[5]+
            static_cast<double>(coefficients[11])*history[2]+
            static_cast<double>(coefficients[8])*history[11]+
            static_cast<double>(coefficients[7])*history[10]+
            static_cast<double>(coefficients[3])*history[6]+
            static_cast<double>(coefficients[4])*history[7]+
            static_cast<double>(coefficients[0])*history[3]+
            samples[9]);
        history[1]=samples[10]=static_cast<float>(
            static_cast<double>(coefficients[10])*history[0]+
            static_cast<double>(coefficients[6])*history[8]+
            static_cast<double>(coefficients[2])*history[4]+
            static_cast<double>(coefficients[11])*history[1]+
            static_cast<double>(coefficients[7])*history[9]+
            static_cast<double>(coefficients[3])*history[5]+
            static_cast<double>(coefficients[9])*history[11]+
            static_cast<double>(coefficients[8])*history[10]+
            static_cast<double>(coefficients[4])*history[6]+
            static_cast<double>(coefficients[0])*history[2]+
            static_cast<double>(coefficients[5])*history[7]+
            static_cast<double>(coefficients[1])*history[3]+
            samples[10]);
        history[0]=samples[11]=static_cast<float>(
            static_cast<double>(coefficients[11])*history[0]+
            static_cast<double>(coefficients[7])*history[8]+
            static_cast<double>(coefficients[3])*history[4]+
            static_cast<double>(coefficients[8])*history[9]+
            static_cast<double>(coefficients[4])*history[5]+
            static_cast<double>(coefficients[0])*history[1]+
            static_cast<double>(coefficients[10])*history[11]+
            static_cast<double>(coefficients[9])*history[10]+
            static_cast<double>(coefficients[5])*history[6]+
            static_cast<double>(coefficients[1])*history[2]+
            static_cast<double>(coefficients[6])*history[7]+
            static_cast<double>(coefficients[2])*history[3]+
            samples[11]);
    }
}
float ReadMtPitchMemory(const Snd::UTALKSTATE_CODA& state,int index)
{
    if (index<0 || index>=756) throw std::invalid_argument("Invalid MT pitch history");
    return index<324 ? state.history[index] : state.data[index-324];
}
void DecodeMtFrame(Snd::UTALKSTATE_CODA& state)
{
    float delta[12];
    const unsigned int first=ReadMtBits(state,6);
    const bool voiced=static_cast<int>(first)<state.voicing_threshold;
    delta[0]=static_cast<float>((static_cast<double>(MtReflectionValues[first])-state.coeff[0])*0.25f);
    for (int i=1;i<4;++i) delta[i]=static_cast<float>((static_cast<double>(MtReflectionValues[ReadMtBits(state,6)])-state.coeff[i])*0.25f);
    for (int i=4;i<12;++i) delta[i]=static_cast<float>((static_cast<double>(MtReflectionValues[16+ReadMtBits(state,5)])-state.coeff[i])*0.25f);
    for (int subframe=0;subframe<4;++subframe)
    {
        const int pitch=216+subframe*108-static_cast<int>(ReadMtBits(state,8));
        const float historyGain=ReadMtBits(state,4)*0.06666667014360428f;
        float step=state.stepval[ReadMtBits(state,6)];
        float excitation[118];float* values=excitation+5;
        if (!state.mode) ReadMtExcitation(state,voiced,values,1);
        else
        {
            const int parity=ReadMtBits(state,1);
            const bool zeroOther=ReadMtBits(state,1)!=0;
            ReadMtExcitation(state,voiced,values+parity,2);
            if (zeroOther)
            {
                for (int i=1-parity;i<108;i+=2) values[i]=0.0f;
            }
            else
            {
                for (int i=0;i<5;++i) excitation[i]=excitation[113+i]=0.0f;
                for (int i=1-parity;i<108;i+=2)
                {
                    const double edge=(static_cast<double>(values[i-5])+values[i+5])*0.018032679334282875f;
                    const double middle=(static_cast<double>(values[i-3])+values[i+3])*0.1145915612578392f;
                    const double center=(static_cast<double>(values[i-1])+values[i+1])*0.5973859429359436f;
                    values[i]=static_cast<float>(edge-middle+center);
                }
                step*=0.5f;
            }
        }
        for (int i=0;i<108;++i)
            state.data[subframe*108+i]=static_cast<float>(static_cast<double>(step)*values[i]+static_cast<double>(historyGain)*ReadMtPitchMemory(state,pitch+i));
    }
    std::memmove(state.history,state.data+108,324*4);
    for (int pass=0;pass<4;++pass)
    {
        for (int i=0;i<12;++i) state.coeff[i]+=delta[i];
        SynthesizeMtSamples(state,pass*12,pass==3 ? 33 : 1);
    }
}
Snd::CMTBLKDecf* AllocateMtDecoder()
{
    void* memory=SNDMEMI_allocz(3432);if (!memory) throw std::bad_alloc();
    return new(memory) Snd::CMTBLKDecf;
}
void ReleaseMtDecoder(Snd::CMTBLKDecf* decoder)
{
    if (decoder) { decoder->~CMTBLKDecf();SNDMEMI_free(decoder); }
}
}
namespace Snd {
CMTBLKDecf::CMTBLKDecf():mutstate(),mbufframes(0),mpSrc(0),mpDst(0),mRawframes(0),mOffset(0),
    mRemainingSamples(0),mSampleDataSize(0),mdoWholeInit(0),mHasPCMData(0),mCodecVersion(1) {}
void CMTBLKDecf::initmut(const unsigned char* data,UTALKSTATE_CODA* state,int whole)
{
    state->dataptr=data+1;state->shiftreg=*data;state->bitcount=8;
    if (!whole) return;
    state->mode=ReadMtBits(*state,1);state->voicing_threshold=32-static_cast<int>(ReadMtBits(*state,4));
    state->stepval[0]=(ReadMtBits(*state,4)+1)*8.0f;
    const double multiplier=ReadMtBits(*state,6)*static_cast<double>(0.0010000000474974513f)+1.0399999618530273f;
    for (int i=1;i<64;++i) state->stepval[i]=static_cast<float>(state->stepval[i-1]*multiplier);
    for (int i=0;i<12;++i) state->coeff[i]=state->output[i]=0.0f;
    for (int i=0;i<324;++i) state->history[i]=0.0f;
}
int CMTBLKDecf::Feed(void* samples,int sampleBytes,int frames)
{
    if (!samples || mRemainingSamples) return -1;
    const unsigned char* data=static_cast<const unsigned char*>(samples);
    mbufframes=0;mRemainingSamples=frames;mSampleDataSize=sampleBytes;mpSrc=data;
    if (mCodecVersion==1) { mHasPCMData=*data==AUDIO_PATCH_TAG_XA_LITERAL_BLOCK;++data; }
    initmut(data,&mutstate,mdoWholeInit);return 0;
}
int CMTBLKDecf::Decode(float** output,int frames)
{
    if (!mRemainingSamples || frames<=0) return 0;
    mpDst=*output;
    const int requested=std::min(frames,mRemainingSamples);
    int remaining=requested;
    while (remaining>0)
    {
        const int count=std::min(remaining,static_cast<int>(mbufframes));
        std::memmove(mpDst,mutstate.data+432-mbufframes,count*4);
        remaining-=count;mbufframes-=count;mpDst+=count;
        if (!remaining) break;
        DecodeMtFrame(mutstate);mbufframes=432;
        if (mCodecVersion!=1) continue;
        mpSrc=mutstate.dataptr-1;
        if (mHasPCMData)
        {
            mOffset=static_cast<short>(ReadXaSignedShort(mpSrc));
            mRawframes=static_cast<short>(ReadXaSignedShort(mpSrc+2));
            const unsigned char* raw=mpSrc+4;
            if (mOffset<0 || mRawframes<0 || mOffset+mRawframes>432) throw std::invalid_argument("Invalid MT raw sample range");
            mpSrc=mpSrc+mRawframes*2+4;mutstate.dataptr=mpSrc+1;
            for (int i=0;i<mRawframes;++i) { mutstate.data[mOffset+i]=static_cast<float>(ReadXaSignedShort(raw));raw+=2; }
            mHasPCMData=0;
        }
        if (*mpSrc==AUDIO_PATCH_TAG_XA_LITERAL_BLOCK) mHasPCMData=1;
        mutstate.shiftreg=*mutstate.dataptr++;mutstate.bitcount=8;
    }
    mRemainingSamples-=requested;return requested;
}
MTFSTATE CMTBLKDecf::GetState() const { const MTFSTATE state={mutstate.shiftreg,mbufframes,mdoWholeInit};return state; }
void CMTBLKDecf::SetState(const MTFSTATE* state,int ignoreSamples)
{
    mutstate.shiftreg=state->shiftreg;mbufframes=state->bufframes;mdoWholeInit=state->doWholeInit;
}
void CMTBLKDecf::SetCodecVersion(int version) { mCodecVersion=version; }
}
int SFILTER_unpackgetframemtlf(void* memory) { return static_cast<UNPACKMTLFSTATE*>(memory)->curframe; }
void SFILTER_unpackmtlfrestore(void* memory) { ReleaseMtDecoder(static_cast<UNPACKMTLFSTATE*>(memory)->pDecoder); }
int SFILTER_unpackmtlf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKMTLFSTATE& state=*static_cast<UNPACKMTLFSTATE*>(memory);
    float* output=static_cast<float*>(destination);
    while (frames>0)
    {
        const int count=state.pDecoder->Decode(&output,frames);
        output+=count;state.curframe+=count;frames-=count;
        if (count<frames)
        {
            state.curframe=state.loopstart;
            const Snd::MTFSTATE reset={0,0,1};state.pDecoder->SetState(&reset,0);
            const int length=state.loopend-state.loopstart+1;state.pDecoder->Feed(state.ploop,length*4,length);
        }
    }
    return 1;
}
void SFILTER_unpackmtlfinit(UNPACKMTLFSTATE* state,UNPACKINITPARAMS* parameters)
{
    state->sfn.filterfn=SFILTER_unpackmtlf;state->sfn.restorefn=SFILTER_unpackmtlfrestore;
    state->curframe=0;state->ploop=parameters->ploopstart;state->loopstart=parameters->sustainstart;state->loopend=parameters->sustainend;
    state->pDecoder=AllocateMtDecoder();
    Snd::MTFSTATE initial=state->pDecoder->GetState();initial.doWholeInit=1;state->pDecoder->SetState(&initial,0);
    state->pDecoder->Feed(parameters->psample,state->loopstart*4,state->loopstart);
    parameters->unpackgetframe=SFILTER_unpackgetframemtlf;
}
int SFILTER_unpackgetframemtf(void* memory) { return static_cast<int>(static_cast<UNPACKMTFSTATE*>(memory)->curframe); }
void SFILTER_unpackmtfrestore(void* memory) { ReleaseMtDecoder(static_cast<UNPACKMTFSTATE*>(memory)->pDecoder); }
int SFILTER_unpackmtf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKMTFSTATE& state=*static_cast<UNPACKMTFSTATE*>(memory);
    if (state.curframe>=state.totalframes) return -1;
    float* output=static_cast<float*>(destination);
    const int count=state.pDecoder->Decode(&output,frames);state.curframe+=count;
    if (count<frames) SndRuntime::ClearMemory(output+count,(frames-count)*4);
    return 1;
}
void SFILTER_unpackmtfinit(UNPACKMTFSTATE* state,UNPACKINITPARAMS* parameters)
{
    state->sfn.filterfn=SFILTER_unpackmtf;state->sfn.restorefn=SFILTER_unpackmtfrestore;
    state->totalframes=parameters->totalframes;state->curframe=0;state->platformver=parameters->platformver;
    parameters->unpackgetframe=SFILTER_unpackgetframemtf;
    state->pDecoder=AllocateMtDecoder();
    Snd::MTFSTATE initial=state->pDecoder->GetState();initial.doWholeInit=1;state->pDecoder->SetState(&initial,0);
    state->pDecoder->SetCodecVersion(state->platformver>1 ? 1 : 0);
    state->pDecoder->Feed(parameters->psample,state->totalframes*4,state->totalframes);
}
void SFILTER_unpackmtpfrestore(void* memory) { ReleaseMtDecoder(static_cast<UNPACKMTPFSTATE*>(memory)->pDecoder); }
int SFILTER_unpackmtpf(void* memory,int frames,void* sourceSamples,void* destination,int filterFlags)
{
    UNPACKMTPFSTATE& state=*static_cast<UNPACKMTPFSTATE*>(memory);
    if (state.prevframesunpacked)
    {
        SndRuntime::NotifyPacketConsumed(state.packetinstancehandle,state.samplechan,state.prevframesunpacked);state.prevframesunpacked=0;
    }
    float* output=static_cast<float*>(destination);int produced=0;
    while (frames>0)
    {
        const int count=state.pDecoder->Decode(&output,frames);
        output+=count;state.curframe=static_cast<unsigned short>(state.curframe+count);
        state.prevframesunpacked+=count;produced+=count;
        if (count>=frames) { frames-=count;continue; }
        frames-=count;
        int continuation=0;
        state.psample=static_cast<unsigned char*>(SndRuntime::NextPacketSamples(state.packetinstancehandle,state.samplechan,&state.totalframes,&continuation));
        if (!state.psample)
        {
            if (state.prevframesunpacked) SndRuntime::ClearMemory(output,frames*4);
            state.totalframes=0;break;
        }
        if (reinterpret_cast<std::uintptr_t>(state.psample)==~std::uintptr_t(0)) return -1;
        state.curframe=0;
        Snd::MTFSTATE initial=state.pDecoder->GetState();initial.doWholeInit=continuation ? 0 : 1;
        if (state.platformver>1 && !continuation) initial.bufframes=0;
        state.pDecoder->SetState(&initial,0);state.pDecoder->SetCodecVersion(state.platformver>1 ? 1 : 0);
        state.pDecoder->Feed(state.psample+1,state.totalframes*4,state.totalframes);
    }
    return produced;
}
void SFILTER_unpackmtpfinit(UNPACKMTPFSTATE* state,UNPACKINITPARAMS* parameters)
{
    state->sfn.filterfn=SFILTER_unpackmtpf;state->sfn.restorefn=SFILTER_unpackmtpfrestore;
    state->packetinstancehandle=FindPacketForVoice(MasterVoiceIndex(parameters->voice));
    state->samplechan=static_cast<unsigned char>(SourceChannelIndex(parameters->voice));
    state->psample=0;state->curframe=0;state->platformver=parameters->platformver;
    state->totalframes=parameters->totalframes;state->prevframesunpacked=0;state->pDecoder=AllocateMtDecoder();
}
namespace SndRuntime {
SFILTERNODE* CreateCodaUnpackFilter(int representation,int mode,UNPACKINITPARAMS& parameters)
{
    if (representation!=4 && representation!=22) throw std::invalid_argument("Unsupported sample representation");
    void* memory=SNDMEMI_allocz(mode==2 ? 60 : mode==1 ? 48 : 44);
    if (!memory) throw std::bad_alloc();
    if (mode==2)
    {
        UNPACKMTPFSTATE* state=new(memory) UNPACKMTPFSTATE();SFILTER_unpackmtpfinit(state,&parameters);return &state->sfn;
    }
    if (mode==1)
    {
        UNPACKMTLFSTATE* state=new(memory) UNPACKMTLFSTATE();SFILTER_unpackmtlfinit(state,&parameters);return &state->sfn;
    }
    UNPACKMTFSTATE* state=new(memory) UNPACKMTFSTATE();SFILTER_unpackmtfinit(state,&parameters);return &state->sfn;
}
}
