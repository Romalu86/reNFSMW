#pragma once
#include "SndRuntime.hpp"

#include <cstddef>
#include <cstdint>

namespace SndRuntime {
struct ModuleBankRuntime;
struct ModuleRuntime;
struct ModuleGraph;
struct ModuleInstance {
    CListDNode ln;
    Snd::VariableTimerClient timerclient;
};
struct ModuleGraph {
    std::uint64_t fingerprint;
    unsigned int resourceBytes,instanceBytes;
    void (*construct)(void*,ModuleRuntime&,Csis::Class*);
    void (*update)(void*);
    void (*destroy)(void*);
    void (*subscribe)(void*,Csis::Class*);
    void (*unsubscribe)(void*,Csis::Class*);
    void (*stopPlayers)(void*);
    void (*releaseClasses)(void*);
    void (*remove)(void*);
};
struct ModuleInterface {
    unsigned int templateOffset;
    unsigned short systemCrc,interfaceCrc;
    const char* pString;
    Csis::ClassHandle resolvedHandle;
};
struct ModuleRuntime {
    int id;
    Csis::ClassHandle classHandle;
    Csis::ClassConstructorClient constructorClient;
    short curinstances,maxinstances;
    unsigned short numGlobals,numFunctions;
    unsigned char numPlayers,classDestructorPresent,classDataPresent,numClassControllers;
    const ModuleGraph* graph;
    const unsigned char* pdata;
    int datasize,destroydataoffset;
    CListDStack moduleInstance;
    ModuleBankRuntime* bank;
    ModuleInterface* interfaces;
    unsigned int interfaceCount;
};
struct ModuleBankRuntime {
    CListDNode ln;
    int modulebankhandle,sfxbhandle,midibhandle;
    unsigned char* image;
    unsigned int residentBytes;
    ModuleRuntime* modules;
    unsigned short nummodules;
    char* streamfilepath;
    int streamfileoffset;
};
const ModuleGraph* FindModuleGraph(const unsigned char*,unsigned int);
const unsigned char* ModuleResource(ModuleRuntime&,unsigned int,unsigned int);
void ResolveModuleClassHandle(ModuleRuntime&,unsigned int,Csis::ClassHandle&);
}

