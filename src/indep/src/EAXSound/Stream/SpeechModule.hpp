#pragma once
#include "../EAXSoundTypes.h"
#include "../../../../pc/src/Audio/SndRuntime.hpp"
class SndStrmWrapper {
public:
    SndStrmWrapper();
    SndStrmWrapper(int maxChunks, int maxRequests, int buffersize);
    ~SndStrmWrapper();
    int Create(int maxChunks, int maxRequests, int buffersize);
    int CreateStream(int maxChunks, int maxRequests, char* pmem, int buffersize, void* pplayopts);
    void DestroyStream();
    bool IsPlaying();
    int IsStrmQueued();
    int Stop();
    int Play(const char* filename, long offset);
    int AddToStream(const char* filename, long offset, int holdtime);
    int AddToStream(int holdtime, void* paddr, int length, int offset);
    int ModifyHold(int sndrequesthandle, int holdtime);
    int SetVol(int vol, bool bramp);
    int SetAz(int Azimuth);
    int RampVol(int vol, int time);
    int GetVol();
    int SetFXLevel(int bus, int level);
    int SetDryLevel(int level);
    int SetPitchMult(int pitchmult);
    int SetTimeMult(int timemult);
    int SetLowPass(int lowpass);
    int GetStatus(SNDSTREAMSTATUS* sss);
    int GetRequestStatus(int sndrequesthandle, SNDREQUESTSTATUS* psrs);
    int GetTimeBuffered();
    int GetTimeRemaining();
    int GetCurrentTime();
    bool AlmostDone();
    void SetStreamGreedyLevel(int nbytes);
    void Pause();
    void Resume();
    int PurgeStream();
    // Native4B662A/2D reads derived+10/+18, i.e. these exact base fields.
    int GetStrmHandle() { return m_handle; }
    char* GetBuffer() { return m_buffer; }
    int GetRealStrmHandle();
    int GetBufferSize();
    void AssignSTRMHANDLE(unsigned int strmhandle);
    int m_StreamID;
private:
    int m_RealStreamBuffer;
    unsigned int m_RealStrmHandle;
    char* m_buffer;
    int m_BufferSize;
    int m_handle;
    int m_vol;
    float m_fvol;
};

#include "../AudioMemBase.hpp"
enum eSTRMTYPE { STYPE_NONE=-1, STYPE_COPSPEECH=0, STYPE_MUSIC=1, STYPE_NISSFX=2, STYPE_AUX=3, STYPE_MAX=4 };
enum eSTRMSTATE { STRM_UNINIT=-1, STRM_READY=0, STRM_QUEUING=1, STRM_QUEUED=2, STRM_PLAYING=3 };
struct StreamChannelParams {
    eSTRMTYPE StrmType;
    eSTRMSTATE StrmState;
    int StrmHandle, StrmRequests, NumStrmParts, MinStarveTime, BufferSize, DataRate;
    int StrmOffsets[16];
    unsigned int StrmStartTicks[16];
    char StrmFileName[64];
    char* StrmFile;
    SNDPLAYOPTS StrmPlayOpts;
};
class EAXS_StreamManager;
enum eGAMEMODE;
class EAXS_StreamChannel : public SndStrmWrapper {
public:
    EAXS_StreamChannel();
    void InitParams(EAXS_StreamManager* pstrmmgr);
    virtual ~EAXS_StreamChannel();
    int CreateStreamChannel();
    int InitChannel(int maxChunks, int maxRequests, int buffersize, eSTRMTYPE strmtype);
    virtual int InitChannel(int maxChunks, int maxRequests, char* memory, int buffersize, eSTRMTYPE strmtype);
    int PlayStrmReq(const char* filename, long offset);
    int AddToStrmReq(const char* filename, long offset, int holdtime);
    int ProcessStreamRequests(bool bExecuteRequests);
    virtual void ProcessTrackStreamerOn();
    virtual void ProcessTrackStreamerOff();
    int GetMinStarveTime();
    void SetMinStarveTime(int minstarvetime);
    void SetupBigFileStuff(const char* filename, long offset);
    void PostStreamRequest();
    void UnwrapStreamRequest();
    eSTRMTYPE GetStreamType();
    eSTRMSTATE GetStreamState();
    int GetStrmStatus(SNDSTREAMSTATUS* sss);
    virtual void SetQueueReqInitiated(bool initiated);
    EAXS_StreamManager* m_pStrmMgr;
    StreamChannelParams m_SChP;
protected:
    int m_nBigFileOffset, m_nStreamOffset;
private:
    char m_StreamFileName[64];
    const char* m_pStrmFileName;
    bool m_bPlayPosted, m_bIsTrackStreamerOn;
};
class EAXS_StreamManager : public AudioMemBase {
public:
    EAXS_StreamManager();
    ~EAXS_StreamManager() ;
    EAXS_StreamChannel* CreateStreamChannel();
    void Initialize();
    void InitializeStreams(eGAMEMODE gamemode);
    void ThinkAboutIt();
    void SetupWorldDataTransitionData();
    void UpdateStreams();
    void AddStreamChannel(EAXS_StreamChannel* pstrmchannel, eSTRMTYPE strmtype);
    void RemoveStreamChannel(eSTRMTYPE strmtype);
    void UpdateTrackStreamerTransition(bool bstate);
    EAXS_StreamChannel* GetStreamChannel(int nchannel);
    int m_nTickStartZoneChange, m_nNumStreamsAdded, m_nWDRCount;
    bool m_bIsWDRStreaming, m_bWasWDRStreaming;
private:
    EAXS_StreamChannel* m_pStrmCh[4];
};

