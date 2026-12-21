#include <VC71Round.h>
#include "SndModuleGraph.hpp"
#include <exception>
#include "SndBank.hpp"
#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/file.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <new>
#include <stdexcept>

namespace SndRuntime {
struct ModuleClassHandleBindings {
    static void InitializeResourceHandle(Csis::ClassHandle& handle,int key) { handle.mpPrivate=0;handle.mKey=key; }
    static void Copy(Csis::ClassHandle& destination,const Csis::ClassHandle& source) { destination.mpPrivate=source.mpPrivate;destination.mKey=source.mKey; }
};
}
namespace {
struct ModuleBankHeader {
    char id[4];
    unsigned char ver,veraimexmajor,veraimexminor,veraimexpatch,platform;
    char pad;
    unsigned short nummodules;
    int debugcrc,uniqueid,totalsize,residentsize,moduleoffset,sfxbankoffset,sfxbanksizepadded,midibankoffset,midibanksizepadded;
    int funcfixupoffset,staticdatafixupoffset,interfaceOffset,modulebankhandle,sfxbhandle,midibhandle;
    unsigned int streamfilepath;
    int streamfileoffset;
    unsigned int next,previous,ptweakheader;
};
struct ModuleResourceHeader {
    int id;
    unsigned int classHandle[2],constructorClient[4];
    short curinstances,maxinstances;
    unsigned short numGlobals,numFunctions;
    unsigned char numPlayers,classDestructorPresent,classDataPresent,numClassControllers;
    unsigned int pcode,pdata;
    int datasize,destroydataoffset;
    unsigned int moduleInstance;
};
struct ModuleInterfaceFixup { unsigned int target,identifier;unsigned char kind;char pad[3]; };
struct ModuleInterfacePlan { unsigned int templateOffset;unsigned short systemCrc,interfaceCrc;const char* pString;int initialKey; };
struct ModulePlan {
    ModuleResourceHeader header;
    const SndRuntime::ModuleGraph* graph;
    ModuleInterfacePlan interfaces[3];
    unsigned int interfaceCount;
};
struct SNDAEMS {
    CListDStack timerclient,modulebank;
    unsigned char streamchannels;
    signed char timerUpdatesSkipped;
    bool instreamsynctask,asyncloading;
    Snd::VariableTimerClient variabletimerclient;
    void (*logaddmodulebank)();
    void (*logremovemodulebank)();
};
SNDAEMS sndaems={};
unsigned int moduleHandleCounter;

template<class T> T ModuleValue(const unsigned char* bytes) { T value;std::memcpy(&value,bytes,sizeof value);return value; }
ModuleBankHeader ReadModuleBankHeader(const void* memory)
{
    const ModuleBankHeader header=ModuleValue<ModuleBankHeader>(static_cast<const unsigned char*>(memory));
    if (std::memcmp(header.id,"ABKC",4) || header.ver!=1 || !header.nummodules || header.nummodules>3 || header.residentsize<92 ||
        header.totalsize<header.residentsize || header.funcfixupoffset<header.residentsize || header.funcfixupoffset>header.totalsize)
        throw std::invalid_argument("Unsupported or truncated sound module bank");
    return header;
}
int NextModuleBankHandle()
{
    ++moduleHandleCounter;
    if (moduleHandleCounter>0x7FFFFFFFu) moduleHandleCounter=1;
    return static_cast<int>(moduleHandleCounter);
}
void* AllocateModuleMemory(int bytes)
{
    void* memory=SNDMEMI_allocz(bytes);
    if (!memory) throw std::bad_alloc();
    return memory;
}
char* CopyModuleFilename(const char* name)
{
    if (!name || !*name) return 0;
    const std::size_t length=std::strlen(name)+1;
    char* copy=static_cast<char*>(AllocateModuleMemory(static_cast<int>(length)));
    std::memcpy(copy,name,length);return copy;
}
class ModuleResidentArena {
    unsigned char* begin;
    unsigned int available,position;
public:
    ModuleResidentArena(unsigned char* base,unsigned int bytes):begin(base),available(bytes),position(0) {}
    template<class T> T* Reserve(unsigned int count=1)
    {
        position=(position+__alignof(T)-1)&~static_cast<unsigned int>(__alignof(T)-1);
        if (position>available || count>(available-position)/sizeof(T)) throw std::length_error("Sound module host metadata exceeds resident capacity");
        T* objects=reinterpret_cast<T*>(begin+position);position+=count*sizeof(T);return objects;
    }
};
SndRuntime::ModuleBankRuntime* ModuleBankFromNode(CListDNode* node)
{
    return reinterpret_cast<SndRuntime::ModuleBankRuntime*>(node);
}
SndRuntime::ModuleInstance* ModuleInstanceFromNode(CListDNode* node)
{
    return reinterpret_cast<SndRuntime::ModuleInstance*>(node);
}
void UpdateModuleTimers(void*)
{
    if (sndaems.instreamsynctask) { sndaems.timerUpdatesSkipped=static_cast<signed char>(static_cast<unsigned char>(sndaems.timerUpdatesSkipped)+1u);return; }
    for (CListDNode* node=sndaems.timerclient.GetHead();node;)
    {
        CListDNode* next=node->GetNext();
        Snd::VariableTimerClient* client=reinterpret_cast<Snd::VariableTimerClient*>(node);
        client->pClientFunc(client->pClientData);node=next;
    }
}
void SNDAEMSI_CreateModuleInstance(Csis::Class* owner,Csis::Parameter*,void* client)
{
    SndRuntime::ModuleRuntime& module=*static_cast<SndRuntime::ModuleRuntime*>(client);
    SNDSYS_entercritical();
    if (module.curinstances>=module.maxinstances) { SNDSYS_leavecritical();return; }
    void* memory=SNDMEMI_allocz(module.datasize);
    if (!memory) { SNDSYS_leavecritical();return; }
    module.graph->construct(memory,module,owner);
    SndRuntime::ModuleInstance* instance=static_cast<SndRuntime::ModuleInstance*>(memory);
    module.moduleInstance.Push(&instance->ln);sndaems.timerclient.Push(&instance->timerclient.ln);
    module.graph->subscribe(memory,owner);++module.curinstances;SNDSYS_leavecritical();
}
int StopModuleBanks()
{
    if (!sndgs.installed) return -10;
    SNDSYS_entercritical();
    for (CListDNode* node=sndaems.modulebank.GetHead();node;node=node->GetNext())
    {
        SndRuntime::ModuleBankRuntime& bank=*ModuleBankFromNode(node);
        for (unsigned int i=0;i<bank.nummodules;++i)
        {
            SndRuntime::ModuleRuntime& module=bank.modules[i];
            for (CListDNode* item=module.moduleInstance.GetHead();item;)
            { CListDNode* next=item->GetNext();module.graph->remove(ModuleInstanceFromNode(item));item=next; }
        }
    }
    SNDSYS_leavecritical();return 0;
}
void RestoreModuleBanks()
{
    SNDSYS_entercritical();
    while (sndaems.modulebank.GetHead()) SNDAEMS_removemodulebank(ModuleBankFromNode(sndaems.modulebank.GetHead())->modulebankhandle);
    SNDSYS_leavecritical();
}
SndRuntime::ModuleBankRuntime* RegisterModuleBank(unsigned char* resident,const ModuleBankHeader& header,const unsigned char* fixups,const char* streamname,int streamoffset,int handle,int patchbank,int midibank)
{
    ModulePlan plans[3]={};unsigned int record=header.moduleoffset,firstData=header.residentsize;
    for (unsigned int i=0;i<header.nummodules;++i)
    {
        if (record>static_cast<unsigned int>(header.residentsize) || sizeof(ModuleResourceHeader)>header.residentsize-record) throw std::invalid_argument("Truncated sound module descriptor");
        ModulePlan& plan=plans[i];plan.header=ModuleValue<ModuleResourceHeader>(resident+record);
        const ModuleResourceHeader& module=plan.header;
        if (module.numGlobals || module.numFunctions || !module.classDestructorPresent || !module.classDataPresent || module.datasize<16 || module.destroydataoffset!=module.datasize-16 ||
            module.pdata>static_cast<unsigned int>(header.residentsize) || static_cast<unsigned>(module.datasize)>static_cast<unsigned>(header.residentsize)-module.pdata)
            throw std::invalid_argument("Sound module state layout is outside supplied graph family");
        firstData=std::min(firstData,module.pdata);
        record+=sizeof(ModuleResourceHeader)+4u*(module.numPlayers+module.numClassControllers);
    }
    for (unsigned int i=0;i<header.nummodules;++i)
    {
        ModulePlan& plan=plans[i];unsigned int end=firstData;
        for (unsigned int j=0;j<header.nummodules;++j) if (plans[j].header.pcode>plan.header.pcode) end=std::min(end,plans[j].header.pcode);
        if (plan.header.pcode>=end) throw std::invalid_argument("Sound module graph extent is invalid");
        plan.graph=SndRuntime::FindModuleGraph(resident+plan.header.pcode,end-plan.header.pcode);
        if (!plan.graph || plan.graph->instanceBytes!=static_cast<unsigned int>(plan.header.datasize)) throw std::invalid_argument("Sound module graph is not provided by this resource family");
    }
    struct Tail
    {
        static const unsigned char* Get(const ModuleBankHeader& header,const unsigned char* fixups,unsigned int offset,unsigned int bytes)
        {
            if (offset<static_cast<unsigned int>(header.funcfixupoffset) || offset>static_cast<unsigned int>(header.totalsize) || bytes>header.totalsize-offset) throw std::invalid_argument("Truncated sound module interface table");
            return fixups+offset-header.funcfixupoffset;
        }
    };
    const unsigned int interfaces=ModuleValue<unsigned int>(Tail::Get(header,fixups,header.interfaceOffset,4));
    if (interfaces>3) throw std::invalid_argument("Sound module interface set exceeds supplied resource family");
    for (unsigned int i=0;i<interfaces;++i)
    {
        const ModuleInterfaceFixup fixup=ModuleValue<ModuleInterfaceFixup>(Tail::Get(header,fixups,header.interfaceOffset+4+sizeof(ModuleInterfaceFixup)*i,sizeof(ModuleInterfaceFixup)));
        if (fixup.kind!=1) throw std::invalid_argument("Sound module uses an unresolved interface kind");
        const unsigned char* identifier=Tail::Get(header,fixups,fixup.identifier,4);
        unsigned int moduleRecord=header.moduleoffset;bool found=false;
        for (unsigned int j=0;j<header.nummodules;++j)
        {
            ModulePlan& plan=plans[j];const ModuleResourceHeader& module=plan.header;unsigned int offset;
            if (fixup.target==moduleRecord+4) offset=std::numeric_limits<unsigned int>::max();
            else if (fixup.target>=module.pdata && fixup.target<module.pdata+module.datasize) offset=fixup.target-module.pdata;
            else { moduleRecord+=sizeof(ModuleResourceHeader)+4u*(module.numPlayers+module.numClassControllers);continue; }
            const char* name=reinterpret_cast<const char*>(Tail::Get(header,fixups,fixup.identifier+4,1));
            if (!std::memchr(name,0,header.totalsize-fixup.identifier-4)) throw std::invalid_argument("Sound module interface name is not terminated");
            if (fixup.target>static_cast<unsigned int>(header.residentsize)-8 || ModuleValue<unsigned int>(resident+fixup.target)!=0) throw std::invalid_argument("Sound module contains an unresolved class pointer");
            const ModuleInterfacePlan interfacePlan={offset,ModuleValue<unsigned short>(identifier),ModuleValue<unsigned short>(identifier+2),name,ModuleValue<int>(resident+fixup.target+4)};
            plan.interfaces[plan.interfaceCount++]=interfacePlan;found=true;break;
        }
        if (!found) throw std::invalid_argument("Sound module interface has no typed owner");
    }
    ModuleResidentArena arena(resident,firstData);
    SndRuntime::ModuleBankRuntime* bank=arena.Reserve<SndRuntime::ModuleBankRuntime>();SndRuntime::ModuleRuntime* modules=arena.Reserve<SndRuntime::ModuleRuntime>(header.nummodules);
    SndRuntime::ModuleInterface* moduleInterfaces[3];
    for (unsigned int i=0;i<header.nummodules;++i) moduleInterfaces[i]=arena.Reserve<SndRuntime::ModuleInterface>(plans[i].interfaceCount);
    SNDSYS_entercritical();
    new(bank) SndRuntime::ModuleBankRuntime();
    bank->modulebankhandle=handle;bank->sfxbhandle=patchbank;bank->midibhandle=midibank;bank->image=resident;bank->residentBytes=header.residentsize;
    bank->modules=modules;bank->nummodules=header.nummodules;bank->streamfilepath=CopyModuleFilename(streamname);bank->streamfileoffset=streamoffset;
    for (unsigned int i=0;i<header.nummodules;++i)
    {
        const ModulePlan& plan=plans[i];SndRuntime::ModuleRuntime& module=*new(modules+i) SndRuntime::ModuleRuntime();
        module.constructorClient.reserved[0]=module.constructorClient.reserved[1]=0;
        module.curinstances=0;module.numGlobals=0;module.numFunctions=0;
        module.id=plan.header.id;module.maxinstances=plan.header.maxinstances;module.numPlayers=plan.header.numPlayers;
        module.classDestructorPresent=plan.header.classDestructorPresent;module.classDataPresent=plan.header.classDataPresent;module.numClassControllers=plan.header.numClassControllers;
        module.graph=plan.graph;module.pdata=resident+plan.header.pdata;module.datasize=plan.header.datasize;module.destroydataoffset=plan.header.destroydataoffset;
        module.bank=bank;module.interfaces=moduleInterfaces[i];module.interfaceCount=plan.interfaceCount;module.moduleInstance.Reset();
        for (unsigned int j=0;j<plan.interfaceCount;++j)
        {
            SndRuntime::ModuleInterface& target=*new(module.interfaces+j) SndRuntime::ModuleInterface();
            const ModuleInterfacePlan& original=plan.interfaces[j];
            target.templateOffset=original.templateOffset;target.systemCrc=original.systemCrc;target.interfaceCrc=original.interfaceCrc;target.pString=original.pString;
            const unsigned int bytes=static_cast<unsigned int>(std::strlen(target.pString))+1;
            char* name=arena.Reserve<char>(bytes);std::memcpy(name,target.pString,bytes);target.pString=name;
            SndRuntime::ModuleClassHandleBindings::InitializeResourceHandle(target.resolvedHandle,original.initialKey);
            const Csis::InterfaceId identifier={target.pString,target.systemCrc,target.interfaceCrc};target.resolvedHandle.SetFast(&identifier);
        }
        SndRuntime::ResolveModuleClassHandle(module,std::numeric_limits<unsigned int>::max(),module.classHandle);
        module.constructorClient.pClientFunc=SNDAEMSI_CreateModuleInstance;module.constructorClient.pClientData=&module;
    }
    sndgs.aemsrestore=RestoreModuleBanks;sndgs.aemsstopmodulebanks=StopModuleBanks;
    const bool first=sndaems.modulebank.GetHead()==0;sndaems.modulebank.Push(&bank->ln);
    for (unsigned int i=0;i<bank->nummodules;++i) Csis::Class::SubscribeConstructorFast(&bank->modules[i].classHandle,&bank->modules[i].constructorClient);
    if (first)
    {
        sndaems.variabletimerclient.pClientFunc=UpdateModuleTimers;sndaems.variabletimerclient.pClientData=0;
        SndRuntime::variableTimerClients.Push(&sndaems.variabletimerclient.ln);
    }
    SNDSYS_leavecritical();return bank;
}
}
namespace SndRuntime {
const unsigned char* ModuleResource(ModuleRuntime& module,unsigned int offset,unsigned int bytes)
{
    if (offset>module.bank->residentBytes || bytes>module.bank->residentBytes-offset) throw std::invalid_argument("Truncated sound module resource");
    return module.bank->image+offset;
}
void ResolveModuleClassHandle(ModuleRuntime& module,unsigned int offset,Csis::ClassHandle& handle)
{
    for (unsigned int i=0;i<module.interfaceCount;++i)
    {
        const ModuleInterface& entry=module.interfaces[i];if (entry.templateOffset!=offset) continue;
        ModuleClassHandleBindings::Copy(handle,entry.resolvedHandle);return;
    }
    throw std::invalid_argument("Sound module class interface is missing");
}
void DestroyModuleInstance(AemsDef::DESTROYSTATE& state)
{
    if (!state.triggered) return;
    ModuleRuntime& module=*state.settings.pModule;ModuleInstance* instance=state.settings.pModuleInstance;
    module.moduleInstance.Remove(&instance->ln);sndaems.timerclient.Remove(&instance->timerclient.ln);
    module.graph->unsubscribe(instance,state.settings.pClass);module.graph->stopPlayers(instance);module.graph->releaseClasses(instance);
    --module.curinstances;module.graph->destroy(instance);SNDMEMI_free(instance);
}
}
extern "C" int SNDAEMS_removemodulebank(int handle)
{
    if (!sndgs.installed) return -10;
    if (sndaems.logremovemodulebank) sndaems.logremovemodulebank();
    SNDSYS_entercritical();SndRuntime::ModuleBankRuntime* bank=0;
    for (CListDNode* node=sndaems.modulebank.GetHead();node;node=node->GetNext()) { SndRuntime::ModuleBankRuntime* candidate=ModuleBankFromNode(node);if (candidate->modulebankhandle==handle) { bank=candidate;break; } }
    if (!bank) { SNDSYS_leavecritical();return -8; }
    for (unsigned int i=0;i<bank->nummodules;++i)
    {
        SndRuntime::ModuleRuntime& module=bank->modules[i];Csis::Class::UnsubscribeConstructorFast(&module.classHandle,&module.constructorClient);
        for (CListDNode* node=module.moduleInstance.GetHead();node;) { CListDNode* next=node->GetNext();module.graph->remove(ModuleInstanceFromNode(node));node=next; }
    }
    if (bank->streamfilepath) SNDMEMI_free(bank->streamfilepath);
    if (bank->sfxbhandle>=0) SNDBANK_remove(bank->sfxbhandle);
    if (bank->midibhandle>=0) SNDBANK_remove(bank->midibhandle);
    sndaems.modulebank.Remove(&bank->ln);
    if (!sndaems.modulebank.GetHead()) SndRuntime::variableTimerClients.Remove(&sndaems.variabletimerclient.ln);
    for (unsigned int i=0;i<bank->nummodules;++i) bank->modules[i].~ModuleRuntime();
    bank->~ModuleBankRuntime();SNDSYS_leavecritical();return 0;
}
#if defined(_M_IX86)
static_assert(sizeof(ModuleBankHeader)==92 && sizeof(ModuleResourceHeader)==60 && sizeof(ModuleInterfaceFixup)==12,"Sound module resource records");
#endif

