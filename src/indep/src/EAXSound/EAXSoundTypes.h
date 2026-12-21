#pragma once
enum eMasterMixChannel { eMASTER_VOL=0, eSPEECH_VOL=1, eMUSIC_VOL=2, eFEMUSIC_VOL=3, eSFX_VOL=4, eENGINE_VOL=5, eTIRE_VOL=6, eAMBIENT_VOL=7, eSPEED_VOL=8, eCOLLISION_VOL=9 };
#include "../../libs/support/utility/UStandard.h"
#include "../../libs/support/utility/UTLVector.h"
#include "AudioMemBase.hpp"
#include "../misc/Timer.hpp"
#include "../generated/attribsys/classes/speech.h"
#include "../../bware/inc/bMath.hpp"
#include "../Sim/SimSurface.h"
enum Gear;
namespace Sound {
enum WheelConfig { EAX4WD_FL=0,EAX4WD_FR=1,EAX4WD_RR=2,EAX4WD_RL=3 };
enum ControlSource { CONTROL_NONE=0,CONTROL_HUMAN=1,CONTROL_AI=2,CONTROL_NIS=3,CONTROL_ONLINE=4 };
enum Context { CONTEXT_PLAYER=0, CONTEXT_AIRACER=1, CONTEXT_COP=2, CONTEXT_TRAFFIC=3, CONTEXT_ONLINE=4, CONTEXT_TRACTOR=5, CONTEXT_TRAILER=6, CONTEXT_MAX=7 };
enum SirenState { SIREN_OFF=-1, SIREN_WAIL=0, SIREN_YELP=1, SIREN_SCREAM=2, SIREN_DIE=3 };
// Original declarations; method bodies are credited only with their own scopes.
struct Wheel {
    Wheel();
    void Reset();
    bVector2 mWheelSlip;
    float mWheelForceZ, mPercentFsFkTransfer;
    int mWheelOnGround;
    SimSurface mTerrainType, mPrevTerrainType;
    float mLoad;
    unsigned char mBlownState, mPrevBlownState;
};
struct Engine {
    Engine();
    void Reset();
    int mBoostFlag, mNOSFlag;
    float mNOS, mRPMPct, mThrottle, mBoost;
    int mBlownFlag;
};
struct Driveline {
    Driveline();
    int mGearShiftFlag;
    Gear mGear;
};
}


inline void Sound::Wheel::Reset()
{
    mWheelOnGround = 1;
    mWheelForceZ = 0.0f;
    mWheelSlip.x = 0.0f;
    mWheelSlip.y = 0.0f;
    mTerrainType = SimSurface::kNull;
    mPercentFsFkTransfer = 0.0f;
    mLoad = 0.0f;
    mBlownState = 0;
    mPrevBlownState = 0;
}


inline void Sound::Engine::Reset()
{
    mBoostFlag = 0;
    mNOSFlag = 0;
    mNOS = 0.0f;
    mRPMPct = 0.0f;
    mThrottle = 0.0f;
    mBoost = 0.0f;
    mBlownFlag = 0;
}

static_assert(sizeof(Sound::Wheel) == 0x44, "PC Sound::Wheel");
static_assert(sizeof(Sound::Engine) == 0x1c, "PC Sound::Engine");
static_assert(sizeof(Sound::Driveline) == 8, "PC Sound::Driveline");

