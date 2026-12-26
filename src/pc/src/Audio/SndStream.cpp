#include "../../../indep/src/Identifiers/SoundFlags.hpp"
#include "../../../indep/src/Identifiers/Sound.hpp"
#include <VC71Round.h>
#include "SndRuntime.hpp"
#include <new>
#include <cmath>

SNDSTREAMSTATE sndss={};
namespace Snd {
signed char gVoiceIndexToChannelLut[6][6]={
    {0,-128,-128,-128,-128,-128},{1,2,-128,-128,-128,-128},
    {-128,-128,-128,-128,-128,-128},{1,2,3,4,-128,-128},
    {-128,-128,-128,-128,-128,-128},{1,0,2,3,4,5}
};
}

void SNDLINKI_init(SNDLINKLIST* list)
{
    list->phead=0;list->ptail=0;list->items=0;
}
void SNDLINKI_push(SNDLINKLIST* list,SNDLINKNODE* node)
{
    node->pprev=0;
    node->pnext=list->phead;
    if (list->phead) list->phead->pprev=node;
    else list->ptail=node;
    ++list->items;
    list->phead=node;
}
void SNDLINKI_pushtail(SNDLINKLIST* list,SNDLINKNODE* node)
{
    node->pnext=0;
    node->pprev=list->ptail;
    if (list->ptail) list->ptail->pnext=node;
    else list->phead=node;
    ++list->items;
    list->ptail=node;
}
SNDLINKNODE* SNDLINKI_pop(SNDLINKLIST* list)
{
    SNDLINKNODE* result=list->phead;
    if (result)
    {
        list->phead=result->pnext;
        if (list->phead) list->phead->pprev=0;
        else list->ptail=0;
        --list->items;
    }
    return result;
}
void SNDLINKI_remove(SNDLINKLIST* list,SNDLINKNODE* node)
{
    if (node==list->phead) list->phead=node->pnext;
    if (node==list->ptail) list->ptail=node->pprev;
    if (node->pprev) node->pprev->pnext=node->pnext;
    if (node->pnext) node->pnext->pprev=node->pprev;
    --list->items;
}