namespace {
int ClampSoundParameter(int value,int minimum,int maximum) { return std::max(minimum,std::min(maximum,value)); }
void SetModulePlayOption(SNDPLAYOPTS& options,unsigned char type,int value)
{
    switch (type)
    {
    case 0: options.pitchmult=static_cast<unsigned short>(ClampSoundParameter(value,0,65535));break;
    case 1: options.timemult=static_cast<unsigned short>(ClampSoundParameter(value,2048,8192));break;
    case 2: options.vol=static_cast<signed char>(ClampSoundParameter(value,0,32767)>>8);break;
    case 3: options.azimuth=static_cast<unsigned short>(value);break;
    case 4: options.elevation=static_cast<short>(ClampSoundParameter(value,-16384,16383));break;
    case 5: options.fxlevel0=static_cast<signed char>(ClampSoundParameter(value,0,32767)>>8);break;
    case 6: options.lowpasscutoff=static_cast<unsigned short>(ClampSoundParameter(value,0,65535));break;
    case 7: options.highpasscutoff=static_cast<unsigned short>(ClampSoundParameter(value,0,65535));break;
    case 8: options.drylevel=static_cast<signed char>(ClampSoundParameter(value,0,32767)>>8);break;
    case 9: case 10: case 11: break;
    default: throw std::invalid_argument("Sound module player input type is invalid");
    }
}
void SetModuleVoiceInput(int voice,unsigned char type,int value)
{
    CHANPUB& owner=sndgs.chan[voice];
    switch (type)
    {
    case 0: owner.finalpitch=static_cast<unsigned short>(ClampSoundParameter(value,0,65535));SndRuntime::UpdateVoicePitch(voice);break;
    case 1:
        value=ClampSoundParameter(value,2048,8192);owner.timemult=static_cast<unsigned short>(value);
        for (int i=0;i<SndRuntime::platformVoices[voice].group.count;++i) SndRuntime::SetMixerTimeMultiplier(SndRuntime::platformVoices[voice].group.voices[i],value);
        break;
    case 2:
        owner.programmedVol=static_cast<float>(static_cast<double>(ClampSoundParameter(value,0,32767))*3.0518509447574615e-05f);
        owner.finalvol=static_cast<float>(static_cast<double>(owner.programmedVol)*SndRuntime::masterLevel);
        for (int i=0;i<owner.numchan;++i)
        {
            CHANPUB& channel=sndgs.chan[owner.voices[i]];channel.programmedVol=owner.programmedVol;channel.finalvol=owner.finalvol;
            SndRuntime::UpdateVoiceVolume(owner.voices[i]);
        }
        break;
    case 3: if (owner.numchan==1) { owner.azimuth=static_cast<unsigned short>(value);SndRuntime::UpdateVoicePan(voice); }break;
    case 4: owner.elevation=static_cast<short>(ClampSoundParameter(value,-16384,16383));SndRuntime::UpdateVoicePan(voice);break;
    case 5:
        owner.progfxlevel=static_cast<signed char>(ClampSoundParameter(value,0,32767)>>8);
        owner.pFxVolume[0].fxLevel=static_cast<float>(static_cast<double>(owner.progfxlevel)*0.007874015718698502f);
        SndRuntime::UpdateVoiceWetGain(voice,0);break;
    case 6:
        for (int i=0;i<SndRuntime::platformVoices[voice].group.count;++i)
            SndRuntime::SetMixerLowpass(SndRuntime::platformVoices[voice].group.voices[i],static_cast<float>(static_cast<double>(ClampSoundParameter(value,0,65535))/(sndgs.sso.set.outputrate*0.5)));
        break;
    case 7:
        for (int i=0;i<SndRuntime::platformVoices[voice].group.count;++i) SndRuntime::SetMixerHighpass(SndRuntime::platformVoices[voice].group.voices[i],ClampSoundParameter(value,0,65535));
        break;
    case 8:
        for (int i=0;i<owner.numchan;++i) { sndgs.chan[owner.voices[i]].drylevel=static_cast<signed char>(ClampSoundParameter(value,0,32767)>>8);SndRuntime::UpdateVoiceDryGain(owner.voices[i]); }
        break;
    case 9: case 10: case 11: break;
    default: throw std::invalid_argument("Sound module player input type is invalid");
    }
}
void ResetModulePlayer(AemsDef::PLAYERSETTINGS& player,AemsDef::PLAYEROUTPUTS* outputs)
{
    player.sampletype=-1;if (outputs) { outputs->timeleft=0;outputs->timecurr=0; }
}
int RefreshModulePlayer(AemsDef::PLAYERSETTINGS& player,AemsDef::PLAYERINPUTSTATE* inputs,AemsDef::PLAYEROUTPUTS* outputs)
{
    const int voice=SndRuntime::GetVoiceIndex(player.handle);
    if (voice<0) { ResetModulePlayer(player,outputs);return 0; }
    for (unsigned int i=0;i<player.numinputs;++i)
    {
        AemsDef::PLAYERINPUTSTATE& input=inputs[i];
        if (input.value!=input.settings.prevvalue) { SetModuleVoiceInput(voice,input.settings.type,input.value);input.settings.prevvalue=input.value; }
    }
    if (outputs)
    {
        const CHANPUB& channel=sndgs.chan[voice];
        const float milliseconds=static_cast<float>(1000.0/channel.samplerate);
        const int frame=SndRuntime::MixerVoicePosition(voice);
        outputs->timecurr=static_cast<int>(::VC71LRint(static_cast<float>(static_cast<double>(frame)*milliseconds)));
        if (channel.sustainend>0) outputs->timeleft=0;
        else
        {
            const unsigned int remaining=channel.frames-static_cast<unsigned int>(frame);
            outputs->timeleft=static_cast<int>(::VC71LRint(static_cast<float>(static_cast<double>(remaining)*milliseconds)));
        }
    }
    return 1;
}
void ResumeModulePlayer(AemsDef::PLAYERSETTINGS& player,AemsDef::PLAYERINPUTSTATE* inputs)
{
    const int voice=SndRuntime::GetVoiceIndex(player.handle);if (voice<0) return;
    int pitch=4096,volume=32767;
    for (unsigned int i=0;i<player.numinputs;++i)
    {
        AemsDef::PLAYERINPUTSTATE& input=inputs[i];
        if (input.settings.type==0) { pitch=input.value;input.settings.prevvalue=input.value; }
        else if (input.settings.type==2) { volume=input.value;input.settings.prevvalue=input.value; }
    }
    SetModuleVoiceInput(voice,0,pitch);SetModuleVoiceInput(voice,2,volume);
}
}
namespace SndRuntime {
void StopModulePlayer(AemsDef::PLAYERSETTINGS& player)
{
    if (player.sampletype!=0) throw std::invalid_argument("Sound module sample kind has no original PC player");
    SNDstop(player.handle);
}
int UpdateModulePlayer(AemsDef::PLAYERSETTINGS& player,int select,int control,AemsDef::PLAYERINPUTSTATE* inputs,AemsDef::PLAYEROUTPUTS* outputs)
{
    const int next=ClampSoundParameter(control,0,2);
    if (next!=player.prevplaycontrol[0])
    {
        if (next==0)
        {
            if (player.sampletype>=0) { StopModulePlayer(player);ResetModulePlayer(player,outputs); }
        }
        else if (next==1)
        {
            if (player.sampletype>=0) ResumeModulePlayer(player,inputs);
            else if (!(player.prevplaycontrol[0]==2 && player.prevplaycontrol[1]==1))
            {
                const int count=ModuleValue<int>(player.psamplegroup);
                if (count<=0) throw std::invalid_argument("Sound module sample group is empty");
                select=std::max(0,std::min(count-1,select));
                const unsigned char* sample=player.psamplegroup+4+select*12;
                player.sampletype=static_cast<signed char>(*sample);
                if (player.sampletype!=0) throw std::invalid_argument("Sound module sample kind has no original PC player");
                SNDPLAYOPTS options;SNDplaysetdef(&options);options.fxlevel0=0;
                for (unsigned int i=0;i<player.numinputs;++i) { SetModulePlayOption(options,inputs[i].settings.type,inputs[i].value);inputs[i].settings.prevvalue=inputs[i].value; }
                const int patch=ModuleValue<int>(sample+4);
                player.handle=PlayBankPatch(player.pModuleBank->sfxbhandle,patch,&options);
                if (player.handle<0) ResetModulePlayer(player,outputs);
            }
        }
        else if (player.sampletype>=0) { SNDvol(player.handle,0);SNDpitchmult(player.handle,0); }
        player.prevplaycontrol[1]=player.prevplaycontrol[0];player.prevplaycontrol[0]=static_cast<signed char>(next);
    }
    int result=next;
    if (next==1 && player.sampletype>=0) result=RefreshModulePlayer(player,inputs,outputs);
    return player.sampletype<0 ? 0 : result;
}
}

