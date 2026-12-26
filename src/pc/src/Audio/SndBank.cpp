#include "../../../indep/src/Identifiers/SoundFlags.hpp"
#include "SndBank.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
ENVELOPE defaultBankEnvelope[]={{2147483647,127}};
const unsigned short BankPanAzimuth[128]={
49152,49159,49174,49199,49234,49278,49333,49397,49471,49554,49647,49750,49862,49984,50115,50255,50404,50563,50730,50907,51092,51286,51489,51700,51919,52147,52382,52626,52877,53136,53402,53676,53957,54244,54539,54840,55148,55462,55781,56107,56439,56776,57118,57465,57817,58174,58535,58901,59270,59643,60020,60400,60783,61169,61558,61949,62342,62737,63134,63532,63931,64332,64733,65135,0,408,816,1223,1630,2036,2440,2843,3244,3643,4040,4434,4826,5215,5600,5982,6360,6734,7104,7470,7831,8187,8538,8884,9224,9559,9887,10210,10526,10835,11138,11434,11723,12004,12279,12545,12804,13054,13297,13531,13757,13975,14183,14383,14574,14756,14929,15092,15246,15391,15526,15652,15767,15873,15969,16055,16132,16198,16254,16300,16336,16362,16377,16383};
unsigned char patchGroupKey;
template<class T> T BankValue(const unsigned char* data) { T value;std::memcpy(&value,data,sizeof value);return value; }
void* RelativeTagPointer(const unsigned char* field,int offset)
{
    if (!field) return 0;
    return const_cast<unsigned char*>(field)+offset;
}
}
namespace SndRuntime {
int RandomSoundDeviation(int amount)
{
    amount=std::max(0,std::min(65536,amount));
    const int value=static_cast<int>(SndRuntime::RandomSoundWord()&32767u)-16384;
    return (value*amount)>>14;
}
int ValidateBank(int handle)
{
    if (handle<0 || handle>=sndgs.sso.set.maxbanks || !sndgs.banklist[handle].phdr) return -8;
    return sndgs.banklist[handle].locked ? -18 : 0;
}
const unsigned char* FindBankPatch(const BANKHDR* bank,unsigned int index)
{
    if (index>=bank->numpatches) return 0;
    const unsigned char* cell=reinterpret_cast<const unsigned char*>(bank)+sizeof(BANKHDR)+index*sizeof(int);
    const int offset=BankValue<int>(cell);
    return offset ? cell+offset : 0;
}
int ReadPatchTimbre(const unsigned char*& cursor,SNDIPATCHHEADER& header)
{
    int values[43]={},platform[46]={};
    const unsigned char* pointers[43]={},*platformPointers[46]={};
    values[2]=values[4]=values[14]=values[28]=127;
    values[7]=60;values[8]=-1;values[9]=1;values[12]=64;values[37]=1;
    platform[2]=1;platform[4]=22050;platform[6]=platform[7]=-1;platform[32]=10;
    header.numuserdata=0;
    for (int i=0;i<6;++i) { header.ptimestretchdata[i]=0;header.timestretchsize[i]=0; }
    SNDTAGINFO tag={cursor,0,0,0,0};header.ptimbre=const_cast<unsigned char*>(cursor);
    int next=0;
    while (SNDI_gettag(&tag))
    {
        if (tag.tagtype<43)
        {
            values[tag.tagtype]=tag.tagval;pointers[tag.tagtype]=tag.tagptr;
            if (tag.tagtype==20)
            {
                if (header.numuserdata>=4) throw std::invalid_argument("Sound patch user-data count exceeds four");
                const int index=header.numuserdata++;
                header.puserdata[index]=const_cast<unsigned char*>(tag.tagptr);header.userdatasize[index]=static_cast<int>(tag.tagsize);
            }
        }
        else if (tag.tagtype>=128 && tag.tagtype<174)
        {
            const int index=tag.tagtype-128;platform[index]=tag.tagval;platformPointers[index]=tag.tagptr;
            int source=-1;
            if (tag.tagtype>=152 && tag.tagtype<=155) source=tag.tagtype-152;
            else if (tag.tagtype==164 || tag.tagtype==165) source=tag.tagtype-160;
            if (source>=0) { header.ptimestretchdata[source]=const_cast<unsigned char*>(tag.tagptr);header.timestretchsize[source]=static_cast<unsigned short>(tag.tagsize); }
        }
        else if (tag.tagtype==254) { next=1;break; }
    }
    cursor=tag.ptag;
    header.velmin=static_cast<signed char>(values[1]);header.velmax=static_cast<signed char>(values[2]);
    header.keymin=static_cast<signed char>(values[3]);header.keymax=static_cast<signed char>(values[4]);
    header.priority=static_cast<signed char>(values[6]);header.basekey=static_cast<signed char>(values[7]);
    header.releaseenvelope=static_cast<signed char>(values[8]);header.numenvelopes=static_cast<signed char>(values[9]);
    header.bendrange=static_cast<signed char>(values[10]);header.pan=static_cast<signed char>(values[12]);header.randpan=static_cast<signed char>(values[13]);
    header.vol=static_cast<signed char>(values[14]);header.randvol=static_cast<signed char>(values[15]);
    header.detune=static_cast<short>(values[16]);header.randdetune=static_cast<short>(values[17]);
    header.pvoltable=static_cast<SCALINGTABLE*>(RelativeTagPointer(pointers[18],values[18]));
    header.pbendtable=static_cast<SCALINGTABLE*>(RelativeTagPointer(pointers[23],values[23]));
    header.fxlevel0=static_cast<signed char>(values[19]);
    header.penvelope=pointers[25] ? static_cast<ENVELOPE*>(RelativeTagPointer(pointers[25],values[25])) : defaultBankEnvelope;
    header.plfovol=static_cast<SCALINGTABLE*>(RelativeTagPointer(pointers[29],values[29]));
    header.plfopitch=static_cast<SCALINGTABLE*>(RelativeTagPointer(pointers[32],values[32]));
    header.initialenvvol=static_cast<signed char>(values[28]);header.lfovollength=static_cast<unsigned char>(values[30]);
    header.lfovolrand=static_cast<signed char>(values[31]);header.lfopitchlength=static_cast<unsigned char>(values[33]);
    header.lfopitchrand=static_cast<unsigned char>(values[35]);header.lfopitchdepth=static_cast<short>(values[34]);
    header.masterranddetune=static_cast<short>(values[36]);header.panmult=static_cast<signed char>(values[37]);
    header.platformver=static_cast<signed char>(platform[0]);header.numchan=static_cast<signed char>(platform[2]);
    header.samplerep=static_cast<unsigned char>(platform[32]);header.samplerate=static_cast<unsigned short>(platform[4]);
    header.totalframes=platform[5];header.sustainstart=platform[6];header.sustainend=platform[7];
    header.rendermode=static_cast<unsigned short>(platform[12]);header.paudioramaddr=reinterpret_cast<int*>(const_cast<unsigned char*>(platformPointers[10]));
    const int sampleTags[6]={8,9,20,21,34,35};const int loopTags[6]={26,38,39,40,41,42};const int azimuthTags[6]={28,29,30,31,38,39};
    if (header.numchan<0 || header.numchan>6) throw std::invalid_argument("Sound patch channel count exceeds six");
    for (int i=0;i<6;++i) { header.sampleoffset[i]=platform[sampleTags[i]];header.loopoffset[i]=values[loopTags[i]]; }
    for (int i=0;i<header.numchan;++i)
    {
        const int angle=speakerLayout==1 && header.numchan==2 ? 0 : platform[azimuthTags[i]];
        header.azimuth[i]=static_cast<unsigned short>(angle+sndgs.srcchancfg3d[header.numchan-1][i]);
    }
    return next;
}
void NotifyPatchUserData(SNDIPATCHHEADER& patch,int voiceHandle,int type)
{
    while (patch.numuserdata>0)
    {
        const int index=--patch.numuserdata;
        SNDUSERDATACBINFO info={type,patch.puserdata[index],patch.userdatasize[index],voiceHandle,0};
        for (int client=0;client<sndgs.numuserdataclients;++client) sndgs.userdataclient[client](&info);
    }
}
int BankStorageBytes(int handle)
{
    if (!sndgs.installed) return -10;
    const BANKHDR& header=*sndgs.banklist[handle].phdr;
    return header.hdrsize+header.spusize;
}
int MoveBankStorage(void* memory,int handle)
{
    if (!sndgs.installed) return -10;
    std::memmove(memory,sndgs.banklist[handle].phdr,static_cast<std::size_t>(BankStorageBytes(handle)));
    sndgs.banklist[handle].phdr=static_cast<BANKHDR*>(memory);
    return 0;
}
int AddBank(int* handle,void* memory)
{
    if (!sndgs.installed) return -10;
    sndgs.bankremove=SNDBANK_remove;
    int index=0;while (index<sndgs.sso.set.maxbanks && sndgs.banklist[index].phdr) ++index;
    if (index>=sndgs.sso.set.maxbanks) return -9;
    *handle=index;BANKLIST& bank=sndgs.banklist[index];bank.phdr=static_cast<BANKHDR*>(memory);bank.locked=1;
    if (sndgs.numuserdataclients>0)
    {
        for (unsigned int patch=0;patch<bank.phdr->numpatches;++patch)
        {
            const unsigned char* cursor=FindBankPatch(bank.phdr,patch);
            if (!cursor) continue;
            cursor+=4;
            for (;;) { SNDIPATCHHEADER info;const int more=ReadPatchTimbre(cursor,info);NotifyPatchUserData(info,-1,0);if (!more) break;cursor+=4; }
        }
    }
    bank.locked=0;return 8;
}
}
extern "C" int SNDstop(int handle) { return SndRuntime::StopVoiceHandle(handle); }
extern "C" int SNDBANK_remove(int handle)
{
    if (!sndgs.installed) return -10;
    if (handle==-1) { for (int i=0;i<sndgs.sso.set.maxbanks;++i) SNDBANK_remove(i);return 0; }
    if (SndRuntime::ValidateBank(handle)) return -8;
    SNDSYS_entercritical();BANKLIST& bank=sndgs.banklist[handle];
    for (int i=0;i<sndgs.voicestotal;++i) if (sndgs.chan[i].bhandle==handle) SNDstop(sndgs.chan[i].handle);
    for (unsigned int i=0;i<bank.phdr->numpatches;++i)
    {
        const unsigned char* cursor=SndRuntime::FindBankPatch(bank.phdr,i);if (!cursor) continue;cursor+=4;
        for (;;) { SNDIPATCHHEADER info;const int more=SndRuntime::ReadPatchTimbre(cursor,info);SndRuntime::NotifyPatchUserData(info,-1,2);if (!more) break;cursor+=4; }
    }
    bank.phdr=0;bank.locked=0;SNDSYS_leavecritical();return 0;
}

