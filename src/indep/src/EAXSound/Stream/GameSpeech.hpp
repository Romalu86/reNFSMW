#pragma once
#include "SpeechModule.hpp"
#include "../STICH_Playback.h"
struct CLUMP_IDX_FILEtag;
namespace Speech {
class GameSpeech : public Module {
public:
    GameSpeech();
    ~GameSpeech() ;
    void Init(int channel) ;
    void LoadBanks() ;
    void Update() ;
    int TestSentenceRuleCallback(int eventID, int ruleID, int parmValue) ;
    int SetSentenceRuleCallback(int eventID, int ruleID, int parmValue) ;
    SPCHType_EventRuleResult EventRuleCallback(int eventID) ;
    unsigned int SampleRequestCallback(SPCHType_SampleRequestData* data) ;
    void ReleaseResource() ;
    char* GetCSIptr() ;
    int GetChannel() ;
    char* GetEventDat() ;
    bool IsDataLoaded() ;
    void IssueSampleRequests();
    static void LoadingCallback(int param, int error_status);
    bool IsBusy();
    ScheduledSpeechEvent* GetCurrentEvent();
private:
    void IssuePlayback(ScheduledSpeechEvent* nextevent);
    void DispatchNextEventForPlayback();
protected:
    void ClearCompletedRequests();
    int GetVolForSpeaker(int id);
    void RadioChirp(unsigned char type);
    void UpdateChirps();
    UTL::Std::NativeStlDeque<int> mLoadState;
    int m_currentIntensity;
    static char* m_tempCharPtr;
    static CLUMP_IDX_FILEtag* m_clumpIdx;
    int m_speechCycle;
    static char* m_csisData;
    static int m_channel;
    static char* m_eventDat;
    // PC stores an embedded SpeechSampleVec here, unlike the PS2 list pointer.
    SpeechSampleVec mPcPendingSamples;
    ScheduledSpeechEvent* m_currEvent;
    unsigned int m_currEventTime;
    int mPcEventMixValue;
    short mPcSpeakerId;
    cStichWrapper* m_Chirper;
    SND_Params m_ChirpParams;
};
}

// GNU i386 reuses Module's tail padding and reports176 bytes. The actual PC
// allocation is the MSVC base-layout contract; no padding members are added.
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Speech::GameSpeech) == 184, "PC GameSpeech allocation extent");
#endif


inline Speech::ScheduledSpeechEvent* Speech::GameSpeech::GetCurrentEvent()
{
    return m_currEvent;
}


inline bool Speech::GameSpeech::IsBusy()
{
    return TestFlag(8);
}


inline char* Speech::GameSpeech::GetCSIptr()
{
    return m_csisData;
}


inline int Speech::GameSpeech::GetChannel()
{
    return m_channel;
}


inline char* Speech::GameSpeech::GetEventDat()
{
    return m_eventDat;
}


inline bool Speech::GameSpeech::IsDataLoaded()
{
    if (TestFlag(1)) return true;
    return false;
}