namespace {
struct ModuleMemoryLoad {
    ModuleBankHeader header;
    unsigned char* original;
    unsigned char* resident;
    void* (*malloccb)(int);
    char* streamfilename;
    int streamfileoffset,modulebankhandle,patchbankhandle,midibankhandle;
    bool patchloaded,midiloaded;
};
struct ModuleFileLoad {
    ModuleBankHeader header;
    unsigned char* resident;
    void* (*malloccb)(int);
    char *filename,*streamfilename;
    unsigned char* ploadbuf;
    int loadbufsize,stage,currentpriority,streamfileoffset,fileoffset,fileop,fhandle,modulebankhandle,patchbankhandle,midibankhandle;
    signed char lasterror;
};
ModuleMemoryLoad memoryLoad={};
ModuleFileLoad fileLoad={};
}
int SNDAEMSalmbpriority=100;
extern "C" int SNDBANK_asyncload(const char*,int,void*,int,void* (*)(int)) { return -15; }
extern "C" int SNDBANK_asyncloaddone() { return -15; }
namespace {
void SetModuleWireHandle(unsigned char* image,std::size_t offset,int value) { std::memcpy(image+offset,&value,sizeof value); }
void UpdateModuleMemoryLoad()
{
    ModuleMemoryLoad& load=memoryLoad;
    if (!load.patchloaded)
    {
        if (load.patchbankhandle<0)
        {
            if (load.header.sfxbankoffset) SndRuntime::AddBank(&load.patchbankhandle,load.original+load.header.sfxbankoffset);
            else load.patchloaded=true;
        }
        if (load.patchbankhandle>=0 && !load.patchloaded)
        {
            void* bank=load.malloccb(SndRuntime::BankStorageBytes(load.patchbankhandle));
            if (!bank) throw std::bad_alloc();
            SndRuntime::MoveBankStorage(bank,load.patchbankhandle);load.patchloaded=true;
        }
    }
    if (!load.midiloaded)
    {
        if (load.midibankhandle<0)
        {
            if (load.header.midibankoffset) SndRuntime::AddBank(&load.midibankhandle,load.original+load.header.midibankoffset);
            else load.midiloaded=true;
        }
        if (load.midibankhandle>=0 && !load.midiloaded)
        {
            void* bank=load.malloccb(SndRuntime::BankStorageBytes(load.midibankhandle));
            if (!bank) throw std::bad_alloc();
            SndRuntime::MoveBankStorage(bank,load.midibankhandle);load.midiloaded=true;
        }
    }
    if (!load.patchloaded || !load.midiloaded) return;
    SndRuntime::RemoveService(UpdateModuleMemoryLoad);SNDSYS_entercritical();
    RegisterModuleBank(load.resident,load.header,load.original+load.header.funcfixupoffset,load.streamfilename,load.streamfileoffset,load.modulebankhandle,load.patchbankhandle,load.midibankhandle);
    if (load.streamfilename) SNDMEMI_free(load.streamfilename);
    load.streamfilename=0;sndaems.asyncloading=false;SNDSYS_leavecritical();
}
void UpdateModuleFileLoad();
void AbortModuleFileLoad()
{
    SNDSYS_entercritical();SNDMEMI_free(fileLoad.filename);fileLoad.filename=0;
    if (fileLoad.streamfilename) SNDMEMI_free(fileLoad.streamfilename);
    fileLoad.streamfilename=0;SNDSYS_leavecritical();SndRuntime::RemoveService(UpdateModuleFileLoad);sndaems.asyncloading=false;
}
void UpdateModuleFileLoad()
{
    ModuleFileLoad& load=fileLoad;
    if (load.stage==0)
    {
        const int status=FILESYS_opstatus(load.fileop);
        if (status==1)
        {
            load.fhandle=FILESYS_completeop(load.fileop);
            load.fileop=FILESYS_read(load.fhandle,load.fileoffset,load.ploadbuf,sizeof(ModuleBankHeader),load.currentpriority,0);load.stage=1;
        }
        else if (status==0) return;
        else { FILESYS_completeop(load.fileop);load.lasterror=-19;AbortModuleFileLoad();return; }
    }
    if (load.stage==1)
    {
        if (FILESYS_opstatus(load.fileop)!=1) return;
        FILESYS_completeop(load.fileop);load.header=ReadModuleBankHeader(load.ploadbuf);
        load.resident=static_cast<unsigned char*>(load.malloccb(load.header.residentsize));if (!load.resident) throw std::bad_alloc();
        load.fileop=FILESYS_read(load.fhandle,load.fileoffset,load.resident,load.header.residentsize,load.currentpriority,0);load.stage=2;
    }
    if (load.stage==2)
    {
        if (FILESYS_opstatus(load.fileop)!=1) return;
        FILESYS_completeop(load.fileop);load.stage=3;
    }
    if (load.stage==3)
    {
        if (load.header.sfxbankoffset)
        {
            load.patchbankhandle=SNDBANK_asyncload(load.filename,load.fileoffset+load.header.sfxbankoffset,load.ploadbuf,load.loadbufsize,load.malloccb);load.stage=4;
        }
        else load.stage=5;
    }
    if (load.stage==4)
    {
        if (SNDBANK_asyncloaddone()<=0) return;
        load.stage=5;
    }
    if (load.stage==5)
    {
        if (load.header.midibankoffset)
        {
            load.midibankhandle=SNDBANK_asyncload(load.filename,load.fileoffset+load.header.midibankoffset,load.ploadbuf,load.loadbufsize,load.malloccb);load.stage=6;
        }
        else load.stage=7;
    }
    if (load.stage==6)
    {
        if (SNDBANK_asyncloaddone()<=0) return;
        load.stage=7;
    }
    if (load.stage==7)
    {
        const int bytes=load.header.totalsize-load.header.funcfixupoffset;
        if (bytes>load.loadbufsize) throw std::length_error("Sound module fixup data exceeds caller load buffer");
        load.fileop=FILESYS_read(load.fhandle,load.fileoffset+load.header.funcfixupoffset,load.ploadbuf,bytes,load.currentpriority,0);load.stage=8;
    }
    if (load.stage==8)
    {
        if (FILESYS_opstatus(load.fileop)!=1) return;
        FILESYS_completeop(load.fileop);load.fileop=FILESYS_close(load.fhandle,load.currentpriority,0);
        SNDSYS_entercritical();
        RegisterModuleBank(load.resident,load.header,load.ploadbuf,load.streamfilename,load.streamfileoffset,load.modulebankhandle,load.patchbankhandle,load.midibankhandle);
        SNDMEMI_free(load.filename);load.filename=0;
        if (load.streamfilename) SNDMEMI_free(load.streamfilename);
        load.streamfilename=0;SNDSYS_leavecritical();load.stage=9;
    }
    if (load.stage==9)
    {
        if (FILESYS_opstatus(load.fileop)!=1) return;
        FILESYS_completeop(load.fileop);SndRuntime::RemoveService(UpdateModuleFileLoad);sndaems.asyncloading=false;
    }
}
}
extern "C" int PcSndLoadModuleBankMemory(void* memory,const char* streamname,int streamoffset,void* (*allocate)(void*,int,int))
{
    if (!sndgs.installed) return -10;
    unsigned char* original=static_cast<unsigned char*>(memory);const ModuleBankHeader header=ReadModuleBankHeader(memory);
    if (sndaems.logaddmodulebank) sndaems.logaddmodulebank();
    const int handle=NextModuleBankHandle();SetModuleWireHandle(original,offsetof(ModuleBankHeader,modulebankhandle),handle);
    int patchbank=-1,midibank=-1,patchClass=0,midiClass=0;
    if (header.sfxbankoffset)
    {
        patchClass=SndRuntime::AddBank(&patchbank,original+header.sfxbankoffset);
        SetModuleWireHandle(original,offsetof(ModuleBankHeader,sfxbhandle),patchbank);
        if (patchClass<0) return patchClass;
    }
    if (header.midibankoffset)
    {
        midiClass=SndRuntime::AddBank(&midibank,original+header.midibankoffset);
        SetModuleWireHandle(original,offsetof(ModuleBankHeader,midibhandle),midibank);
        if (midiClass<0) { if (patchClass>0) SNDBANK_remove(patchbank);return midiClass; }
    }
    const int patchBytes=patchClass==7 ? SndRuntime::BankStorageBytes(patchbank) : header.sfxbanksizepadded;
    const int midiBytes=midiClass==7 ? SndRuntime::BankStorageBytes(midibank) : header.midibanksizepadded;
    const int needed=header.residentsize+patchBytes+midiBytes;
    unsigned char* resident=static_cast<unsigned char*>(allocate(memory,needed,header.totalsize));
    if (!resident) { if (patchClass>0) SNDBANK_remove(patchbank);if (midiClass>0) SNDBANK_remove(midibank);return -6; }
    if (resident!=original)
    {
        std::memcpy(resident,original,header.residentsize);
        if (patchClass>0) SndRuntime::MoveBankStorage(resident+header.residentsize,patchbank);
    }
    if (midiClass>0 && (resident!=original || patchClass==7)) SndRuntime::MoveBankStorage(resident+header.residentsize+patchBytes,midibank);
    RegisterModuleBank(resident,header,original+header.funcfixupoffset,streamname,streamoffset,handle,patchbank,midibank);
    return handle;
}
extern "C" int SNDAEMS_asyncloadmodulebankmem(void* memory,const char* streamname,int streamoffset,void* (*allocate)(int))
{
    if (!sndgs.installed) return -10;
    sndaems.asyncloading=true;
    ModuleMemoryLoad& load=memoryLoad;load=ModuleMemoryLoad();load.header=ReadModuleBankHeader(memory);load.original=static_cast<unsigned char*>(memory);load.malloccb=allocate;
    SNDSYS_entercritical();load.streamfilename=CopyModuleFilename(streamname);load.streamfileoffset=streamoffset;SNDSYS_leavecritical();
    load.patchbankhandle=-1;load.midibankhandle=-1;
    load.resident=static_cast<unsigned char*>(allocate(load.header.residentsize));
    if (!load.resident) { std::terminate(); }
    std::memcpy(load.resident,memory,load.header.residentsize);load.modulebankhandle=NextModuleBankHandle();
    SetModuleWireHandle(load.resident,offsetof(ModuleBankHeader,modulebankhandle),load.modulebankhandle);
    SndRuntime::AddService(UpdateModuleMemoryLoad);UpdateModuleMemoryLoad();return load.modulebankhandle;
}
extern "C" int SNDAEMS_asyncloadmodulebankmemdone()
{
    if (!sndgs.installed) return -10;
    return sndaems.asyncloading ? 0 : 1;
}
extern "C" int SNDAEMS_asyncloadmodulebank(const char* filename,int fileoffset,const char* streamname,int streamoffset,void* buffer,int bytes,void* (*allocate)(int))
{
    if (!sndgs.installed) return -10;
    if (bytes<static_cast<int>(sizeof(ModuleBankHeader))) { std::terminate(); }
    sndaems.asyncloading=true;
    ModuleFileLoad& load=fileLoad;load=ModuleFileLoad();load.ploadbuf=static_cast<unsigned char*>(buffer);load.loadbufsize=bytes;load.malloccb=allocate;
    SNDSYS_entercritical();load.filename=CopyModuleFilename(filename);load.streamfilename=CopyModuleFilename(streamname);load.fileoffset=fileoffset;load.streamfileoffset=streamoffset;SNDSYS_leavecritical();
    load.patchbankhandle=-1;load.midibankhandle=-1;load.currentpriority=SNDAEMSalmbpriority;load.modulebankhandle=NextModuleBankHandle();
    load.fileop=FILESYS_open(filename,1,load.currentpriority,0);
    SndRuntime::AddService(UpdateModuleFileLoad);UpdateModuleFileLoad();return sndaems.asyncloading ? load.modulebankhandle : load.lasterror;
}
extern "C" int SNDAEMS_asyncloadmodulebankdone()
{
    if (!sndgs.installed) return -10;
    return sndaems.asyncloading ? 0 : (fileLoad.lasterror ? fileLoad.lasterror : 1);
}
