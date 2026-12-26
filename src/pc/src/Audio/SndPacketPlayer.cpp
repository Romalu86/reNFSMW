#include "../../../indep/src/Identifiers/AudioValues.hpp"
#include "../../../indep/src/Identifiers/SoundFlags.hpp"
#include "SndRuntime.hpp"
#include <new>

SNDPACKETSTATE sndpps={};

namespace {
void QueuePacketRelease(int channel,void* samples)
{
    if (sndpps.callbackindex==96) SndRuntime::DispatchPacketCallbacks();
    SNDIPACKETCALLBACK& callback=sndpps.spcb[sndpps.callbackindex++];
    callback.type=1;
    callback.chan=static_cast<unsigned short>(channel);
    callback.u.psamples=samples;
}
void QueuePacketFrames(int channel,int frames)
{
    if (sndpps.callbackindex==96) SndRuntime::DispatchPacketCallbacks();
    SNDIPACKETCALLBACK& callback=sndpps.spcb[sndpps.callbackindex++];
    callback.type=0;
    callback.chan=static_cast<unsigned short>(channel);
    callback.u.frames=static_cast<unsigned int>(frames);
}
int NextPacketRenderMode(int& cursor,unsigned short requested)
{
    while (cursor<sndgs.sso.set.numrendermodes)
    {
        const unsigned int mode=sndgs.sso.set.rendermode[cursor++];
        unsigned int result=mode&SOUND_OUTPUT_MODE_MASK_UINT;
        if (requested&SOUND_OUTPUT_MODE_MASK_UINT)
        {
            result&=requested;
            if (!result) continue;
        }
        const unsigned int cpu=mode&SOUND_PROCESSOR_MODE_MASK_UINT;
        if (requested&SOUND_PROCESSOR_MODE_MASK_UINT)
        {
            if (!(cpu&requested)) continue;
            result|=cpu&requested;
        }
        else result|=cpu;
        if (result) return static_cast<int>(result);
    }
    return 0;
}
}