#include "../../misc/Timer.hpp"
#include "../SFX_base.hpp"
#include "attribsys.h"
enum eSFXOBJ_MAIN_TYPES { SFXOBJ_MUSIC=0, SFXOBJ_SPEECH=1, SFXOBJ_AMBIENCE=2, SFXOBJ_MOVIES=3, SFXOBJ_COMMON=4, SFXOBJ_NISPROJ_STRMS=5, SFXOBJ_MOMENT_STRMS=6, SFXOBJ_FEHUD=7 };
enum SPCHType_EventRuleResult { kSPCH_EventRule_Delete=0, kSPCH_EventRule_OK=1 };
struct SPCHType_SampleRequestData;
namespace Speech {
struct SPEECH_BANK { char* mem; int bank, offset; };
class Module : public AudioMemBase {
public:
    Module();
    ~Module() ;
    void AttachSFXOBJ(SFX_Base* psfx, eSFXOBJ_MAIN_TYPES sfxtype);
    virtual void Init(int channel) = 0;
    virtual void LoadBanks() = 0;
    virtual int TestSentenceRuleCallback(int eventID, int ruleID, int parmValue) = 0;
    virtual int SetSentenceRuleCallback(int eventID, int ruleID, int parmValue) = 0;
    virtual SPCHType_EventRuleResult EventRuleCallback(int eventID) = 0;
    virtual int GetNumBanks();
    virtual unsigned int GetBankOffset(int bnum);
    virtual void Update() = 0;
    virtual const char* GetFilename();
    virtual bool QueStream(eNISSFX_TYPE stream_type, void (*callback)(), bool trigger_play_after_callback);
    virtual unsigned int SampleRequestCallback(SPCHType_SampleRequestData* data) = 0;
    virtual bool IsStreamQueued();
    int GetDatID();
    int GetProjID();
    bool DonePlaying();
    void Enable();
    void Disable();
    void PurgeSpeech();
    bool PlayLastEvent();
    Timer GetLastEventTimestamp();
    void SetFilter(int);
    char GetFilter();
    virtual char* GetCSIptr() = 0;
    virtual int GetChannel() = 0;
    virtual char* GetEventDat() = 0;
    virtual bool IsDataLoaded() = 0;
    virtual bool PlayStream(int stream_id);
    void Pause();
    void UnPause();
    virtual void ReleaseResource();
    EAXS_StreamChannel* GetStreamChannel();
    void SetFlag(unsigned int flag);
    void ClearFlag(unsigned int flag);
    bool TestFlag(unsigned int flag);
    SFX_Base* GetSFXOBJ_Speech();
protected:
    bool m_enable;
    int m_datID, m_projID;
    SPEECH_BANK* m_speechBanks;
    eMasterMixChannel m_mixChannel;
    int m_streamID, m_fileNum;
    char* m_bankHeaders;
    int m_numBanks;
    unsigned int m_flags;
    EAXS_StreamChannel* m_strm;
    __declspec(align(8)) Attrib::StringKey m_filename;
    Timer mLastEventTimestamp;
    SFX_Base *m_pSFXOBJ_Speech, *m_pSFXOBJ_Moment, *m_pSFXOBJ_NISStream;
    bool m_bIsStreamQueued;
};
}