// Original speech SDK record declarations; no SDK implementation credit.
// Their external SDK header owner remains outside the supplied original tree.
struct EventSpec { unsigned short eventID; unsigned char eventDatID, projectID; };
struct SPCHType_SampleRequestData {
    int bankNum, sampleOffset, numBytes;
    EventSpec eventSpec;
    int channel, subID, datID, interruptFlag;
};
struct HSIMABLE__;
class EAXCop;
namespace Speech {
// Original container declarations; their historical STL ABI remains open.
struct _type_voiceIDs;
class voiceIDs : public UTL::Std::vector<int, _type_voiceIDs> {};
struct VoiceUsage {
    VoiceUsage();
    voiceIDs voices, cs_Rhino, cs_SuperPursuit, cs_City, cs_Coastal, cs_Rosewood;
    // PC-only member spelling is provisional. The native constructor and
    // GetCallsign's Alpine branch prove this seventh voiceIDs member at +0x60.
    voiceIDs mPcAlpineCallsigns;
};
struct BlowByRecord { void Reset(); void Set(float dist, float vel); float distance, speed; Timer timestamp; };
struct _type_copMap;
struct _type_copList;
struct copPair {
    bool operator<(const copPair& other) const;
    HSIMABLE__* hsimable;
    EAXCop* cop;
};
class copMap : public UTL::Std::vector<copPair, _type_copMap> {
public:
    copMap(int size);
    void Add(HSIMABLE__* handle, EAXCop* cop);
    EAXCop* Remove(HSIMABLE__* handle);
    void ModifyHandle(HSIMABLE__* handle, HSIMABLE__* newHandle);
    EAXCop* Find(HSIMABLE__* handle) const;
};
class copList : public UTL::Std::vector<EAXCop*, _type_copList>, public AudioMemBase {};
enum SpeechObservations;
struct SpeechObservation {
    SpeechObservation(SpeechObservations observation, int speaker, float force);
    SpeechObservation(SpeechObservations observation, int speaker);
    SpeechObservations observation;
    Timer time;
    float force;
    int speakerID;
};
struct _type_observations;
class observations : public UTL::Std::list<SpeechObservation, _type_observations>, public AudioMemBase {};
struct ScheduledSpeechEvent;
struct SPCHSampleRequest {
    bool operator<(const SPCHSampleRequest& other) const { return offset<other.offset; }
    SPCHType_SampleRequestData data;
    ScheduledSpeechEvent* owner;
    unsigned int offset;
    unsigned char sample_index;
};
struct _type_SampleReqList;
class SampleReqList : public UTL::Std::vector<SPCHSampleRequest, _type_SampleReqList>, public AudioMemBase {
public:
    
    
private:
    bool ContainsEvent(ScheduledSpeechEvent* event);
};
class Module;
struct SpeechSampleData {
    SpeechSampleData(SPCHType_SampleRequestData* data, bool is_cached);
    ~SpeechSampleData();
    void* GetData();
    static void Destruct(SpeechSampleData* data);
    static SpeechSampleData* Construct(SPCHType_SampleRequestData* data, unsigned int key, bool is_cached);
    unsigned int size;
    bool ready;
    int age, speakerID;
    SPCHType_1_EventID eventID;
    int HSTRM;
    bool lock, cached;
    Timer t_req, t_load, t_play;
    unsigned int dataoffset;
    void Lock();
    void Unlock();
};
struct SpeechLoadCBData { Module* object; SpeechSampleData* data; };
struct _type_SpeechSampleVec;
class SpeechSampleVec : public UTL::Std::vector<SpeechSampleData*, _type_SpeechSampleVec>, public AudioMemBase {
public:
    SpeechSampleData* FindByStreamRequest(int requestHandle);
};
struct SpeechEventPair {
    unsigned int hash;
    SPCHType_1_EventID id;
    bool operator<(const SpeechEventPair& other) const;
};
struct History {
    History();
    void Touch(unsigned short speaker);
    Timer time;
    unsigned short count, speakers;
};
struct HistoryPair {
    HistoryPair();
    bool operator<(const HistoryPair& other) const;
    SPCHType_1_EventID id;
    History history;
};
struct SpeechHashIDMap : public UTL::FixedVector<SpeechEventPair, 264, 16>, public AudioMemBase {
    SpeechHashIDMap();
    void Add(unsigned int hash, SPCHType_1_EventID id);
    SPCHType_1_EventID GetID(unsigned int hash);
    unsigned int GetHash(SPCHType_1_EventID id);
};
struct EventHistory : public UTL::FixedVector<HistoryPair, 264, 16>, public AudioMemBase {
    EventHistory();
    void Init();
    History* Find(SPCHType_1_EventID id);
    int GetCount(SPCHType_1_EventID id);
    Timer GetTime(SPCHType_1_EventID id);
    bool HasSaid(unsigned short speaker, SPCHType_1_EventID id);
    unsigned short GetSpeakers(SPCHType_1_EventID id);
    History* Touch(SPCHType_1_EventID id, unsigned short speaker);
    void Reset();
};
}


inline Speech::SpeechSampleData::SpeechSampleData(SPCHType_SampleRequestData* data, bool is_cached)
    : size(data->numBytes), ready(false), age(0), speakerID(data->subID), eventID(static_cast<SPCHType_1_EventID>(data->eventSpec.eventID)), HSTRM(-1), lock(true), cached(is_cached), t_req(WorldTimer), t_load(0), t_play(0), dataoffset(0)
{

}


inline void Speech::SpeechSampleData::Lock()
{
    lock = true;
}


inline void Speech::SpeechSampleData::Unlock()
{
    lock = false;
}


inline Speech::SpeechSampleData::~SpeechSampleData()
{

}


inline void* Speech::SpeechSampleData::GetData()
{
    return reinterpret_cast<unsigned char*>(this) + 64;
}


inline bool Speech::SpeechEventPair::operator<(const SpeechEventPair& other) const
{
    return id < other.id;
}


inline Speech::History::History()
    : time(0), count(0), speakers(0)
{

}