extern "C" int SNDPKTPLAY_overhead(int packets)
{
    return static_cast<int>(156u+static_cast<unsigned int>(packets)*32u);
}
extern "C" int SNDPKTPLAY_create(void (*release)(void*,void*),void* framesCallback,void* client,void* memory,int bytes)
{
    if (!sndgs.installed) return -10;
    SNDSYS_entercritical();
    int slot=0;
    while (slot<sndgs.sso.set.maxstreams && sndpps.ppc[slot]) ++slot;
    if (slot>=sndgs.sso.set.maxstreams)
    {
        SNDSYS_leavecritical();
        return -9;
    }

    SNDPACKETCHAN* channel=new(memory) SNDPACKETCHAN();
    channel->preleasefunc=release;
    channel->pframesfunc=reinterpret_cast<void (*)(int,int,void*)>(framesCallback);
    channel->pclientdata=client;
    channel->pplatformmem=memory;
    channel->maxpackets=static_cast<short>((static_cast<unsigned int>(bytes)-156u)>>5);
    channel->pe=new(static_cast<unsigned char*>(memory)+156) SNDPACKETENTRY[channel->maxpackets];
    channel->shandle=-1;
    sndpps.ppc[slot]=channel;
    SNDSYS_leavecritical();
    return slot;
}
extern "C" int SNDPKTPLAY_destroy(int handle)
{
    if (!sndgs.installed) return -10;
    SNDSYS_entercritical();
    sndpps.ppc[handle]=0;
    SNDSYS_leavecritical();
    return 0;
}
extern "C" int SNDPKTPLAY_start(int handle,SNDSAMPLEFORMAT* format,SNDSAMPLEATTR* attributes,SNDPLAYOPTS* options)
{
    if (!sndgs.installed) return -10;
    if (options->timemult>8192) options->timemult=8192;
    else if (options->timemult<2048) options->timemult=2048;
    SNDPACKETCHAN& packet=*sndpps.ppc[handle];
    packet.lastpackethandle=0;
    packet.outstandingframes=0;
    packet.outstandingplatformframes=0;
    packet.masterCurrentPacket=0;
    packet.masterReleasePacket=0;
    packet.sampleformat=*format;
    packet.submitpacket=0;
    packet.releasepacket=0;
    for (int source=0;source<format->channels;++source)
    {
        packet.numPacketsProcessed[source]=0;
        packet.outstandingpackets[source]=0;
        packet.playpacket[source]=0;
        packet.ptsdata[source]=attributes->ptsdata[source];
    }
    int modeCursor=0;
    for (int mode;(mode=NextPacketRenderMode(modeCursor,attributes->rendermode))!=0;)
    {
        int voiceHandle;
        const int voice=SndRuntime::AllocateVoices(format->channels,101,&voiceHandle,0,sndgs.sso.set.voicesmaincpu);
        if (voice<0) { packet.shandle=-9;continue; }
        packet.shandle=voiceHandle;
        CHANPUB& owner=sndgs.chan[voice];
        int greatest=-1, master=-1;
        for (int source=0;source<format->channels;++source)
            if (owner.voices[source]>greatest) { greatest=owner.voices[source];master=source; }
        packet.masterpacketchan=static_cast<signed char>(master);
        owner.sustainend=-1;
        owner.frames=0;
        owner.samplerate=format->samplerate;
        owner.samplerep=format->samplerep;
        owner.numchan=format->channels;
        if (format->channels==1) owner.azimuth=options->azimuth;
        else SndRuntime::SetMultichannelAzimuths(voice);
        owner.builtinazimuth=0;
        owner.bhandle=-1;
        owner.initialdetune=attributes->detune;
        owner.progpitch=options->pitchmult;
        owner.pitchbend=options->bend;
        owner.progfxlevel=options->fxlevel0;
        owner.pFxVolume[0].fxLevel=options->fxlevel0*0.007874015718698502f;
        owner.patchkey=0;
        owner.ismaster=0;
        owner.pbendtable=0;
        owner.ppitchlfo=0;
        owner.bendrange=static_cast<short>(attributes->bendrange*100);
        owner.programmedVol=options->vol*0.007874015718698502f;
        for (int source=0;source<format->channels;++source)
        {
            owner.azimuthOffsets[source]=static_cast<unsigned short>(attributes->azimuth[source]-
                sndgs.srcchancfg3d[format->channels-1][source]);
            CHANPUB& channel=sndgs.chan[owner.voices[source]];
            channel.rendermode=static_cast<unsigned short>(mode);
            channel.drylevel=options->drylevel;
            channel.builtinvol=attributes->vol;
            channel.fadePer100Hz=0.0f;
            channel.programmedVol=owner.programmedVol;
            channel.pvoltable=0;
            channel.releaseenvelope=0;
            channel.curenvelope=0;
            channel.envpertick=0;
            channel.paenvelope=0;
            channel.pvollfo=0;
            channel.numenvelopes=1;
            channel.envvol=SOUND_ENVELOPE_FULL_VOLUME;
            channel.envduration=SOUND_ENVELOPE_INFINITE_DURATION;
            channel.finalvol=SndRuntime::masterLevel*channel.programmedVol;
            channel.isLfe=source==5;
            channel.elevation=0;
        }
        if (format->channels==1) owner.elevation=options->elevation;
        for (int source=0;source<format->channels;++source)
        {
            CHANPUB& channel=sndgs.chan[owner.voices[source]];
            channel.azimuth=static_cast<unsigned short>(channel.azimuth+owner.azimuthOffsets[source]);
        }
        owner.detunepitch=0;
        SndRuntime::ComputeVoicePitch(voice);
        owner.timemult=options->timemult;
        void* samples[6]={};
        void* loopData[6]={};
        const int result=SndRuntime::StartPlatformVoice(voice,-1,-1,options->lowpasscutoff,options->highpasscutoff,
            samples,loopData,attributes->ptsdata,attributes->platformver);
        if (result>=0) return packet.shandle;
        for (int source=0;source<format->channels;++source) SndRuntime::OnVoiceFinished(owner.voices[source]);
        packet.shandle=result;
    }
    return packet.shandle;
}
extern "C" int SNDPKTPLAY_submit(int handle,SNDPACKET* packet)
{
    if (!sndgs.installed) return -10;
    SNDPACKETCHAN& channel=*sndpps.ppc[handle];
    for (int source=0;source<channel.sampleformat.channels;++source)
        if (channel.outstandingpackets[source]>=channel.maxpackets-1) return -13;
    SNDPACKETENTRY& entry=channel.pe[channel.submitpacket];
    entry.numframes=packet->numframes;
    entry.continuation=packet->continuation;
    entry.handle=channel.lastpackethandle;
    for (int source=0;source<channel.sampleformat.channels;++source)
    {
        entry.psamples[source]=packet->psamples[source];
        ++channel.outstandingpackets[source];
    }
    channel.outstandingframes+=packet->numframes;
    const int result=channel.lastpackethandle;
    channel.lastpackethandle=static_cast<int>(static_cast<unsigned int>(channel.lastpackethandle)+1u);
    if (++channel.submitpacket>=channel.maxpackets) channel.submitpacket=0;
    return result;
}
extern "C" int SNDPKTPLAY_stop(int handle)
{
    if (!sndgs.installed) return -10;
    SNDPACKETCHAN& channel=*sndpps.ppc[handle];
    SndRuntime::StopVoiceHandle(channel.shandle);
    SndRuntime::DispatchPacketCallbacks();
    channel.shandle=-1;
    for (int source=0;source<channel.sampleformat.channels;++source)
        if (channel.ptsdata[source]) SNDMEMI_free(channel.ptsdata[source]);
    return 0;
}