namespace AemsDef {
struct ClassDestructorSettings { Csis::ClassDestructorClient client;int triggered; };
struct ClassDestructorState { ClassDestructorSettings settings; };
struct ClassDataSettings { Csis::MemberDataClient client;unsigned char numOutputs,pad[3]; };
template<std::size_t N> struct ClassDataStorage { ClassDataSettings settings;int outputs[N]; };
struct CREATESETTINGS { int triggered; };
struct CREATESTATE { CREATESETTINGS settings; };
struct DESTROYSETTINGS {
    SndRuntime::ModuleRuntime* pModule;
    SndRuntime::ModuleInstance* pModuleInstance;
    Csis::Class* pClass;
};
struct DESTROYSTATE { DESTROYSETTINGS settings;int triggered; };
struct COUNTERSETTINGS { int minvalue,maxvalue,value;signed char direction;char pad[3]; };
struct COUNTERSTATE { COUNTERSETTINGS settings;int triggered,override; };
struct RANDOMSETTINGS { int minvalue,range,outputcurrent; };
struct RANDOMSTATE { RANDOMSETTINGS settings;int triggered; };
template<class Element,std::size_t N> struct RandomShuffleSettings {
    unsigned short inputoffset;
    unsigned char sizeofnumbersetentry;
    signed char avoidrepeat;
    int minvalue;
    unsigned short numbersetindex,range;
    int outputcurrent;
    Element numberset[N];
};
struct RANDOMSHUFFLEINPUTS { int triggered; };
template<class Element,std::size_t N> struct RandomShuffleStorage {
    RandomShuffleSettings<Element,N> settings;
    RANDOMSHUFFLEINPUTS inputs;
};
struct RANGETRIGSETTINGS {
    int tripgte,triplte,resetgte,resetlte;
    signed char hastripped,output;
    char pad[2];
};
struct RANGETRIGSTATE { RANGETRIGSETTINGS settings;int input; };
struct DELAYTRIGSETTINGS { float curtime;signed char output;char pad[3]; };
struct DELAYTRIGSTATE { DELAYTRIGSETTINGS settings;int triggered,delaytime; };
template<std::size_t N> struct StateGeneratorSettings {
    unsigned short inputoffset;
    unsigned char numinputs;
    char pad;
    int outputcurrent,outputvalue[N];
};
template<std::size_t N> struct StateGeneratorInputs { int triggered[N]; };
template<std::size_t N> struct StateGeneratorStorage {
    StateGeneratorSettings<N> settings;
    StateGeneratorInputs<N> inputs;
};
struct MERGETRIGSETTINGS { unsigned char numinputs;char pad[3]; };
template<std::size_t N> struct MergeTriggerStorage { MERGETRIGSETTINGS settings;int triggered[N]; };
struct ENVELOPESEGMENT { float duration,targetvalue; };
template<std::size_t N> struct EnvelopeSettings {
    unsigned short inputoffset;
    signed char prevcontrol;
    unsigned char cursegment;
    float segmentremaining,delta,outputvalue;
    unsigned char numsegments;
    char pad;
    short releasesegment;
    float initialvalue;
    ENVELOPESEGMENT segment[N];
};
struct ENVELOPEINPUTS { int control; };
template<std::size_t N> struct EnvelopeStorage { EnvelopeSettings<N> settings;ENVELOPEINPUTS inputs; };
struct TABLESETTINGS { const unsigned char* ptable;int previnputvalue,outputvalue; };
struct TABLESTATE { TABLESETTINGS settings;int inputvalue; };
template<std::size_t N> struct DelayLineSettings {
    unsigned short inputoffset,maxslots,inputslot,outputslot;
    int prevdelaytime,delayline[N];
};
struct DELAYLINEINPUTS { int inputvalue,delaytime; };
template<std::size_t N> struct DelayLineStorage { DelayLineSettings<N> settings;DELAYLINEINPUTS inputs; };
struct MUXSETTINGS { unsigned char numinputs;char pad[3]; };
template<std::size_t N> struct MultiplexerStorage { MUXSETTINGS settings;int control,inputvalue[N]; };
struct DEMUXSETTINGS { unsigned char numoutputs;char pad;short prevcontrol; };
struct DEMUXINPUTS { int control,value; };
template<std::size_t N> struct DemultiplexerOutputs { int value[N]; };
template<std::size_t N> struct DemultiplexerStorage { DEMUXSETTINGS settings;DEMUXINPUTS inputs;DemultiplexerOutputs<N> outputs; };
struct MAXSETTINGS { unsigned char numinputs;char pad[3]; };
template<std::size_t N> struct MaximumStorage { MAXSETTINGS settings;int input[N]; };
struct SCALESETTINGS { unsigned char numinputs;char pad[3];float scalereciprocal; };
template<std::size_t N> struct ScaleStorage { SCALESETTINGS settings;int input[N]; };
struct ADDSETTINGS { unsigned char numinputs;char pad[3]; };
template<std::size_t N> struct AdditionStorage { ADDSETTINGS settings;int input[N]; };
struct DIVIDESTATE { int inputa,inputb; };
struct ADD2STATE { int inputa,inputb; };
struct MULTIPLYSTATE { int inputa,inputb; };
struct SUBTRACTSTATE { int inputa,inputb; };
struct MIN2STATE { int inputa,inputb; };
struct MAX2STATE { int inputa,inputb; };
struct SCALE2SETTINGS { float scalereciprocal; };
struct SCALE2STATE { SCALE2SETTINGS settings;int inputa,inputb; };
struct ADDMAXSETTINGS { unsigned char numinputs;char pad[3];int maxvalue; };
template<std::size_t N> struct AdditionMaximumStorage { ADDMAXSETTINGS settings;int input[N]; };
struct SUBTRACTMINSETTINGS { int minvalue; };
struct SUBTRACTMINSTATE { SUBTRACTMINSETTINGS settings;int inputa,inputb; };
struct OSCILLATORSETTINGS { unsigned char waveform;char pad[3];float percentofcycle; };
struct OSCILLATORSTATE { OSCILLATORSETTINGS settings;int period,amplitude; };
struct RAMPSETTINGS { float currentvalue,delta;int prevtargetvalue,prevduration; };
struct RAMPSTATE { RAMPSETTINGS settings;int duration,scale,targetvalue; };
struct PLAYERINPUTSETTINGS { unsigned char type;char pad[3];int prevvalue; };
struct PLAYERINPUTSTATE { PLAYERINPUTSETTINGS settings;int value; };
struct PLAYEROUTPUTS { int timeleft,timecurr; };
struct PLAYERSETTINGS {
    SndRuntime::ModuleBankRuntime* pModuleBank;
    const unsigned char* psamplegroup;
    int handle;
    signed char prevplaycontrol[2];
    unsigned char numinputs,updateoutputs;
    signed char sampletype;
    char pad[3];
};
template<std::size_t N> struct PlayerStorage {
    PLAYERSETTINGS settings;
    int sampleselect,playcontrol;
    PLAYERINPUTSTATE inputs[N];
};
template<std::size_t N> struct PlayerOutputStorage {
    PLAYERSETTINGS settings;
    int sampleselect,playcontrol;
    PLAYERINPUTSTATE inputs[N];
    PLAYEROUTPUTS outputs;
};
struct ParameterClampDesc { int minVal,maxVal; };
struct ControlClassSettings { Csis::ClassHandle classHandle;Csis::Class* pClass;unsigned char clampParameters,numParameters;char pad[2]; };
template<std::size_t N> struct ControlClassInputs { int constructorTriggered,destructorTriggered,parameter[N]; };
template<std::size_t N> struct ControlClassStorage { ControlClassSettings settings;ControlClassInputs<N> inputs; };
template<std::size_t N> struct ClampedControlClassStorage { ControlClassSettings settings;ParameterClampDesc clamps[N];ControlClassInputs<N> inputs; };
}

namespace SndRuntime {
int UpdateModulePlayer(AemsDef::PLAYERSETTINGS&,int,int,AemsDef::PLAYERINPUTSTATE*,AemsDef::PLAYEROUTPUTS*);
void StopModulePlayer(AemsDef::PLAYERSETTINGS&);
void DestroyModuleInstance(AemsDef::DESTROYSTATE&);
}

#if defined(_M_IX86)
static_assert(sizeof(SndRuntime::ModuleInstance)==24,"Module instance fields");
static_assert(sizeof(AemsDef::ClassDestructorState)==20 && sizeof(AemsDef::ClassDataSettings)==20,"Module clients");
static_assert(sizeof(AemsDef::COUNTERSTATE)==24 && sizeof(AemsDef::RANDOMSTATE)==16,"Counter and random state");
static_assert(sizeof(AemsDef::RANGETRIGSTATE)==24 && sizeof(AemsDef::DELAYTRIGSTATE)==16,"Trigger state");
static_assert(sizeof(AemsDef::PLAYERSETTINGS)==20 && sizeof(AemsDef::PLAYERINPUTSTATE)==12 && sizeof(AemsDef::PLAYEROUTPUTS)==8,"Player state");
static_assert(sizeof(AemsDef::ControlClassSettings)==16 && sizeof(AemsDef::DESTROYSTATE)==16,"Class and destruction state");
#endif
