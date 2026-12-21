#pragma once
#include "SpeechModule.hpp"
struct CLUMP_IDX_FILEtag;
namespace Speech {
class SED_NISSFX : public Module {
public:
    SED_NISSFX();
    ~SED_NISSFX() ;
    eNISSFX_TYPE GetStreamType();
    void Init(int channel) ;
    void LoadBanks() ;
    static void LoadingCallback(int param, int error_status);
    static CLUMP_IDX_FILEtag* m_clumpIdx;
protected:
    UTL::Std::NativeStlDeque<int> mLoadState;
    int m_currentIntensity;
    static char* m_tempCharPtr;
    bool m_moduleIsInitted;
    int m_speechCycle;
    bool m_paused;
    SyncAudioObject m_SyncObject;
    EAXS_StreamChannel* m_backupstrm;
public:
    int TestSentenceRuleCallback(int eventID, int ruleID, int parmValue) ;
public:
    int SetSentenceRuleCallback(int eventID, int ruleID, int parmValue) ;
public:
    SPCHType_EventRuleResult EventRuleCallback(int eventID) ;
public:
    bool QueStream(eNISSFX_TYPE stream_type, void (*callback)(), bool trigger_play_after_callback) ;
public:
    unsigned int SampleRequestCallback(SPCHType_SampleRequestData* data) ;
public:
    bool PlayStream(int stream_id) ;
public:
    void ClearStream();
public:
    void Update() ;
public:
    char* GetCSIptr() ;
public:
    int GetChannel() ;
public:
    char* GetEventDat() ;
public:
    bool IsDataLoaded() ;
public:
    static char* m_csisData;
public:
    static int m_channel;
public:
    static char* m_eventDat;
public:
    static bool m_dataIsLoaded;
};
}

// GNU i386 reuses Module's tail padding and reports144 bytes. Preserve the
// native MSVC allocation assertion without manufacturing storage for GNU.
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Speech::SED_NISSFX) == 152, "PC NIS speech module allocation extent");
#endif


inline eNISSFX_TYPE Speech::SED_NISSFX::GetStreamType()
{
    return m_SyncObject.id;
}


inline char* Speech::SED_NISSFX::GetCSIptr()
{
    return m_csisData;
}


inline int Speech::SED_NISSFX::GetChannel()
{
    return m_channel;
}


inline char* Speech::SED_NISSFX::GetEventDat()
{
    return m_eventDat;
}


inline bool Speech::SED_NISSFX::IsDataLoaded()
{
    return m_dataIsLoaded;
}