static_assert(sizeof(Speech::Module) == 88, "PC Speech Module base extent");


inline int Speech::Module::GetNumBanks()
{
    return m_numBanks;
}


inline const char* Speech::Module::GetFilename()
{
    return m_filename.GetString();
}


inline bool Speech::Module::QueStream(eNISSFX_TYPE stream_type , void (*callback )(), bool trigger_play_after_callback )
{
    return false;
}


inline bool Speech::Module::IsStreamQueued()
{
    return m_bIsStreamQueued;
}


inline EAXS_StreamChannel* Speech::Module::GetStreamChannel()
{
    return m_strm;
}


inline Timer Speech::Module::GetLastEventTimestamp()
{
    return mLastEventTimestamp;
}


inline SFX_Base* Speech::Module::GetSFXOBJ_Speech()
{
    return m_pSFXOBJ_Speech;
}

#include "../../speech/EAXCharacter.h"
namespace Speech {

struct ScheduledSpeechEvent {
    ScheduledSpeechEvent();
    ~ScheduledSpeechEvent();
    void* GetData(unsigned int* datasize);
    void SetData(void* data, unsigned int size);
    unsigned char ReserveSample();
    void AddSample(SpeechSampleData* sample, unsigned char specific_index);
    static bool sort_nested_priority(const ScheduledSpeechEvent* lhs, const ScheduledSpeechEvent* rhs);
    static void* operator new(std::size_t base_size, std::size_t extra);
    static void operator delete(void* memory);
    static void operator delete(void* memory, std::size_t extra);
    Csis::InterfaceId* iid;
    Csis::FunctionHandle* fh;
    SPCHType_1_EventID ID;
    EAXCharacter* actor;
    Timer entry_time, playback_time, finish_time;
    SpeechSampleData* assoc_samples[7];
    unsigned char assoc_samples_count, assoc_samples_prep, curndx, priority;
    short frameindex, flags;
};
}

namespace Speech {
struct _type_SchedSpchEvents;
class SchedSpchEvents : public UTL::Std::vector<ScheduledSpeechEvent*,_type_SchedSpchEvents>, public AudioMemBase {
public: 
};
}


inline bool Speech::Module::TestFlag(unsigned int flag)
{
    return (m_flags & flag) != 0;
}


inline void Speech::Module::SetFlag(unsigned int flag)
{
    m_flags |= flag;
}

// PC 0071E31F; R24 independent native audit in evidence.
inline void Speech::Module::ClearFlag(unsigned int flag)
{
    m_flags &= ~flag;
}


inline EAXS_StreamChannel* EAXS_StreamManager::GetStreamChannel(int nchannel)
{
    if (nchannel < 4) return m_pStrmCh[nchannel];
    return 0;
}


inline EAXS_StreamChannel::EAXS_StreamChannel()
{

}


inline int EAXS_StreamChannel::InitChannel(int maxChunks, int maxRequests, int buffersize, eSTRMTYPE strmtype)
{
    int handle = Create(maxChunks, maxRequests, buffersize);
    if (handle < 0) {
        m_SChP.StrmState = STRM_UNINIT;
        m_SChP.StrmType = STYPE_NONE;
    } else {
        m_SChP.StrmState = STRM_READY;
        m_SChP.StrmType = strmtype;
        m_pStrmMgr->AddStreamChannel(this, strmtype);
    }
    return handle;
}


inline Speech::Module::Module() : m_speechBanks(0), m_bankHeaders(0), m_numBanks(0), m_flags(0), m_strm(0), mLastEventTimestamp(0), m_pSFXOBJ_Speech(0), m_pSFXOBJ_Moment(0), m_pSFXOBJ_NISStream(0)
{

}


inline void EAXS_StreamManager::AddStreamChannel(EAXS_StreamChannel* pstrmchannel, eSTRMTYPE strmtype)
{
    if (!m_pStrmCh[strmtype]) m_pStrmCh[strmtype] = pstrmchannel;
}


inline Speech::Module::~Module()
{

}