namespace SndRuntime {
int PacketBufferedFrames(int handle)
{
    if (!sndgs.installed) return -10;
    const SNDPACKETCHAN& channel=*sndpps.ppc[handle];
    return static_cast<int>(channel.outstandingframes+channel.outstandingplatformframes);
}
void* NextPacketSamples(int handle,int source,int* frames,int* continuation)
{
    SNDPACKETCHAN& channel=*sndpps.ppc[handle];
    bool releaseReady=true;
    for (int i=0;i<channel.sampleformat.channels;++i)
        if (channel.numPacketsProcessed[i]<=channel.masterReleasePacket) releaseReady=false;
    if (releaseReady)
    {
        const SNDPACKETENTRY& entry=channel.pe[channel.releasepacket];
        if (channel.preleasefunc) QueuePacketRelease(handle,entry.psamples[0]);
        ++channel.masterReleasePacket;
        if (++channel.releasepacket>=channel.maxpackets) channel.releasepacket=0;
    }
    if (!channel.outstandingpackets[source]) return 0;
    const SNDPACKETENTRY& entry=channel.pe[channel.playpacket[source]];
    *frames=entry.numframes;
    *continuation=entry.continuation ? -1 : 0;
    ++channel.playpacket[source];
    ++channel.numPacketsProcessed[source];
    bool consumed=true;
    for (int i=0;i<channel.sampleformat.channels;++i)
        if (channel.numPacketsProcessed[i]<=channel.masterCurrentPacket) { consumed=false;break; }
    if (consumed)
    {
        ++channel.masterCurrentPacket;
        channel.outstandingframes-=entry.numframes;
        channel.outstandingplatformframes+=entry.numframes;
    }
    if (channel.playpacket[source]>=channel.maxpackets) channel.playpacket[source]=0;
    --channel.outstandingpackets[source];
    return entry.psamples[source] ? entry.psamples[source] : reinterpret_cast<void*>(~std::uintptr_t(0));
}
void NotifyPacketConsumed(int handle,int source,int frames)
{
    SNDPACKETCHAN& channel=*sndpps.ppc[handle];
    if (source!=channel.masterpacketchan) return;
    channel.outstandingplatformframes-=frames;
    if (channel.pframesfunc) QueuePacketFrames(handle,frames);
}
void DispatchPacketCallbacks()
{
    for (int i=0;i<sndpps.callbackindex;++i)
    {
        const SNDIPACKETCALLBACK callback=sndpps.spcb[i];
        SNDPACKETCHAN& channel=*sndpps.ppc[callback.chan];
        if (callback.type) channel.preleasefunc(callback.u.psamples,channel.pclientdata);
        else channel.pframesfunc(callback.chan,static_cast<int>(callback.u.frames),channel.pclientdata);
    }
    sndpps.callbackindex=0;
}
}

extern "C" int SNDPKTPLAY_submitspace(int handle)
{
    if (!sndgs.installed) return -10;
    const SNDPACKETCHAN& channel=*sndpps.ppc[handle];
    int maximumOutstanding=0;
    for (int source=0;source<channel.sampleformat.channels;++source)
        if (channel.outstandingpackets[source]>=maximumOutstanding) maximumOutstanding=channel.outstandingpackets[source];
    return channel.maxpackets-maximumOutstanding-1;
}
