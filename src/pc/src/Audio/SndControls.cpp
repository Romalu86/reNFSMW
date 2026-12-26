#include "../../../indep/src/Identifiers/AudioValues.hpp"
#include "../../../indep/src/Identifiers/SoundFlags.hpp"
#include <VC71Round.h>
#include "SndRuntime.hpp"
#include <stdexcept>
#include <cmath>
#include <algorithm>

namespace {
const float controlLevelScale=0.007874015718698502f;
float speakerAngles[6];
unsigned char* speakerGainStorage;
unsigned char* speakerGains[6];
short selectedVoices[6];
unsigned int voiceGeneration;
const unsigned char speakerSourceAzimuths[4][6][6]={
    {{0,1,1,1,1,1},{0,0,1,1,1,1},{1,1,1,1,1,1},
     {0,0,0,0,1,1},{1,1,1,1,1,1},{0,0,0,0,0,0}},
    {{0,1,1,1,1,1},{192,64,1,1,1,1},{1,1,1,1,1,1},
     {192,64,192,64,1,1},{1,1,1,1,1,1},{192,0,64,192,64,0}},
    {{0,1,1,1,1,1},{224,32,1,1,1,1},{1,1,1,1,1,1},
     {224,32,160,96,1,1},{1,1,1,1,1,1},{224,0,32,160,96,0}},
    {{0,1,1,1,1,1},{224,32,1,1,1,1},{1,1,1,1,1,1},
     {224,32,160,96,1,1},{1,1,1,1,1,1},{224,0,32,160,96,0}}
};

double SpeakerSine(float radians)
{
    double angle=radians;
    const double period=static_cast<double>(6.2831854820251465f);
    while (angle>period) angle-=period;
    const double squared=angle*angle;
    const double cubed=squared*angle;
    const double fifth=cubed*squared;
    const double seventh=fifth*squared;
    const double ninth=seventh*squared;
    const float eleventh=static_cast<float>(ninth*squared);
    return angle-cubed*static_cast<double>(0.1666666716337204f)+
        fifth*static_cast<double>(0.008333330042660236f)-
        seventh*static_cast<double>(0.00019841270113829523f)+
        ninth*static_cast<double>(2.7557318844628753e-06f)-
        eleventh*static_cast<double>(2.5052107943679403e-08f)+
        static_cast<double>(eleventh)*squared*static_cast<double>(1.6058999963153298e-10f);
}
double SpeakerCosine(float radians)
{
    double angle=radians;
    const double period=static_cast<double>(6.2831854820251465f);
    while (angle>period) angle-=period;
    const double squared=angle*angle;
    const double fourth=squared*squared;
    const double sixth=fourth*squared;
    const double eighth=fourth*fourth;
    return 1.0-squared*0.5+fourth*static_cast<double>(0.0416666679084301f)-
        sixth*static_cast<double>(0.0013888889225199819f)+
        eighth*static_cast<double>(2.4801587642286904e-05f)-
        eighth*squared*static_cast<double>(2.755731998149713e-07f)+
        sixth*sixth*static_cast<double>(2.08767581000302e-09f);
}
void SetSpeakerPair(int first,int second,int bucket,float left,float right,float angle)
{
    const double radians=static_cast<double>(0.01745329424738884f);
    const float phase=static_cast<float>((angle*radians-right*radians)/(left*radians-right*radians)*
        static_cast<double>(1.5707963705062866f));
    const float firstLevel=static_cast<float>(SpeakerSine(phase)*255.0);
    const float secondLevel=static_cast<float>(SpeakerCosine(phase)*255.0);
    speakerGains[first][bucket]=static_cast<unsigned char>(::RoundSampleToLong(firstLevel));
    speakerGains[second][bucket]=static_cast<unsigned char>(::RoundSampleToLong(secondLevel));
}

bool NextVoiceInGroup(int voice,int& cursor)
{
    const unsigned int group=sndgs.chan[voice].patchkey;
    if (!group)
    {
        if (cursor>=0) return false;
        cursor=voice;
        return true;
    }
    while (++cursor<sndgs.voicestotal)
    {
        const CHANPUB& candidate=sndgs.chan[cursor];
        if (candidate.patchkey==group && candidate.status==1 && candidate.handle>=0) return true;
    }
    return false;
}
unsigned short PitchFromCents(int cents)
{
    int scale=4096;
    if (cents>=1200)
    {
        unsigned int octaves=static_cast<unsigned int>(cents)/1200u;
        cents-=static_cast<int>(octaves*1200u);
        while (octaves--) scale=static_cast<int>(static_cast<unsigned int>(scale)<<1);
    }
    if (cents<=-1200)
    {
        unsigned int octaves=(static_cast<unsigned int>(-1200)-static_cast<unsigned int>(cents))/1200u+1u;
        cents=static_cast<int>(static_cast<unsigned int>(cents)+octaves*1200u);
        while (octaves--) scale>>=1;
    }
    int index=static_cast<int>(static_cast<unsigned int>(cents)*13981u)>>16;
    if (index<-255) index=-255;
    const unsigned int value=256u+SndRuntime::volumeCurve[index<0 ? 256+index : index];
    const int product=static_cast<int>(value*static_cast<unsigned int>(scale));
    return static_cast<unsigned short>(product>>(index<0 ? 9 : 8));
}
void UpdateWetGain(int voice,int bus)
{
    const CHANPUB& channel=sndgs.chan[voice];
    SNDMIX_setwetgain(voice,bus,channel.pFxVolume[bus].fxLevel*channel.finalvol);
}
void UpdateDryGain(int voice)
{
    const CHANPUB& channel=sndgs.chan[voice];
    const float gain=static_cast<float>(channel.drylevel)*channel.finalvol*controlLevelScale;
    for (int output=0;output<SndRuntime::outputChannelCount;++output)
        SNDMIX_setdrygain(voice,output,gain*SndRuntime::platformVoices[voice].dryGains[output]);
}
}

