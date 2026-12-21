#pragma once
#include "SpeechModule.hpp"
#include "../SND_GEN/FE_AEMS.h"
#include "../../speech/EAXCharacter.h"
// Exact original declarations; external speech/Clump header owners remain unavailable.
enum SPEECH_MODE { SPEECH_NONE_MODE=0, SPEECH_GAME_MODE=1, SPEECH_FRONTEND_MODE=2, SPEECH_SPLITSCREEN_MODE=3, NUM_SPEECH_MODES=4 };
enum SpeechModuleIndex { NISSFX_MODULE=0, COPSPEECH_MODULE=1, NUM_SPEECH_MODULES=2 };
struct EventSpec;
struct CLUMP_ITEMtag { unsigned int key, size, header, sample; };
struct CLUMP_IDX_FILEtag { unsigned int numtypes; unsigned int numbanks[20]; unsigned int count; CLUMP_ITEMtag item[1]; };
int SPCH_AddBank(char*);
enum CompressionType {
    kSPCH_Compression_None = 0,
    kSPCH_Compression_MicroTalk = 1,
    kSPCH_Compression_XA = 2
};
struct SPCHType_ExtVecs {
    void (*spchAbortMessage)(const char*, ...);
    // The restored consumer neither reads nor calls this SDK slot. Its raw
    // declaration establishes an int-returning function pointer only.
    int (*spchPrint)(...);
    int (*spchGetTick)();
};
int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, CompressionType type);
SPCHType_ExtVecs* SPCH_GetExtVecs();
void SPCH_SetMemCallbacks(void* (*memAlloc)(unsigned int), void (*memFree)(void*));
int SPCH_Init(int (*sampleRequest)(SPCHType_SampleRequestData*), unsigned int gameSeed, int sampleDataRate);
void SPCH_InitRuleCallbacks(int (*ruleTest)(EventSpec*, int, int, int),
                            void (*ruleSet)(EventSpec*, int, int, int));