namespace {
const signed char voiceIndexByChannel[6][6]={
    {0,-128,-128,-128,-128,-128},{-128,0,1,-128,-128,-128},
    {-128,-128,-128,-128,-128,-128},{-128,0,1,2,3,-128},
    {-128,-128,-128,-128,-128,-128},{1,0,2,3,4,5}
};
inline SNDSTREAMCHANNEL* FindSourceOwner(const Snd::StreamSourceChannelState* source)
{
    return reinterpret_cast<SNDSTREAMCHANNEL*>(reinterpret_cast<unsigned char*>(const_cast<Snd::StreamSourceChannelState*>(source-source->sourceChannel))-offsetof(SNDSTREAMCHANNEL,sourceChannelState));
}
#pragma optimize("s",on)
static __declspec(noinline) void CancelSourceFade(Snd::StreamSourceChannelState& source,float level)
{
    source.vol=level;
    if (source.fader.incrementPerUpdate!=0.0f)
    {
        SndRuntime::variableTimerClients.Remove(&source.fader.variableTimerClient.ln);
        source.fader.incrementPerUpdate=0.0f;
    }
}
#pragma optimize("",on)
#pragma optimize("s",on)
void FadeStreamSource(void* context)
{
    Snd::StreamSourceChannelState& source=*static_cast<Snd::StreamSourceChannelState*>(context);
    source.vol+=source.fader.incrementPerUpdate;
    if (source.fader.incrementPerUpdate<0.0f) {
        if (!(source.vol<=source.fader.targetVol)) goto update_volume;
    } else {
        if (!(source.vol>=source.fader.targetVol)) goto update_volume;
    }
    source.vol=source.fader.targetVol; source.fader.incrementPerUpdate=0.0f;
update_volume:;
    SNDSTREAMCHANNEL* stream=FindSourceOwner(&source);
    const int voice=SndRuntime::GetVoiceIndex(stream->shandle);
    if (voice>=0)
    {
        const CHANPUB& owner=sndgs.chan[voice];
        const int index=voiceIndexByChannel[owner.numchan-1][source.sourceChannel];
        if (index!=-128)
        {
            const int child=owner.voices[index];
            CHANPUB& destination=sndgs.chan[child];
            destination.finalvol=(destination.programmedVol=source.vol)*SndRuntime::masterLevel;
            SndRuntime::UpdateVoiceVolume(child);
        }
    }
    if (source.fader.incrementPerUpdate==0.0f) SndRuntime::variableTimerClients.Remove(&source.fader.variableTimerClient.ln);
}
#pragma optimize("",on)

int ActiveStreamCount()
{
    int count=0;
    for (int i=0;i<sndgs.sso.set.maxstreams;++i) if (sndss.pssc[i]) ++count;
    return count;
}
int StreamStateOverhead(int requests,int packets)
{
    return static_cast<int>(532u+static_cast<unsigned int>(SndRuntime::busCount)*4u+
        static_cast<unsigned int>(requests)*40u+static_cast<unsigned int>(SNDPKTPLAY_overhead(packets)));
}
struct StreamPacketPrefix { STREAMCHUNKHDR* chunk; };
void ReleaseStreamPacket(void* samples,void* context)
{
    StreamPacketPrefix prefix;
    std::memcpy(&prefix,static_cast<const unsigned char*>(samples)-sizeof(prefix),sizeof(prefix));
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(prefix.chunk->type&255);
    if (channel) STREAM_release(channel->streamhandle,prefix.chunk);
}
void ReturnStreamRequest(int handle)
{
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle&255);
    SNDSTREAMREQUEST* request=SndRuntime::FindStreamRequest(handle);
    if (!channel || !request) return;
    SNDLINKI_remove(&channel->allocatedrequests,&request->node);
    SNDLINKI_push(&channel->freerequests,&request->node);
    if (channel->parsingrequest==request) channel->parsingrequest=0;
}
void ConsumeStreamFrames(int streamId,int frames,void* context)
{
    SNDSTREAMCHANNEL* channel=static_cast<SNDSTREAMCHANNEL*>(context);
    unsigned int remaining=static_cast<unsigned int>(frames);
    unsigned int transitions=1;
    for (;;)
    {
        if (!channel->allocatedrequests.phead) return;
        SNDSTREAMREQUEST* request=reinterpret_cast<SNDSTREAMREQUEST*>(channel->allocatedrequests.phead);
        unsigned int carried=0;
        if (remaining>request->outstandingframes)
        {
            carried=remaining-request->outstandingframes;
            remaining-=carried;
        }
        request->currentframe+=remaining;
        request->outstandingframes-=remaining;
        if (request->currentframe>=static_cast<unsigned int>(request->totalframes)) ReturnStreamRequest(request->sndrequesthandle);
        if (!carried) return;
        remaining=carried;
        if (++transitions>200)
        {
            if (channel->allocatedrequests.phead)
                ReturnStreamRequest(reinterpret_cast<SNDSTREAMREQUEST*>(channel->allocatedrequests.phead)->sndrequesthandle);
            return;
        }
    }
}
int QueueStreamRequest(int handle,int hold,void* source,int offset,int kind)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    if (!channel->freerequests.items) return -13;
    STREAMREQUESTID requestId;
    if (!kind) requestId=STREAM_queuefile(channel->streamhandle,static_cast<const char*>(source),offset,AUDIO_CHUNK_STREAM_END);
    else if (kind==1) requestId=STREAM_queuemem(channel->streamhandle,source,0,AUDIO_CHUNK_STREAM_END);
    else requestId=offset;
    if (!requestId) return -1;
    SNDSYS_entercritical();
    SNDSTREAMREQUEST* request=reinterpret_cast<SNDSTREAMREQUEST*>(SNDLINKI_pop(&channel->freerequests));
    *request=SNDSTREAMREQUEST();
    SNDLINKI_pushtail(&channel->allocatedrequests,&request->node);
    request->streamrequestid=requestId;
    channel->lastsndrequesthandle=static_cast<int>(static_cast<unsigned int>(channel->lastsndrequesthandle)+256u);
    if (channel->lastsndrequesthandle<0) channel->lastsndrequesthandle=0;
    request->sndrequesthandle=channel->lastsndrequesthandle|handle;
    request->holdtime=hold;
    const int result=request->sndrequesthandle;
    SNDSYS_leavecritical();
    return result;
}
int FramesToMilliseconds(unsigned int frames,float millisecondsPerFrame)
{
    return static_cast<int>(::RoundSampleToLong(static_cast<float>(static_cast<double>(frames)*millisecondsPerFrame)));
}
}