namespace SndRuntime {
#pragma bss_seg(push, ".bss$0DFz")
int speakerLayout;
#pragma bss_seg(pop)
unsigned short ConfiguredSourceAzimuth(int channels,int source)
{
    return static_cast<unsigned short>(speakerSourceAzimuths[speakerLayout][channels-1][source]<<8);
}
unsigned short DefaultSourceAzimuth(int channels,int source)
{
    return static_cast<unsigned short>(speakerSourceAzimuths[2][channels-1][source]<<8);
}
void SetMultichannelAzimuths(int voice)
{
    const CHANPUB& owner=sndgs.chan[voice];
    for (int source=0;source<owner.numchan;++source)
        sndgs.chan[owner.voices[source]].azimuth=static_cast<unsigned short>(
            speakerSourceAzimuths[speakerLayout][owner.numchan-1][source]<<8);
}
void ConfigureSpeakerAngles()
{
    switch (outputChannelCount)
    {
    case 1: speakerLayout=0;speakerAngles[0]=0.0f;break;
    case 2: speakerLayout=1;speakerAngles[0]=90.0f;speakerAngles[1]=270.0f;break;
    case 4:
        speakerLayout=2;
        speakerAngles[0]=45.0f;speakerAngles[1]=135.0f;
        speakerAngles[2]=225.0f;speakerAngles[3]=315.0f;
        break;
    case 6:
        speakerLayout=3;
        speakerAngles[0]=0.0f;speakerAngles[1]=45.0f;speakerAngles[2]=135.0f;
        speakerAngles[3]=225.0f;speakerAngles[4]=315.0f;
        break;
    }
    if (sndgs.sso.set.outputchannels==2)
    {
        sndgs.srcchancfg3d[1][0]=SOUND_AZIMUTH_STEREO_LEFT;
        sndgs.srcchancfg3d[1][1]=SOUND_AZIMUTH_STEREO_RIGHT;
    }
    else
    {
        sndgs.srcchancfg3d[1][0]=SOUND_AZIMUTH_FRONT_LEFT;
        sndgs.srcchancfg3d[1][1]=SOUND_AZIMUTH_FRONT_RIGHT;
    }
    sndgs.srcchancfg3d[2][0]=sndgs.sso.set.virtualspkrcfg3d[2][2];
    sndgs.srcchancfg3d[2][1]=sndgs.sso.set.virtualspkrcfg3d[2][0];
    sndgs.srcchancfg3d[2][2]=sndgs.sso.set.virtualspkrcfg3d[2][1];
    sndgs.srcchancfg3d[3][0]=SOUND_AZIMUTH_FRONT_LEFT;sndgs.srcchancfg3d[3][1]=SOUND_AZIMUTH_FRONT_RIGHT;
    sndgs.srcchancfg3d[3][2]=SOUND_AZIMUTH_REAR_LEFT;sndgs.srcchancfg3d[3][3]=SOUND_AZIMUTH_REAR_RIGHT;
    sndgs.srcchancfg3d[4][0]=SOUND_AZIMUTH_FRONT_LEFT;sndgs.srcchancfg3d[4][1]=0;
    sndgs.srcchancfg3d[4][2]=SOUND_AZIMUTH_FRONT_RIGHT;sndgs.srcchancfg3d[4][3]=SOUND_AZIMUTH_REAR_LEFT;sndgs.srcchancfg3d[4][4]=SOUND_AZIMUTH_REAR_RIGHT;
    sndgs.srcchancfg3d[5][0]=SOUND_AZIMUTH_FRONT_LEFT;sndgs.srcchancfg3d[5][1]=0;
    sndgs.srcchancfg3d[5][2]=SOUND_AZIMUTH_FRONT_RIGHT;sndgs.srcchancfg3d[5][3]=SOUND_AZIMUTH_REAR_LEFT;sndgs.srcchancfg3d[5][4]=SOUND_AZIMUTH_REAR_RIGHT;
    sndgs.srcchancfg3d[5][5]=0;
}
void PrepareSpeakerTable()
{
    SNDSYS_entercritical();
    speakerGainStorage=static_cast<unsigned char*>(SNDMEMI_allocz(sndgs.sso.set.outputchannels*256));
    SNDSYS_leavecritical();
    const int count=sndgs.sso.set.outputchannels;
    for (int output=0;output<count;++output) speakerGains[output]=speakerGainStorage+output*256;
    for (int bucket=0;bucket<256;++bucket)
    {
        if (count==1) { speakerGains[0][bucket]=127;continue; }
        for (int output=0;output<count;++output) speakerGains[output][bucket]=0;
        const float angle=static_cast<float>(bucket<<8)*0.0054931640625f;
        if (angle<speakerAngles[0])
        {
            if (count>=5)
                SetSpeakerPair(0,1,bucket,speakerAngles[0],speakerAngles[1],angle);
            else
                SetSpeakerPair(0,count-1,bucket,speakerAngles[0],speakerAngles[count-1]-360.0f,angle);
        }
        else if (angle>=speakerAngles[count-1])
            SetSpeakerPair(0,count-1,bucket,speakerAngles[0],speakerAngles[count-1]-360.0f,angle-360.0f);
        else
            for (int output=0;output<count-1;++output)
                if (angle>=speakerAngles[output] && angle<speakerAngles[output+1])
                    SetSpeakerPair(output,output+1,bucket,speakerAngles[output],speakerAngles[output+1],angle);
    }
}
void ReleaseSpeakerTable()
{
    SNDSYS_entercritical();
    SNDMEMI_free(speakerGainStorage);
    SNDSYS_leavecritical();
}
void UpdateVoicePan(int voice)
{
    const CHANPUB& channel=sndgs.chan[voice];
    PlatformVoice& platform=platformVoices[voice];
    if (channel.isLfe)
    {
        for (int output=0;output<outputChannelCount;++output) platform.dryGains[output]=0.0f;
        platform.dryGains[5]=1.0f;
    }
    else
    {
        const unsigned int bucket=channel.azimuth>>8;
        for (int output=0;output<sndgs.sso.set.outputchannels;++output)
            platform.dryGains[output]=speakerGains[output][bucket]*0.003921568859368563f;
        if (speakerLayout==3) platform.dryGains[5]=0.0f;
    }
    UpdateVoiceVolume(voice);
}
#pragma optimize("s",on)
int GetVoiceIndex(int handle)
{
    if (handle<0) return -8;
    const int voice=handle&255;
    if (voice>=sndgs.voicestotal) return -8;
    const CHANPUB& channel=sndgs.chan[voice];
    if (!channel.status || channel.handle!=handle) return -8;
    return voice;
}
#pragma optimize("",on)
int AllocateVoices(int wanted,int priority,int* handle,int first,int end)
{
    voiceGeneration+=256u;
    if (static_cast<int>(voiceGeneration)<0) voiceGeneration=0;
    if (wanted<=0 || wanted>6) return -9;
    for (int i=0;i<wanted;++i) selectedVoices[i]=-1;
    int count=0;
    struct VoiceSelection { static bool Contains(int voice,int count)
    {
        for (int i=0;i<count;++i) if (selectedVoices[i]==voice) return true;
        return false;
    } };
    for (int attempt=0;attempt<wanted;++attempt)
    {
        int best=-1;
        unsigned int oldest=~0u;
        for (int i=first;i<end;++i)
            if (!sndgs.chan[i].status && !VoiceSelection::Contains(i,count) && sndgs.chan[i].timestamp<oldest)
            {
                oldest=sndgs.chan[i].timestamp;
                best=i;
            }
        if (best>=0) selectedVoices[count++]=static_cast<short>(best);
    }
    for (int attempt=count;attempt<wanted;++attempt)
    {
        int best=-1;
        int lowest=sndgs.sso.set.stealequalpriorityvoices ? priority : priority-1;
        unsigned int oldest=~0u;
        for (int i=first;i<end;++i)
        {
            const CHANPUB& channel=sndgs.chan[i];
            if (VoiceSelection::Contains(i,count) || channel.priority>=101) continue;
            if (channel.priority<lowest || (channel.priority==lowest && channel.timestamp<oldest))
            {
                lowest=channel.priority;
                oldest=channel.timestamp;
                best=i;
            }
        }
        if (best>=0) selectedVoices[count++]=static_cast<short>(best);
    }
    if (count!=wanted) return -9;
    std::sort(selectedVoices,selectedVoices+count);
    const int primary=selectedVoices[0];
    *handle=static_cast<int>(voiceGeneration|static_cast<unsigned int>(primary));
    for (int i=0;i<count;++i)
    {
        CHANPUB& channel=sndgs.chan[selectedVoices[i]];
        if (channel.status)
        {
            const int previous=channel.handle<0 ? sndgs.chan[channel.masterchan].handle : channel.handle;
            StopVoiceHandle(previous);
        }
        channel.status=1;
        channel.timestamp=sndgs.audiotick;
        channel.priority=static_cast<unsigned char>(priority);
    }
    CHANPUB& owner=sndgs.chan[primary];
    owner.handle=*handle;
    owner.voices[0]=static_cast<short>(primary);
    owner.masterchan=-1;
    for (int i=1;i<count;++i)
    {
        owner.voices[i]=selectedVoices[i];
        sndgs.chan[selectedVoices[i]].handle=-1;
        sndgs.chan[selectedVoices[i]].masterchan=static_cast<short>(primary);
    }
    return primary;
}
#pragma optimize("s",on)
void UpdateVoiceVolume(int voice)
{
    UpdateDryGain(voice);
    if (sndgs.chan[voice].rendermode&4u)
        for (int bus=0;bus<busCount;++bus) UpdateWetGain(voice,bus);
    else UpdateWetGain(voice,0);
}
#pragma optimize("",on)
void ComputeVoiceVolume(int voice)
{
    CHANPUB& channel=sndgs.chan[voice];
    const short envelope=static_cast<short>(static_cast<unsigned int>(channel.envvol)>>16);
    const float volume=static_cast<float>(static_cast<double>(envelope)*channel.builtinvol*
        channel.programmedVol*static_cast<double>(6.200012285262346e-05f));
    channel.finalvol=volume;
    if (channel.pvollfo)
        channel.finalvol=static_cast<float>(static_cast<double>(channel.pvollfo->xlate[channel.curvollfoentry])*
            volume*static_cast<double>(controlLevelScale));
    if (channel.pvoltable)
    {
        const int index=static_cast<int>(::RoundSampleToLong(channel.finalvol*127.0f));
        channel.finalvol=static_cast<float>(channel.pvoltable->xlate[index]);
    }
    channel.finalvol*=masterLevel;
}
void ComputeVoicePitch(int voice)
{
    CHANPUB& channel=sndgs.chan[voice];
    if (!channel.detunepitch)
    {
        int cents=channel.initialdetune;
        if (channel.bendrange)
        {
            const int bend=channel.pbendtable ? channel.pbendtable->xlate[channel.pitchbend] : channel.pitchbend;
            cents+=((bend-64)*channel.bendrange)>>6;
        }
        if (channel.ppitchlfo)
            cents+=((channel.ppitchlfo->xlate[channel.curpitchlfoentry]-64)*channel.pitchlfodepth)>>6;
        channel.detunepitch=PitchFromCents(cents);
    }
    const int pitch=static_cast<int>(static_cast<unsigned int>(channel.progpitch)*channel.detunepitch);
    channel.finalpitch=static_cast<unsigned short>(pitch>>12);
}
void UpdateVoicePitch(int voice)
{
    const CHANPUB& channel=sndgs.chan[voice];
    const float pitch=static_cast<float>(static_cast<double>(channel.samplerate)*16.0/
        sndgs.sso.set.outputrate*channel.finalpitch);
    const int rounded=static_cast<int>(::RoundSampleToLong(pitch));
    for (int source=0;source<channel.numchan;++source) ConfigureMixerPitch(channel.voices[source],rounded);
}
void StopPlatformVoice(int voice)
{
    const MixerVoiceGroup& group=platformVoices[voice].group;
    for (int source=0;source<group.count;++source)
    {
        StopMixerVoice(group.voices[source]);
        OnVoiceFinished(group.voices[source]);
    }
}
int StartPlatformVoice(int voice,int loopStart,int loopEnd,int lowpass,int highpass,
    void* const* samples,void* const* loopData,void* const* timeData,int platformVersion)
{
    const CHANPUB& owner=sndgs.chan[voice];
    MixerVoiceGroup& group=platformVoices[voice].group;
    group.count=owner.numchan;
    for (int source=0;source<owner.numchan;++source)
    {
        group.voices[source]=owner.voices[source];
        group.azimuths[source]=owner.azimuthOffsets[source];
        StartMixerVoice(group.voices[source],owner.samplerep,owner.frames!=0,samples[source],loopData[source],
            timeData[source],owner.numchan,static_cast<int>(owner.frames),loopStart,loopEnd,0,0,platformVersion,source);
    }
    UpdateVoicePitch(voice);
    for (int source=0;source<owner.numchan;++source) UpdateVoicePan(owner.voices[source]);
    const float cutoff=static_cast<float>(static_cast<double>(lowpass)/(sndgs.sso.set.outputrate*0.5));
    for (int source=0;source<group.count;++source) SetMixerLowpass(group.voices[source],cutoff);
    for (int source=0;source<group.count;++source) SetMixerHighpass(group.voices[source],highpass);
    for (int source=0;source<group.count;++source) SetMixerTimeMultiplier(group.voices[source],owner.timemult);
    for (int source=0;source<group.count;++source) ActivateMixerVoice(group.voices[source]);
    for (int bus=0;bus<busCount;++bus) UpdateWetGain(voice,bus);
    return 0;
}
void OnVoiceFinished(int voice)
{
    CHANPUB& finished=sndgs.chan[voice];
    const unsigned char group=finished.patchkey;
    struct VoiceRelease { static void Finish(CHANPUB& channel)
    {
        channel.status=0;
        channel.patchkey=0;
        channel.ismaster=0;
        channel.timestamp=sndgs.audiotick;
    } };
    if (group)
    {
        int count=0, master=-1;
        for (int i=0;i<sndgs.voicestotal;++i)
        {
            CHANPUB& channel=sndgs.chan[i];
            if (channel.patchkey==group && channel.handle>=0 && channel.status)
            {
                ++count;
                if (channel.ismaster) master=i;
            }
        }
        if (count!=1 && master>=0)
        {
            CHANPUB& owner=sndgs.chan[master];
            if (owner.status==2 && voice!=master && count==2)
            {
                VoiceRelease::Finish(finished);
                VoiceRelease::Finish(owner);
                return;
            }
            if (owner.status==1 && voice==master)
            {
                owner.status=2;
                return;
            }
        }
    }
    VoiceRelease::Finish(finished);
}

int StopVoiceHandle(int handle)
{
    if (!sndgs.installed) return -10;
    const int voice=GetVoiceIndex(handle);
    if (voice<0) return voice;
    int group=-1;
    while (NextVoiceInGroup(voice,group)) StopPlatformVoice(group);
    return voice;
}

void Tick100Hz()
{
    ++sndgs.audiotick;
    for (int i=0;i<sndgs.numserverclients100hz;++i) sndgs.serverclient100hz[i]();
    for (int voice=0;voice<sndgs.voicestotal;++voice)
    {
        CHANPUB& channel=sndgs.chan[voice];
        if (channel.status!=1) continue;
        if (channel.handle>=0 && channel.ppitchlfo)
        {
            ++channel.curpitchlfoentry;
            if (channel.curpitchlfoentry>=channel.pitchlfolength) channel.curpitchlfoentry=0;
            channel.detunepitch=0;
            ComputeVoicePitch(voice);
            UpdateVoicePitch(voice);
        }
        bool changed=false;
        if (channel.pvollfo)
        {
            ++channel.curvollfoentry;
            if (channel.curvollfoentry>=channel.vollfolength) channel.curvollfoentry=0;
            changed=true;
        }
        if (channel.fadePer100Hz!=0.0f)
        {
            changed=true;
            channel.programmedVol+=channel.fadePer100Hz;
            if ((channel.fadePer100Hz>0.0f && channel.programmedVol>=channel.fadeTargetVol) ||
                (channel.fadePer100Hz<=0.0f && channel.programmedVol<=channel.fadeTargetVol))
            {
                channel.programmedVol=channel.fadeTargetVol;
                channel.fadePer100Hz=0.0f;
            }
            if (channel.programmedVol<0.0f)
            {
                StopVoiceHandle(channel.handle);
                continue;
            }
        }
        channel.envduration=static_cast<int>(static_cast<unsigned int>(channel.envduration)-1u);
        if (channel.envpertick)
        {
            channel.envvol=static_cast<int>(static_cast<unsigned int>(channel.envvol)+static_cast<unsigned int>(channel.envpertick));
            changed=true;
        }
        if (!channel.envduration)
        {
            channel.curenvelope=static_cast<signed char>(static_cast<unsigned char>(channel.curenvelope)+1u);
            if (channel.curenvelope>=channel.numenvelopes)
            {
                StopVoiceHandle(channel.handle);
                continue;
            }
            const ENVELOPE& envelope=channel.paenvelope[channel.curenvelope];
            channel.envduration=envelope.duration<0 ? SOUND_ENVELOPE_INFINITE_DURATION : envelope.duration;
            if (!channel.envduration)
            {
                StopVoiceHandle(channel.handle);
                continue;
            }
            const int remaining=static_cast<int>((static_cast<unsigned int>(envelope.targetvol)<<16)-
                static_cast<unsigned int>(channel.envvol));
            channel.envpertick=remaining/channel.envduration;
        }
        if (changed)
        {
            ComputeVoiceVolume(voice);
            UpdateVoiceVolume(voice);
        }
    }
}
}