void SPCH_InitEventRuleCallback(SPCHType_EventRuleResult (*eventRuleTest)(EventSpec*));
void SPCH_InitReparmCallback(int (*reparmer)(int, unsigned int*));
static_assert(sizeof(SPCHType_ExtVecs) == 12, "PC speech external callback vectors");
class EAXCharacter;
namespace Csis { struct InterfaceId; class FunctionHandle; }
namespace Speech {
class SPCHEventList : public UTL::Std::list<SPCHType_1_EventID,_type_list>, public AudioMemBase {
public: 
};
struct ScheduledSpeechEvent;
struct EventHistory;
struct SpeechHashIDMap;
class SampleReqList;
struct Manager {
    template <class DATA> static void ScheduleSpeech(DATA& data, Csis::InterfaceId& iid, Csis::FunctionHandle& fh, EAXCharacter* actor);
    static void Deduce();
    static ScheduledSpeechEvent* GetNextEvent();
    static unsigned int SampleRequestCallback(SPCHType_SampleRequestData* data);
    static void Init2();
    static void Init(SPEECH_MODE mode);
    static void Update(float t);
    static SpeechValRtnType PreValidate(ScheduledSpeechEvent& evt);
    static SpeechValRtnType PostValidate(ScheduledSpeechEvent* evt, unsigned int mask);
    static bool IsQueued(SPCHType_1_EventID event_id, int indices);
    static bool RecallSpeechEvent(SPCHType_1_EventID recall_id);
    static void ResetGlobalHistory();
    static bool HasBeenSaid(SPCHType_1_EventID event_id);
    static ScheduledSpeechEvent* GetCorrelatedEvent(SpeechSampleData* sample);
    static void Expire(ScheduledSpeechEvent* event);
    static void NotifyEventCompletion(ScheduledSpeechEvent* evt, bool playback_complete);
    static Csis::Result IndirectSpeechEvent(ScheduledSpeechEvent* evt, bool test_only);
    static SPCHType_1_EventID GetLastEventID();
    static float IsEventDead(ScheduledSpeechEvent* event);
    static bool IsCacheable(SPCHType_1_EventID id);
    static bool IsCopSpeechBusy();
    static Module* GetCopSpeechModule() { return m_SpeechModule[COPSPEECH_MODULE]; }
    static bool HasPendingCopSpeech()
    {
        Module* module=m_SpeechModule[COPSPEECH_MODULE];
        return module && (module->TestFlag(8) || !module->GetStreamChannel()->AlmostDone());
    }
    static bool IsCopSpeechPlaying(SPCHType_1_EventID event_id);
    static void ClearPlayback();
    static void Destroy();
    static int FlushSpeechForActor(EAXCharacter* actor);
    static ScheduledSpeechEvent* ScheduleSpeechPartII(unsigned int size, void* data, Csis::InterfaceId& iid, Csis::FunctionHandle& fh, EAXCharacter* actor);
    static void ToggleSpeech(bool status);
    static Module* GetSpeechModule(int nindex);
    static bool IsPlaying(SpeechModuleIndex idx);
    static Timer GetTimeSinceLastEvent(SpeechModuleIndex idx);
    static void AttachSFXOBJ(SpeechModuleIndex idx, SFX_Base* psfx, eSFXOBJ_MAIN_TYPES sfxtype);
    static void SpchLibAbort(const char* format, ...);
    static int GetTicker();
    static int TestSentenceRuleCallback(EventSpec* eventInfo, int ruleID, int parmValue, int userNum);
    static void SetSentenceRuleCallback(EventSpec* eventInfo, int ruleID, int parmValue, int userNum);
    static SPCHType_EventRuleResult EventRuleCallback(EventSpec* eventInfo);
    static int ReparmCallback(int ruleID, unsigned int* parms);
    static int LoadSpeechBank(CLUMP_IDX_FILEtag* index, int& type, int& number, SPEECH_BANK* sb);
    static int AddHeaders(char** dest, SPEECH_BANK* banks, int numBanks);
    static void SetSpeechMode(SPEECH_MODE mode);
    static SPEECH_MODE GetSpeechMode();
    static bool SpeechDisabled();
    static int GetChannel(SpeechModuleIndex idx);
    static EventHistory& GetHistory();
    static SpeechHashIDMap& GetHashIDMap();
    static SampleReqList& GetSampleRequests();
    static short GetLastSpeakerID();
    static short m_frameindex;
private:
    static void PopulateHashMap();
    static void ServiceFilteredEvents();
    static bool ServiceInterruptEvents();
    static void CalcProbPlayback();
    static bool CanPlayback(Attrib::Gen::speech& event);
    static Module* m_SpeechModule[2];
    static SPEECH_MODE m_speechMode;
    static int m_numberSpeechBanks;
    static bool m_SPEECH_initted;
    static char* m_SPEECH_bankPtrMem;
    static bool m_speechDisable;
    static float m_clock_in_ms;
    static int m_gameSpeechInitted, m_NISAudioInitted;
    static float m_timestep, m_deadair, mProbPlayback;
    static EventHistory mGlobalHistory;
    static SchedSpchEvents mEvents[4];
    static SPCHEventList mEvtHistory;
    static ScheduledSpeechEvent* mCurrentEvent;
    static SpeechHashIDMap mHashMap;
    static SampleReqList mSampleRequests;
    static Timer mSampleReqTimer;
    static short mLastSpeakerID;
};
}


inline void Speech::Manager::SetSpeechMode(SPEECH_MODE mode)
{
    m_speechMode = mode;
}


inline bool Speech::Manager::SpeechDisabled()
{
    return m_speechDisable;
}


inline int Speech::Manager::GetChannel(SpeechModuleIndex idx)
{
    return m_SpeechModule[idx]->GetChannel();
}


inline Speech::SampleReqList& Speech::Manager::GetSampleRequests()
{
    return mSampleRequests;
}


inline Speech::EventHistory& Speech::Manager::GetHistory()
{
    return mGlobalHistory;
}


inline Speech::SpeechHashIDMap& Speech::Manager::GetHashIDMap()
{
    return mHashMap;
}


inline short Speech::Manager::GetLastSpeakerID()
{
    return mLastSpeakerID;
}




inline SPCHType_1_EventID Speech::Manager::GetLastEventID()
{
    if (mEvtHistory.empty()) return kSPCH1_EventID_MaxEventID;
    return mEvtHistory.front();
}


inline void Speech::Manager::ResetGlobalHistory()
{
    mGlobalHistory.Reset();
    mEvtHistory.clear();
}