namespace SndRuntime {
#pragma optimize("s",on)
__declspec(noinline) SNDSTREAMCHANNEL* FindStream(int handle)
{
    return handle<sndgs.sso.set.maxstreams && handle>=0 ? sndss.pssc[handle] : 0;
}
#pragma optimize("",on)
SNDSTREAMREQUEST* FindStreamRequest(int handle)
{
    if (handle<0) return 0;
    SNDSTREAMCHANNEL* channel=FindStream(handle&255);
    if (!channel) return 0;
    for (SNDLINKNODE* node=channel->allocatedrequests.phead;node;node=node->pnext)
    {
        SNDSTREAMREQUEST* request=reinterpret_cast<SNDSTREAMREQUEST*>(node);
        if (request->sndrequesthandle==handle) return request;
    }
    return 0;
}
int RestoreStreams()
{
    for (int i=0;i<sndgs.sso.set.maxstreams;++i) SNDSTRM_destroy(i);
    return 0;
}
void RemoveStreamFaders(SNDSTREAMCHANNEL* channel)
{
    for (int source=0;source<6;++source)
    {
        Snd::Fader& fader=channel->sourceChannelState[source].fader;
        if (fader.incrementPerUpdate!=0.0f) variableTimerClients.Remove(&fader.variableTimerClient.ln);
    }
}
int CreateStream(SNDPLAYOPTS* options,int requests,int packets,void* memory,int bytes,STREAMHANDLE tap,bool fromTap)
{
    if (!sndgs.installed) return -10;
    SNDSYS_entercritical();
    int slot=0;
    while (slot<sndgs.sso.set.maxstreams && sndss.pssc[slot]) ++slot;
    if (slot>=sndgs.sso.set.maxstreams) { SNDSYS_leavecritical();return -9; }
    ClearMemory(memory,532);
    SNDSTREAMCHANNEL* channel=new(memory) SNDSTREAMCHANNEL();
    unsigned char* cursor=static_cast<unsigned char*>(memory)+532;
    channel->pFxVolume=new(cursor) SNDSTREAMFXVOLUME[busCount];
    cursor+=busCount*4;
    SNDSTREAMREQUEST* requestArray=new(cursor) SNDSTREAMREQUEST[requests];
    cursor+=requests*40;
    const int packetBytes=SNDPKTPLAY_overhead(packets);
    void* packetMemory=cursor;
    cursor+=packetBytes;
    const int remaining=bytes-StreamStateOverhead(requests,packets);
    SNDLINKI_init(&channel->allocatedrequests);
    SNDLINKI_init(&channel->freerequests);
    for (int i=0;i<requests;++i) SNDLINKI_push(&channel->freerequests,&requestArray[i].node);
    channel->packetinstancehandle=SNDPKTPLAY_create(ReleaseStreamPacket,
        reinterpret_cast<void*>(ConsumeStreamFrames),channel,packetMemory,packetBytes);
    if (channel->packetinstancehandle<0)
    {
        const int error=channel->packetinstancehandle;
        SNDSYS_leavecritical();
        return error;
    }
    channel->fromtap=fromTap;
    channel->streamhandle=fromTap ? tap : STREAM_create(requests+2,1,1,cursor,remaining);
    if (!fromTap && static_cast<unsigned int>(channel->streamhandle)==0)
    {
        SNDPKTPLAY_destroy(channel->packetinstancehandle);
        SNDSYS_leavecritical();
        return -9;
    }
    channel->lastsndrequesthandle=0;
    channel->shandle=-1;
    channel->po=*options;
    for (int bus=0;bus<busCount;++bus) channel->pFxVolume[bus].fxLevel=options->fxlevel0*0.007874015718698502f;
    for (int source=0;source<6;++source)
    {
        channel->sourceChannelState[source].azimuth=-1000000.0f;
        channel->sourceChannelState[source].isDirect=0;
        channel->sourceChannelState[source].sourceChannel=static_cast<unsigned char>(source);
        channel->sourceChannelState[source].vol=options->vol*0.007874015718698502f;
    }
    channel->useOldAzimuthBehaviour=1;
    if (!ActiveStreamCount())
    {
        AddService(ServiceStreams);
        sndgs.streamrestore=RestoreStreams;
    }
    sndss.pssc[slot]=channel;
    if (!fromTap) SNDSTRM_setgreedylevel(slot,STREAM_buffersize(channel->streamhandle)/3);
    channel->newsa.ptsdata[0]=0;
    SNDSTRM_purge(slot);
    SNDSYS_leavecritical();
    return slot;
}
}