extern "C" int SNDplaysetdef(SNDPLAYOPTS* options)
{
    options->vol=127;
    options->bend=64;
    options->keynum=60;
    options->velocity=127;
    options->drylevel=127;
    options->fxlevel0=0;
    options->azimuth=0;
    options->elevation=0;
    options->pitchmult=4096;
    options->timemult=4096;
    options->tempomult=4096;
    options->lowpasscutoff=65535;
    options->highpasscutoff=0;
    return 0;
}
extern "C" int SND_attrsetdef(SNDSAMPLEATTR* attributes)
{
    attributes->detune=0;
    attributes->priority=0;
    attributes->vol=127;
    attributes->pan=64;
    attributes->fxlevel0=0;
    attributes->bendrange=0;
    attributes->platformver=0;
    attributes->rendermode=0;
    for (int i=0;i<4;++i)
    {
        attributes->puserdata[i]=0;
        attributes->userdatasize[i]=0;
    }
    for (int i=0;i<6;++i)
    {
        attributes->azimuth[i]=0;
        attributes->ptsdata[i]=0;
    }
    return 0;
}
extern "C" int SNDvol(int handle,int volume)
{
    if (!sndgs.installed) return -10;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice<0) return voice;
    const float level=static_cast<float>(volume)*controlLevelScale;
    int group=-1;
    while (NextVoiceInGroup(voice,group))
    {
        CHANPUB& owner=sndgs.chan[group];
        for (int source=0;source<owner.numchan;++source)
        {
            const int child=owner.voices[source];
            CHANPUB& channel=sndgs.chan[child];
            channel.fadePer100Hz=0.0f;
            if (channel.programmedVol!=level)
            {
                channel.programmedVol=level;
                SndRuntime::ComputeVoiceVolume(child);
                SndRuntime::UpdateVoiceVolume(child);
            }
        }
    }
    return voice;
}
extern "C" int SNDfxlevel(int handle,int bus,int level)
{
    if (!sndgs.installed) return -10;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice<0) return voice;
    int group=-1;
    while (NextVoiceInGroup(voice,group))
    {
        const CHANPUB& owner=sndgs.chan[group];
        const float gain=static_cast<float>(level)*controlLevelScale;
        for (int source=0;source<owner.numchan;++source)
        {
            const int child=owner.voices[source];
            sndgs.chan[child].pFxVolume[bus].fxLevel=gain;
            UpdateWetGain(child,bus);
        }
    }
    return voice;
}
extern "C" int SNDCTRL_drylevel(int handle,int level)
{
    if (!sndgs.installed) return -10;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice<0) return voice;
    int group=-1;
    while (NextVoiceInGroup(voice,group))
    {
        const CHANPUB& owner=sndgs.chan[group];
        for (int source=0;source<owner.numchan;++source)
        {
            const int child=owner.voices[source];
            sndgs.chan[child].drylevel=static_cast<signed char>(level);
            SndRuntime::UpdateVoiceVolume(child);
        }
    }
    return voice;
}
extern "C" int SNDCTRL_lowpass(int handle,int cutoff)
{
    if (!sndgs.installed) return -10;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice<0) return voice;
    const float ratio=static_cast<float>(static_cast<double>(cutoff)/(sndgs.sso.set.outputrate*0.5));
    int group=-1;
    while (NextVoiceInGroup(voice,group))
    {
        const SndRuntime::MixerVoiceGroup& sources=SndRuntime::platformVoices[group].group;
        for (int source=0;source<sources.count;++source) SndRuntime::SetMixerLowpass(sources.voices[source],ratio);
    }
    return voice;
}
extern "C" int SNDCTRL_timemult(int handle,int rate)
{
    if (!sndgs.installed) return -10;
    if (rate>8192) rate=8192;
    else if (rate<2048) rate=2048;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice<0) return voice;
    int current=-1;
    while (NextVoiceInGroup(voice,current))
    {
        sndgs.chan[current].timemult=static_cast<unsigned short>(rate);
        const SndRuntime::MixerVoiceGroup& group=SndRuntime::platformVoices[current].group;
        for (int source=0;source<group.count;++source) SndRuntime::SetMixerTimeMultiplier(group.voices[source],rate);
    }
    return 0;
}
extern "C" int SNDpitchmult(int handle,int pitch)
{
    if (!sndgs.installed) return -10;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice<0) return voice;
    int group=-1;
    while (NextVoiceInGroup(voice,group))
    {
        CHANPUB& channel=sndgs.chan[group];
        if (channel.progpitch==pitch) return 0;
        channel.progpitch=static_cast<unsigned short>(pitch);
        SndRuntime::ComputeVoicePitch(group);
        SndRuntime::UpdateVoicePitch(group);
    }
    return voice;
}
extern "C" int SND3dpos(int handle,int azimuth,int elevation)
{
    if (!sndgs.installed) return -10;
    if (elevation<-16384) elevation=-16384;
    else if (elevation>16383) elevation=16383;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice<0) return voice;
    int group=-1;
    while (NextVoiceInGroup(voice,group))
    {
        CHANPUB& channel=sndgs.chan[group];
        if (channel.numchan!=1) continue;
        channel.elevation=static_cast<short>(elevation);
        channel.azimuth=static_cast<unsigned short>(channel.builtinazimuth+channel.azimuthOffsets[0]+azimuth);
        if (!SndRuntime::speakerLayout) channel.azimuth=0;
        SndRuntime::UpdateVoicePan(group);
    }
    return voice;
}