namespace {
int SelectPatchRenderMode(int& index,unsigned short requested)
{
    const SNDSYSSET& settings=sndgs.sso.set;
    while (index<settings.numrendermodes)
    {
        const unsigned short available=settings.rendermode[index++];
        int mode=available&SOUND_OUTPUT_MODE_MASK;
        if (requested&SOUND_OUTPUT_MODE_MASK) { mode&=requested;if (!mode) continue; }
        if (requested&SOUND_PROCESSOR_MODE_MASK) { const int flags=requested&available&SOUND_PROCESSOR_MODE_MASK;if (!flags) continue;mode|=flags; }
        else mode|=available&SOUND_PROCESSOR_MODE_MASK;
        if (mode) return mode;
    }
    return 0;
}
unsigned char NextPatchGroupKey()
{
    for (;;)
    {
        if (++patchGroupKey==0) patchGroupKey=1;
        bool used=false;
        for (int i=0;i<sndgs.voicestotal;++i)
            if (sndgs.chan[i].status && sndgs.chan[i].patchkey==patchGroupKey) { used=true;break; }
        if (!used) return patchGroupKey;
    }
}
int PlayPatchTimbre(int bankHandle,int patchIndex,void* bankBase,SNDPLAYOPTS& options,SNDIPATCHHEADER& patch,int key,int velocity,int masterDetune)
{
    int renderer=0,result=-9;
    for (int renderMode=SelectPatchRenderMode(renderer,patch.rendermode);renderMode;renderMode=SelectPatchRenderMode(renderer,patch.rendermode))
    {
        const int voice=SndRuntime::AllocateVoices(patch.numchan,patch.priority,&result,0,sndgs.sso.set.voicesmaincpu);
        if (voice<0) continue;
        CHANPUB& owner=sndgs.chan[voice];
        int pan=patch.pan;
        if (patch.randpan) pan=std::max(0,std::min(127,pan+SndRuntime::RandomSoundDeviation(patch.randpan)));
        owner.builtinazimuth=BankPanAzimuth[pan];
        int detune=patch.detune+(key-patch.basekey)*100+masterDetune;
        if (patch.randdetune) detune+=SndRuntime::RandomSoundDeviation(patch.randdetune);
        owner.initialdetune=static_cast<short>(detune);owner.pbendtable=patch.pbendtable;
        int volume=patch.vol;
        if (patch.randvol) volume+=SndRuntime::RandomSoundDeviation(patch.randvol);
        volume=std::max(0,std::min(127,volume))*velocity/127;
        owner.bendrange=static_cast<short>(patch.bendrange*100);owner.pitchbend=options.bend;
        owner.paenvelope=patch.penvelope;owner.envvol=static_cast<int>(patch.initialenvvol)*65536;
        owner.envduration=owner.paenvelope[0].duration<0 ? SOUND_ENVELOPE_INFINITE_DURATION : owner.paenvelope[0].duration;
        if (!owner.envduration) throw std::invalid_argument("Sound patch first envelope has zero duration");
        owner.envpertick=(owner.paenvelope[0].targetvol*65536-owner.envvol)/owner.envduration;
        owner.ppitchlfo=patch.plfopitch;owner.pitchlfolength=patch.lfopitchlength;owner.pitchlfodepth=patch.lfopitchdepth;
        owner.curvollfoentry=patch.lfovolrand ? static_cast<unsigned char>(SndRuntime::RandomSoundWord()%static_cast<unsigned int>(static_cast<int>(patch.lfovolrand))) : 0;
        if (patch.lfopitchrand && !patch.lfopitchlength) throw std::invalid_argument("Sound patch pitch LFO random period is zero");
        owner.curpitchlfoentry=patch.lfopitchrand ? static_cast<unsigned char>(SndRuntime::RandomSoundWord()%patch.lfopitchlength) : 0;
        owner.timemult=options.timemult;owner.detunepitch=0;owner.progpitch=options.pitchmult;
        SndRuntime::ComputeVoicePitch(voice);
        owner.bhandle=static_cast<short>(bankHandle);owner.patnum=static_cast<unsigned short>(patchIndex);
        owner.sustainend=patch.sustainend;owner.frames=patch.totalframes;owner.samplerate=patch.samplerate;
        owner.samplerep=patch.samplerep;owner.numchan=static_cast<unsigned char>(patch.numchan);
        const float programmed=static_cast<float>(static_cast<double>(options.vol)*0.007874015718698502f);
        for (int i=0;i<patch.numchan;++i)
        {
            owner.azimuthOffsets[i]=static_cast<unsigned short>(patch.azimuth[i]-sndgs.srcchancfg3d[patch.numchan-1][i]);
            CHANPUB& channel=sndgs.chan[owner.voices[i]];
            channel.rendermode=static_cast<unsigned short>(renderMode);channel.builtinvol=static_cast<signed char>(volume);
            channel.drylevel=options.drylevel;channel.programmedVol=programmed;channel.fadePer100Hz=0.0f;
            channel.pvoltable=patch.pvoltable;channel.numenvelopes=patch.numenvelopes;channel.releaseenvelope=patch.releaseenvelope;
            channel.curenvelope=0;channel.envvol=owner.envvol;channel.envduration=owner.envduration;channel.envpertick=owner.envpertick;
            channel.paenvelope=owner.paenvelope;channel.vollfolength=patch.lfovollength;channel.curvollfoentry=owner.curvollfoentry;
            channel.pvollfo=patch.plfovol;SndRuntime::ComputeVoiceVolume(owner.voices[i]);channel.isLfe=i==5;
        }
        if (patch.numchan==1)
        {
            owner.azimuth=static_cast<unsigned short>(owner.azimuthOffsets[0]+options.azimuth+owner.builtinazimuth);owner.elevation=options.elevation;
        }
        else
        {
            for (int i=0;i<patch.numchan;++i)
            {
                CHANPUB& channel=sndgs.chan[owner.voices[i]];
                channel.azimuth=static_cast<unsigned short>(SndRuntime::ConfiguredSourceAzimuth(patch.numchan,i)+owner.azimuthOffsets[i]);channel.elevation=0;
            }
        }
        const float wet=static_cast<float>(static_cast<double>(options.fxlevel0)*0.007874015718698502f);
        for (int i=0;i<patch.numchan;++i)
        {
            CHANPUB& channel=sndgs.chan[owner.voices[i]];channel.progfxlevel=options.fxlevel0;
            for (int bus=0;bus<SndRuntime::busCount;++bus) channel.pFxVolume[bus].fxLevel=wet;
        }
        void* samples[6]={},*loops[6]={};
        for (int i=0;i<patch.numchan;++i)
        {
            samples[i]=static_cast<unsigned char*>(bankBase)+patch.sampleoffset[i];
            loops[i]=static_cast<unsigned char*>(bankBase)+patch.sampleoffset[0]+patch.loopoffset[i];
        }
        const int started=SndRuntime::StartPlatformVoice(voice,patch.sustainstart,patch.sustainend,options.lowpasscutoff,options.highpasscutoff,samples,loops,patch.ptimestretchdata,patch.platformver);
        if (started<0) { for (int i=0;i<patch.numchan;++i) SndRuntime::OnVoiceFinished(owner.voices[i]);continue; }
        return result;
    }
    return -9;
}
int PlayPatch(void* base,const unsigned char* patch,int bankHandle,int patchIndex,SNDPLAYOPTS& options)
{
    if (!patch) return -8;
    if (!base) base=const_cast<unsigned char*>(patch);
    const unsigned char* cursor=patch+4;
    int handles[12],count=0,result=-9,masterDetune=0;
    const unsigned char group=NextPatchGroupKey();
    bool first=true;
    for (;;)
    {
        SNDIPATCHHEADER info;const int more=SndRuntime::ReadPatchTimbre(cursor,info);
        if (first) { if (info.masterranddetune) masterDetune=SndRuntime::RandomSoundDeviation(info.masterranddetune);first=false; }
        if (options.velocity>=info.velmin && options.velocity<=info.velmax && options.keynum>=info.keymin && options.keynum<=info.keymax)
        {
            result=PlayPatchTimbre(bankHandle,patchIndex,base,options,info,options.keynum,options.velocity,masterDetune);
            if (result<0) { for (int i=0;i<count;++i) SNDstop(handles[i]);return result; }
            if (count==12) throw std::invalid_argument("Sound patch contains more than twelve active timbres");
            handles[count++]=result;SndRuntime::NotifyPatchUserData(info,result,1);
        }
        if (!more) break;
        cursor+=4;
    }
    int live=0;
    for (int i=0;i<count;++i) if (SndRuntime::GetVoiceIndex(handles[i])>=0) handles[live++]=handles[i];
    count=live;
    if (!count) return result;
    if (count==1) { const int voice=SndRuntime::GetVoiceIndex(handles[0]);if (voice>=0) { sndgs.chan[voice].patchkey=0;sndgs.chan[voice].ismaster=0; } }
    else
    {
        int last=-1;
        for (int i=0;i<count;++i)
        {
            const int voice=SndRuntime::GetVoiceIndex(handles[i]);if (voice<0) continue;
            sndgs.chan[voice].patchkey=group;sndgs.chan[voice].ismaster=0;last=voice;
        }
        if (last>=0) sndgs.chan[last].ismaster=1;
    }
    return result;
}
}
namespace SndRuntime {
int PlayBankPatch(int bank,int patch,SNDPLAYOPTS* options)
{
    if (!sndgs.installed) return -10;
    options->timemult=std::max<unsigned short>(2048,std::min<unsigned short>(8192,options->timemult));
    if (ValidateBank(bank)<0) return -8;
    BANKHDR* header=sndgs.banklist[bank].phdr;
    if (patch<0 || patch>=header->numpatches) return -8;
    return PlayPatch(header,FindBankPatch(header,patch),bank,patch,*options);
}
}
extern "C" int SNDBANK_play(int bank,int patch,SNDPLAYOPTS* options) { return SndRuntime::PlayBankPatch(bank,patch,options); }