extern "C" int SNDSTRM_overhead(int requests,int packets)
{
    return StreamStateOverhead(requests,packets)+STREAM_overhead(requests+2,1,1);
}
extern "C" int SNDSTRM_create(SNDPLAYOPTS* options,int requests,int packets,void* memory,int bytes)
{
    return SndRuntime::CreateStream(options,requests,packets,memory,bytes,0,false);
}
extern "C" int SNDSTRM_destroy(int handle)
{
    if (!sndgs.installed) return -10;
    SNDSYS_entercritical();
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) { SNDSYS_leavecritical();return -8; }
    SNDSTRM_purge(handle);
    SndRuntime::RemoveStreamFaders(channel);
    if (ActiveStreamCount()==1)
    {
        SndRuntime::RemoveService(SndRuntime::ServiceStreams);
        sndgs.streamrestore=0;
    }
    SNDPKTPLAY_destroy(channel->packetinstancehandle);
    const STREAMHANDLE stream=channel->streamhandle;
    const bool fromTap=channel->fromtap!=0;
    sndss.pssc[handle]=0;
    SNDSYS_leavecritical();
    if (!fromTap) STREAM_destroy(stream);
    return 0;
}
extern "C" int SNDSTRM_purge(int handle)
{
    if (!sndgs.installed) return -10;
    SNDSYS_entercritical();
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) { SNDSYS_leavecritical();return -8; }
    if (channel->shandle>=0) SNDPKTPLAY_stop(channel->packetinstancehandle);
    channel->shandle=-1;
    if (!channel->fromtap) STREAM_kill(channel->streamhandle);
    if (channel->newsa.ptsdata[0])
        for (int source=0;source<channel->newsf.channels;++source) SNDMEMI_free(channel->newsa.ptsdata[source]);
    while (SNDLINKNODE* node=SNDLINKI_pop(&channel->allocatedrequests)) SNDLINKI_push(&channel->freerequests,node);
    channel->parsingrequest=0;
    channel->state=0;
    channel->cursf=SNDSAMPLEFORMAT();
    channel->newsf=SNDSAMPLEFORMAT();
    channel->cursa=SNDSAMPLEATTR();
    channel->newsa=SNDSAMPLEATTR();
    SNDSYS_leavecritical();
    return 0;
}
extern "C" int SNDSTRM_queuefile(int handle,int hold,char* filename,int offset)
{
    return QueueStreamRequest(handle,hold,filename,offset,0);
}
extern "C" int SNDSTRM_queuemem(int handle,int hold,void* address,int offset)
{
    return QueueStreamRequest(handle,hold,static_cast<unsigned char*>(address)+offset,0,1);
}
extern "C" int SNDSTRM_modifyhold(int handle,int hold)
{
    if (!sndgs.installed) return -10;
    SNDSYS_entercritical();
    SNDSTREAMREQUEST* request=SndRuntime::FindStreamRequest(handle);
    if (request) request->holdtime=static_cast<short>(hold);
    SNDSYS_leavecritical();
    return request ? 0 : -8;
}
extern "C" int SNDSTRM_setgreedylevel(int handle,int level)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    STREAM_setgreedylevel(channel->streamhandle,level);
    return 0;
}
extern "C" int SNDSTRM_requeststatus(int handle,SNDREQUESTSTATUS* result)
{
    *result=SNDREQUESTSTATUS();
    if (!sndgs.installed) return -10;
    if (handle<0) return -8;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle&255);
    if (!channel) return -8;
    SNDSTREAMREQUEST* request=SndRuntime::FindStreamRequest(handle);
    if (!request) { result->state=3;return 0; }
    if (!request->continuation) return 0;
    const bool playing=channel->allocatedrequests.phead==&request->node;
    result->state=playing ? 2 : 1;
    const unsigned short rate=playing ? channel->cursf.samplerate : channel->newsf.samplerate;
    if (!rate) return 0;
    const float milliseconds=1000.0f/rate;
    result->currenttime=FramesToMilliseconds(request->currentframe,milliseconds);
    result->timetoend=FramesToMilliseconds(static_cast<unsigned int>(request->totalframes)-request->currentframe,milliseconds);
    result->timebuffered=FramesToMilliseconds(request->outstandingframes,milliseconds);
    return 0;
}
extern "C" int SNDSTRM_status(int handle,SNDSTREAMSTATUS* result)
{
    *result=SNDSTREAMSTATUS();
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    result->outstandingrequests=channel->allocatedrequests.items;
    if (!result->outstandingrequests) return 0;
    const SNDSTREAMREQUEST& current=*reinterpret_cast<SNDSTREAMREQUEST*>(channel->allocatedrequests.phead);
    result->currentrequest=current.sndrequesthandle;
    if (!channel->cursf.samplerate) return 0;
    const unsigned int frames=static_cast<unsigned int>(SndRuntime::PacketBufferedFrames(channel->packetinstancehandle));
    result->timebuffered=static_cast<int>(frames*1000u/channel->cursf.samplerate);
    if (!result->timebuffered && current.avgdatarate)
    {
        unsigned int bytes=static_cast<unsigned int>(STREAM_bufferusage(channel->streamhandle));
        if (bytes>4000000u) bytes=4000000u;
        result->timebuffered=static_cast<int>(bytes*1000u/current.avgdatarate);
    }
    return 0;
}
extern "C" int SNDSTRM_drylevel(int handle,int level)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    channel->po.drylevel=static_cast<signed char>(level);
    SNDCTRL_drylevel(channel->shandle,level);
    return 0;
}
extern "C" int SNDSTRM_pitchmult(int handle,int pitch)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    if (pitch>16384) pitch=16384;
    channel->po.pitchmult=static_cast<unsigned short>(pitch);
    SNDpitchmult(channel->shandle,pitch);
    return 0;
}
extern "C" int SNDSTRM_timemult(int handle,int rate)
{
    if (!sndgs.installed) return -10;
    if (rate>8192) rate=8192;
    else if (rate<2048) rate=2048;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    channel->po.timemult=static_cast<unsigned short>(rate);
    SNDCTRL_timemult(channel->shandle,rate);
    return 0;
}
extern "C" int SNDSTRM_lowpass(int handle,int cutoff)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    channel->po.lowpasscutoff=static_cast<unsigned short>(cutoff);
    SNDCTRL_lowpass(channel->shandle,cutoff);
    return 0;
}
extern "C" int SNDSTRM_fxlevel(int handle,int bus,int level)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* channel=SndRuntime::FindStream(handle);
    if (!channel) return -8;
    const float gain=level*0.007874015718698502f;
    channel->pFxVolume[bus].fxLevel=gain;
    const int voice=SndRuntime::GetVoiceIndex(channel->shandle);
    if (voice>=0)
    {
        const CHANPUB& owner=sndgs.chan[voice];
        for (int source=0;source<channel->cursf.channels;++source)
            sndgs.chan[owner.voices[source]].pFxVolume[bus].fxLevel=gain;
        SNDfxlevel(channel->shandle,bus,level);
    }
    return 0;
}
#pragma optimize("s",on)
extern "C" int SNDSTRM_setvol(int handle,Snd::Channel selected,float level)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* stream=SndRuntime::FindStream(handle);
    if (!stream) return -8;
    if (selected==Snd::CHANNEL_ALL)
        for (int channel=0;channel<6;++channel) CancelSourceFade(stream->sourceChannelState[channel],level);
    else CancelSourceFade(stream->sourceChannelState[selected],level);
    const int voice=SndRuntime::GetVoiceIndex(stream->shandle);
    if (voice<0) return 0;
    if (selected==Snd::CHANNEL_ALL)
    {
        const CHANPUB& owner=sndgs.chan[voice];
        for (int source=0;source<owner.numchan;++source)
        {
            const int child=owner.voices[source];
            CHANPUB& destination=sndgs.chan[child];
            if (destination.programmedVol!=level)
            {
                destination.programmedVol=level;
                destination.finalvol=level*SndRuntime::masterLevel;
                SndRuntime::UpdateVoiceVolume(child);
            }
        }
    }
    else
    {
        const CHANPUB& owner=sndgs.chan[voice];
        const int source=voiceIndexByChannel[owner.numchan-1][selected];
        if (source!=-128)
        {
            const int child=owner.voices[source];
            CHANPUB& destination=sndgs.chan[child];
            destination.fadePer100Hz=0.0f;
            if (destination.programmedVol!=level)
            {
                destination.programmedVol=level;
                destination.finalvol=level*SndRuntime::masterLevel;
                SndRuntime::UpdateVoiceVolume(child);
            }
        }
    }
    return 0;
}
#pragma optimize("",on)