extern "C" int SNDCTRL_filteradd(int handle,const SNDFILTERDEF* filter)
{
    if (!sndgs.installed) return -10;
    const int voice=SndRuntime::GetVoiceIndex(handle);
    if (voice>=0)
    {
        int group=-1;
        while (NextVoiceInGroup(voice,group)) SndRuntime::AddPlatformVoiceFilter(group,filter);
    }
    return voice;
}

namespace SndRuntime {
double AudioSine(float angle) { return SpeakerSine(angle); }
double AudioCosine(float angle) { return SpeakerCosine(angle); }
}

namespace SndRuntime {
void UpdateVoiceDryGain(int voice) { UpdateDryGain(voice); }
void UpdateVoiceWetGain(int voice,int bus) { UpdateWetGain(voice,bus); }
}

namespace SndRuntime {
int RemainingVoiceTime(int handle)
{
    if (!sndgs.installed) return -10;
    const int voice=GetVoiceIndex(handle);int result=-7;
    if (voice<0) return result;
    int cursor=-1;
    while (NextVoiceInGroup(voice,cursor))
    {
        const CHANPUB& channel=sndgs.chan[cursor];
        if (channel.sustainend>0) continue;
        const int position=MixerVoicePosition(cursor);if (position<0) continue;
        int time=SOUND_ENVELOPE_INFINITE_DURATION;
        if (channel.finalpitch>16)
        {
            if (!channel.samplerate || !channel.timemult) throw std::domain_error("Sound playback time divisor is zero");
            const unsigned int frames=channel.frames-static_cast<unsigned int>(position);
            int scaled=static_cast<int>(frames*100u)/channel.samplerate;
            scaled=static_cast<int>(static_cast<unsigned int>(scaled)<<12)/channel.finalpitch;
            time=static_cast<int>(static_cast<unsigned int>(scaled)<<12)/channel.timemult;
        }
        result=std::max(result,time);
    }
    return result;
}
}