inline void Speech::History::Touch(unsigned short speaker)
{
    const Timer now = WorldTimer;
    ++count;
    time = now;
    if (speaker < 10) {
        const unsigned int bit = 1u << speaker;
        if (!(speakers & bit)) speakers = static_cast<unsigned short>(speakers | bit);
    }
}


inline Speech::HistoryPair::HistoryPair()
    : id(kSPCH1_EventID_MaxEventID), history()
{

}


inline bool Speech::HistoryPair::operator<(const HistoryPair& other) const
{
    return id < other.id;
}


inline Speech::SpeechHashIDMap::SpeechHashIDMap()
{

}


inline Speech::EventHistory::EventHistory()
{

}


inline Speech::SpeechObservation::SpeechObservation(SpeechObservations value, int speaker, float strength)
    : observation(value), time(WorldTimer), force(strength), speakerID(speaker)
{

}


inline bool Speech::copPair::operator<(const copPair& other) const
{
    return hsimable < other.hsimable;
}

namespace Speech { enum SpeechValRtnType { kKeepEvt=0,kIntEvt=1,kDitchEvt=2,kEvtNotFound=3,kDeferEvt=4,MAX_RETURN_TYPES=5 }; }

namespace Sound {
struct stSongInfo {
    char *SongName, *Artist, *Album, *DefPlay;
    int PathEvent;
};
class SongInfoList : public UTL::Std::vector<stSongInfo*> {};
}
static_assert(sizeof(Sound::SongInfoList)==16,"song-list storage");
extern Sound::SongInfoList Songs;

enum eVOL_MOMENT { eAZI_MOMENT_3DPOS=0, eVOL_MOMENT_JACKNIFE=1, eVOL_MOMENT_COL_SWT=2, eVOL_MOMENT_GASPUMP=3, eVOL_MOMENT_BLOWNENGINE=4, eVOL_MOMENT_PURSUIT_BREAKER=5, eVOL_MOMENT_TOTALLED_ENGINE=6, eVOL_MOMENT_JUMPCAM=7, eVOL_MOMENT_THUNDER=8, eVOL_MOMENT_GAMEPLAY=9, eVOL_MOMENT_FLY_IN_CAM=10, eVOL_MOMENT_SPOT_COP=11 };

enum eNISSFX_TYPE { STRM_NONE=-1, STRM_NIS_RACE_START=0, STRM_NIS_RACE_BUTTONTHROUGH=1, STRM_NIS_BUSTED=2, STRM_THUNDER=3, STRM_SFX_COLLISION=4, STRM_SFX_MOMENT=5 };
namespace Speech {
struct SpeechSampleData;
struct SyncAudioObject {
    SyncAudioObject();
    ~SyncAudioObject();
    SpeechSampleData* qsObject;
    void (*callback)();
    eNISSFX_TYPE id;
    int handle;
    short holdtime;
};
}


inline Speech::SyncAudioObject::SyncAudioObject()
{
    callback=0;
    qsObject=0;
    id=STRM_NONE;
    handle=-1;
    holdtime=0;
}

// PC 0070D0B7; R24 independent native audit in evidence.
inline Speech::SyncAudioObject::~SyncAudioObject()
{
    if (qsObject) {
        qsObject->lock = false;
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline Sound::Wheel::Wheel()
{
    Reset();
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline Sound::Driveline::Driveline()
{
    mGearShiftFlag = 0;
    mGear = static_cast<Gear>(1);
}

// The actual EAX_CarState construction initializes all seven engine words
// through the same native Reset operation. No separate emission is counted.
inline Sound::Engine::Engine()
{
    Reset();
}

// Original EAXSoundTypes.h constructor scope; full native00716C50..00716D18.
inline Speech::VoiceUsage::VoiceUsage()
{
    voices.reserve(8);
    cs_Rhino.reserve(6);
    cs_SuperPursuit.reserve(6);
    cs_City.reserve(20);
    cs_Coastal.reserve(10);
    cs_Rosewood.reserve(10);
    mPcAlpineCallsigns.reserve(10);
}

// Original EAXSoundTypes.h:316; inlined construction0072017E..007201A0.
inline Speech::copMap::copMap(int size)
{
    reserve(static_cast<unsigned int>(size));
}

// Original EAXSoundTypes.h Reset scope, native007204C7..007204DD.
inline void Speech::BlowByRecord::Reset()
{
    distance = 32767.0f;
    speed = 0.0f;
    timestamp = Timer(0);
}

// Original inline Set, EAXSoundTypes.h295..298; PC0072121B..00721237.
inline void Speech::BlowByRecord::Set(float dist, float vel)
{
    distance = dist;
    speed = vel;
    timestamp = WorldTimer;
}