#pragma optimize("s",on)
extern "C" int SNDSTRM_autovol(int handle,int duration,int volume)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* stream=SndRuntime::FindStream(handle);
    if (!stream) return -8;
    const float target=volume*0.007874015718698502f;
    if (duration<=0) return SNDSTRM_setvol(handle,Snd::CHANNEL_ALL,volume*0.007874015718698502f);
    const float reciprocal=1.0f/duration;
    for (int channel=0;channel<6;++channel)
    {
        Snd::StreamSourceChannelState& source=stream->sourceChannelState[channel];
        Snd::Fader& fader=source.fader;
        if (fader.incrementPerUpdate!=0.0f) SndRuntime::variableTimerClients.Remove(&fader.variableTimerClient.ln);
        fader.incrementPerUpdate=target-source.vol;
        const float scaled=fader.incrementPerUpdate*reciprocal;
        fader.incrementPerUpdate=scaled*SndRuntime::effectiveUpdatePeriod;
        fader.targetVol=target;
        if (fader.incrementPerUpdate!=0.0f)
        {
            fader.variableTimerClient.pClientData=&source;
            fader.variableTimerClient.pClientFunc=FadeStreamSource;
            SndRuntime::variableTimerClients.Push(&fader.variableTimerClient.ln);
        }
    }
    return 0;
}
#pragma optimize("",on)
extern "C" int SNDSTRM_setazimuth(int handle,Snd::Channel selected,float degrees)
{
    if (!sndgs.installed) return -10;
    SNDSTREAMCHANNEL* stream=SndRuntime::FindStream(handle);
    if (!stream) return -8;
    const unsigned short azimuth=static_cast<unsigned short>(::RoundSampleToLong(degrees*182.04444885253906f));
    const bool reset=degrees==-1000000.0f;
    stream->useOldAzimuthBehaviour=0;
    if (selected==Snd::CHANNEL_ALL)
        for (int channel=0;channel<6;++channel)
        {
            stream->sourceChannelState[channel].azimuth=degrees;
            stream->sourceChannelState[channel].isDirect=0;
        }
    else
    {
        stream->sourceChannelState[selected].azimuth=degrees;
        stream->sourceChannelState[selected].isDirect=!reset;
    }
    const int voice=SndRuntime::GetVoiceIndex(stream->shandle);
    if (voice<0) return 0;
    const CHANPUB& owner=sndgs.chan[voice];
    if (selected==Snd::CHANNEL_ALL)
        for (int source=0;source<owner.numchan;++source)
        {
            const int child=owner.voices[source];
            sndgs.chan[child].azimuth=reset ? SndRuntime::ConfiguredSourceAzimuth(owner.numchan,source) :
                static_cast<unsigned short>(SndRuntime::DefaultSourceAzimuth(stream->cursf.channels,source)+azimuth);
            SndRuntime::UpdateVoicePan(child);
        }
    else
    {
        const int source=voiceIndexByChannel[owner.numchan-1][selected];
        if (source!=-128)
        {
            const int child=owner.voices[source];
            sndgs.chan[child].azimuth=reset ? SndRuntime::ConfiguredSourceAzimuth(owner.numchan,source) : azimuth;
            SndRuntime::UpdateVoicePan(child);
        }
    }
    return 0;
}

void SNDSTRMI_startstream(SNDSTREAMCHANNEL* stream)
{
    stream->shandle=SNDPKTPLAY_start(stream->packetinstancehandle,&stream->cursf,&stream->cursa,&stream->po);
    const int voice=SndRuntime::GetVoiceIndex(stream->shandle);
    if (voice<0) return;
    const CHANPUB& owner=sndgs.chan[voice];
    for (int source=0;source<stream->cursf.channels;++source)
    {
        const int child=owner.voices[source];
        const int logical=Snd::gVoiceIndexToChannelLut[stream->cursf.channels-1][source];
        if (logical<0 || logical>=6) continue;
        CHANPUB& destination=sndgs.chan[child];
        for (int bus=0;bus<SndRuntime::busCount;++bus) destination.pFxVolume[bus].fxLevel=stream->pFxVolume[bus].fxLevel;
        destination.programmedVol=stream->sourceChannelState[logical].vol;
        destination.finalvol=destination.programmedVol*SndRuntime::masterLevel;
        SndRuntime::UpdateVoiceVolume(child);
    }
    if (!stream->useOldAzimuthBehaviour)
        for (int source=0;source<stream->cursf.channels;++source)
        {
            const int child=owner.voices[source];
            const int logical=Snd::gVoiceIndexToChannelLut[stream->cursf.channels-1][source];
            if (logical<0 || logical>=6) continue;
            const Snd::StreamSourceChannelState& state=stream->sourceChannelState[logical];
            unsigned short angle;
            if (state.azimuth==-1000000.0f) angle=SndRuntime::ConfiguredSourceAzimuth(stream->cursf.channels,source);
            else
            {
                angle=static_cast<unsigned short>(::RoundSampleToLong(state.azimuth*182.04444885253906f));
                if (!state.isDirect) angle=static_cast<unsigned short>(angle+SndRuntime::DefaultSourceAzimuth(stream->cursf.channels,source));
            }
            sndgs.chan[child].azimuth=angle;
            SndRuntime::UpdateVoicePan(child);
        }
    if (stream->filter[0].filter) SNDCTRL_filteradd(stream->shandle,&stream->filter[0]);
    stream->state=1;
}
int SNDSTRMI_calcdatarate(SNDSAMPLEFORMAT* format)
{
    const unsigned int samples=static_cast<unsigned int>(format->samplerate)*format->channels;
    unsigned int ratio=0;
    switch (format->samplerep)
    {
    case 10: ratio=136;break;
    case 4: ratio=51;break;
    case 22: ratio=102;break;
    case 9: ratio=256;break;
    case 8: ratio=512;break;
    case 16: case 23: return format->channels*8;
    default: break;
    }
    return static_cast<int>(samples*ratio)>>8;
}
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream)
{
    SNDSTREAMREQUEST* request=stream->parsingrequest;
    if (!request || !request->avgdatarate) return 0;
    if (request->holdtime<0) return 1;
    if (!request->holdtime) return 0;
    unsigned int bytes=static_cast<unsigned int>(STREAM_bufferusage(stream->streamhandle));
    if (bytes>4000000u) bytes=4000000u;
    const unsigned int buffered=bytes*1000u/request->avgdatarate;
    if (buffered<static_cast<unsigned int>(request->holdtime) && STREAM_state(stream->streamhandle)!=STREAM_STOPPED &&
        (stream->freerequests.items>0 || STREAM_state(stream->streamhandle)!=STREAM_IDLE)) return 1;
    request->holdtime=0;
    return 0;
}
int SNDSTRMI_parseheader(int slot,STREAMCHUNKHDR* chunk)
{
    SNDSTREAMCHANNEL* stream=SndRuntime::FindStream(slot);
    SNDLINKNODE* node=stream->parsingrequest ? stream->parsingrequest->node.pnext : stream->allocatedrequests.phead;
    if (!node) { STREAM_release(stream->streamhandle,chunk);return -8; }
    SNDSTREAMREQUEST* request=reinterpret_cast<SNDSTREAMREQUEST*>(node);
    stream->parsingrequest=request;
    SNDSAMPLEDESC description;
    if (chunk->size<8 || !SndRuntime::ReadSampleDescription(0,chunk+1,static_cast<std::size_t>(chunk->size-8),
        &stream->newsf,&stream->newsa,&description,&request->isgeneric))
    {
        for (int source=0;source<6;++source)
            if (stream->newsa.ptsdata[source]) { SNDMEMI_free(stream->newsa.ptsdata[source]);stream->newsa.ptsdata[source]=0; }
        STREAM_release(stream->streamhandle,chunk);
        return -1;
    }
    request->totalframes=static_cast<int>(description.totalframes);
    request->continuation=0;
    for (int index=0;index<4 && stream->newsa.puserdata[index];++index)
    {
        SNDUSERDATACBINFO info={3,stream->newsa.puserdata[index],stream->newsa.userdatasize[index],stream->shandle,request->sndrequesthandle};
        stream->newsa.puserdata[index]=0;
        stream->newsa.userdatasize[index]=0;
        for (int client=0;client<sndgs.numuserdataclients;++client) sndgs.userdataclient[client](&info);
    }
    STREAM_release(stream->streamhandle,chunk);
    request->avgdatarate=static_cast<unsigned int>(SNDSTRMI_calcdatarate(&stream->newsf));
    if (std::memcmp(&stream->cursf,&stream->newsf,sizeof(SNDSAMPLEFORMAT))!=0 ||
        std::memcmp(&stream->cursa,&stream->newsa,sizeof(SNDSAMPLEATTR))!=0 || stream->newsa.ptsdata[0])
    {
        if (stream->cursf.samplerate) { stream->state=2;return 0; }
        stream->cursa=stream->newsa;
        stream->cursf=stream->newsf;
        stream->newsa.ptsdata[0]=0;
    }
    if (stream->state!=1) SNDSTRMI_startstream(stream);
    return 0;
}
int SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream,STREAMCHUNKHDR* chunk)
{
    SNDSTREAMREQUEST* request=stream->parsingrequest;
    const unsigned int channels=stream->cursf.channels;
    if (!request || channels<1 || channels>6 || chunk->size<static_cast<int>(12+4*channels))
    { STREAM_release(stream->streamhandle,chunk);return 1; }
    const unsigned char* content=reinterpret_cast<const unsigned char*>(chunk);
    struct StreamWord { static unsigned int Read(const unsigned char* content,const SNDSTREAMREQUEST* request,unsigned int offset)
    {
        const unsigned char* bytes=content+offset;
        if (request->isgeneric) return (static_cast<unsigned int>(bytes[0])<<24)|(static_cast<unsigned int>(bytes[1])<<16)|
            (static_cast<unsigned int>(bytes[2])<<8)|bytes[3];
        unsigned int value;
        std::memcpy(&value,bytes,4);
        return value;
    } };
    SNDPACKET packet={};
    packet.ssf=stream->cursf;
    packet.numframes=StreamWord::Read(content,request,8)&AUDIO_STREAM_FRAME_COUNT_MASK;
    packet.continuation=request->continuation;
    packet.sizeofsamples=chunk->size-static_cast<int>(12+4*channels);
    unsigned char* sampleBase=reinterpret_cast<unsigned char*>(chunk)+12+4*channels;
    for (unsigned int source=0;source<channels;++source)
    {
        const unsigned int offset=StreamWord::Read(content,request,12+4*source);
        if (offset>static_cast<unsigned int>(packet.sizeofsamples)) { STREAM_release(stream->streamhandle,chunk);return 1; }
        packet.psamples[source]=sampleBase+offset;
    }
    if (!packet.numframes) { STREAM_release(stream->streamhandle,chunk);return 1; }
    const StreamPacketPrefix prefix={chunk};
    std::memcpy(static_cast<unsigned char*>(packet.psamples[0])-sizeof(prefix),&prefix,sizeof(prefix));
    chunk->type=request->sndrequesthandle;
    request->outstandingframes+=packet.numframes;
    SNDPKTPLAY_submit(stream->packetinstancehandle,&packet);
    request->continuation=1;
    return 1;
}
int SNDSTRMI_parsechunk(int slot,STREAMCHUNKHDR* chunk)
{
    SNDSTREAMCHANNEL* stream=SndRuntime::FindStream(slot);
    if (chunk->type==AUDIO_CHUNK_STREAM_DATA) return SNDSTRMI_parsedata(stream,chunk);
    if (chunk->type==AUDIO_CHUNK_STREAM_HEADER_INT) { SNDSTRMI_parseheader(slot,chunk);return 0; }
    STREAM_release(stream->streamhandle,chunk);
    return 1;
}
namespace SndRuntime {
void ServiceStreams()
{
    SNDSYS_entercritical();
    for (int slot=0;slot<sndgs.sso.set.maxstreams;++slot)
    {
        SNDSTREAMCHANNEL* stream=sndss.pssc[slot];
        if (!stream || !stream->allocatedrequests.items) continue;
        if (stream->state==2)
        {
            if (PacketBufferedFrames(stream->packetinstancehandle)>0) continue;
            stream->cursa=stream->newsa;
            stream->cursf=stream->newsf;
            stream->newsa.ptsdata[0]=0;
            SNDPKTPLAY_stop(stream->packetinstancehandle);
            SNDSTRMI_startstream(stream);
        }
        if (SNDSTRMI_isheld(stream)) continue;
        const int budget=stream->state==1 ? SNDPKTPLAY_submitspace(stream->packetinstancehandle) : 8;
        for (int processed=0;processed<budget;++processed)
        {
            STREAMCHUNKHDR* chunk=STREAM_get(stream->streamhandle);
            if (!chunk || !SNDSTRMI_parsechunk(slot,chunk)) break;
        }
    }
    SNDSYS_leavecritical();
}
}

extern "C" int SNDSTRM_queuetap(int handle,int hold,STREAMREQUESTID request)
{
    return QueueStreamRequest(handle,hold,0,static_cast<int>(request),2);
}
extern "C" int SNDSTRM_createtap(STREAMHANDLE stream,SNDPLAYOPTS* options,int requests,int packets,void* memory,int bytes)
{
    return SndRuntime::CreateStream(options,requests,packets,memory,bytes,stream,true);
}
