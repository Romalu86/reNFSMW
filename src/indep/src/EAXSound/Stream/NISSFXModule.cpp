#include <cstdint>
#include "../../generated/attribsys/classes/audiosystem.h"
#include "../../misc/QueuedFile.hpp"
#include "../../misc/bFile.hpp"
#include "../EAXSound.hpp"
#include "NISSFXModule.hpp"
#include "SpeechManager.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../carsfx/SFXObj_NISStream.hpp"
#include "../carsfx/SFXObj_MomentStrm.hpp"
extern int IsNISAudioEnabled;
int SPCH_Play(unsigned int channel);
#pragma bss_seg(".bss$121")
char* Speech::SED_NISSFX::m_csisData;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$119")
int Speech::SED_NISSFX::m_channel;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$123")
char* Speech::SED_NISSFX::m_eventDat;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$573")
bool Speech::SED_NISSFX::m_dataIsLoaded;
#pragma bss_seg(MW_ZERO_SECTION)
CLUMP_IDX_FILEtag* Speech::SED_NISSFX::m_clumpIdx=0;


int Speech::SED_NISSFX::TestSentenceRuleCallback(int eventID , int ruleID , int parmValue )
{
    return 0;
}


int Speech::SED_NISSFX::SetSentenceRuleCallback(int eventID , int ruleID , int parmValue )
{
    return 0;
}


SPCHType_EventRuleResult Speech::SED_NISSFX::EventRuleCallback(int eventID )
{
    return kSPCH_EventRule_OK;
}


bool Speech::SED_NISSFX::QueStream(eNISSFX_TYPE stream_type, void (*callback)(), bool trigger_play_after_callback )
{
    if (m_SyncObject.qsObject) {
        if (stream_type>STRM_NIS_BUSTED) return true;
        m_strm->PurgeStream();
        FreeMemory(m_SyncObject.qsObject);
        m_SyncObject.qsObject=0;
    }
    if (m_strm->IsPlaying() && (stream_type==STRM_NIS_RACE_START || stream_type==STRM_SFX_MOMENT)) {
        if (stream_type!=STRM_NIS_BUSTED) m_strm->Stop();
        if (stream_type==STRM_SFX_MOMENT && m_pSFXOBJ_NISStream) static_cast<SFXObj_NISStream*>(m_pSFXOBJ_NISStream)->NISActivityDone();
    }
    m_SyncObject.callback=callback;
    m_SyncObject.qsObject=0;
    m_SyncObject.id=stream_type;
    m_SyncObject.handle=-1;
    m_bIsStreamQueued=false;
    if (SPCH_Play(2)!=0) return true;
    return false;
}


unsigned int Speech::SED_NISSFX::SampleRequestCallback(SPCHType_SampleRequestData* data)
{
    if (IsNISAudioEnabled && m_strm) {
        m_SyncObject.qsObject=static_cast<SpeechSampleData*>(AllocateMemory(44,"NIS SampleData"));
        m_SyncObject.holdtime=-1;
        m_SyncObject.qsObject->cached=false;
        m_SyncObject.qsObject->ready=false;
        unsigned int offset=GetBankOffset(data->bankNum);
        offset+=data->sampleOffset;
        m_SyncObject.qsObject->dataoffset=offset;
        offset=m_SyncObject.qsObject->dataoffset;
        const char* filename=GetFilename();
        m_SyncObject.handle=m_strm->AddToStrmReq(filename,static_cast<long>(offset),-1);
    }
    return 1;
}


bool Speech::SED_NISSFX::PlayStream(int stream_id )
{
    if (m_strm) {
        m_strm->ModifyHold(m_SyncObject.handle,0);
        m_bIsStreamQueued=false;
        if (m_SyncObject.qsObject) {
            gAudioMemoryManager.FreeMemory(m_SyncObject.qsObject);
            m_SyncObject.qsObject=0;
        }
        return true;
    }
    return false;
}


void Speech::SED_NISSFX::ClearStream()
{
    if (m_SyncObject.qsObject) {
        m_SyncObject.holdtime=0;
        FreeMemory(m_SyncObject.qsObject);
        m_SyncObject.qsObject=0;
    }
}


void Speech::SED_NISSFX::Update()
{
    if (m_SyncObject.id<STRM_NIS_RACE_START || !IsNISAudioEnabled) return;
    switch (m_SyncObject.id) {
    case STRM_SFX_MOMENT: {
        SFXObj_MomentStrm* sfxmoment=static_cast<SFXObj_MomentStrm*>(m_pSFXOBJ_Moment);
        if (sfxmoment) {
            int vol=sfxmoment->GetDMixOutput(sfxmoment->VolSlot,DMX_VOL)>>8;
            m_strm->SetVol(vol,true);
            if (sfxmoment->m_IsPositioned) m_strm->SetAz(sfxmoment->GetDMixOutput(0,DMX_AZIM));
            else m_strm->SetAz(0);
        }
        break;
    }
    case STRM_NIS_RACE_START:
        if (m_pSFXOBJ_NISStream) {
            int vol=m_pSFXOBJ_NISStream->GetDMixOutput(1,DMX_VOL)>>8;
            m_strm->SetVol(vol,true);
            m_strm->SetAz(0);
        }
        break;
    case STRM_NIS_BUSTED:
        if (m_pSFXOBJ_NISStream) {
            int vol=m_pSFXOBJ_NISStream->GetDMixOutput(2,DMX_VOL)>>8;
            m_strm->SetVol(vol,true);
            m_strm->SetAz(0);
        }
        break;
    default:
        m_strm->SetVol(100,true);
        m_strm->SetAz(0);
        break;
    }
    if (m_SyncObject.holdtime!=-1) {
        m_SyncObject.holdtime=static_cast<short>(m_SyncObject.holdtime-static_cast<int>(static_cast<float>(SndBase::m_fDeltaTime)*1000.0f));
        if (m_SyncObject.holdtime<0) {
            m_SyncObject.holdtime=0;
            FreeMemory(m_SyncObject.qsObject);
            m_SyncObject.qsObject=0;
        }
    } else if (m_strm->GetTimeBuffered()>0 && m_SyncObject.qsObject) {
        m_bIsStreamQueued=true;
        if (m_SyncObject.callback && m_SyncObject.id>=STRM_NIS_RACE_START &&
            (m_SyncObject.id<=STRM_NIS_BUSTED || m_SyncObject.id==STRM_SFX_MOMENT) && m_SyncObject.holdtime<=0) m_SyncObject.callback();
        m_SyncObject.callback=0;
        FreeMemory(m_SyncObject.qsObject);
        m_SyncObject.qsObject=0;
    }
    if (!m_SyncObject.qsObject && !m_strm->IsPlaying()) {
        m_SyncObject.id=STRM_NONE;
        if (m_pSFXOBJ_NISStream) static_cast<SFXObj_NISStream*>(m_pSFXOBJ_NISStream)->NISActivityDone();
        mLastEventTimestamp=WorldTimer;
    }
}

// PC 006FFB70; R24 independent native audit in evidence.
void Speech::SED_NISSFX::LoadBanks()
{
    if (!IsNISAudioEnabled) return;
    int type = 1;
    m_speechBanks = static_cast<SPEECH_BANK*>(AllocateMemory(
        static_cast<int>(static_cast<unsigned int>(m_numBanks) * sizeof(SPEECH_BANK)),
        "AUD: Game speech banks"));
    for (int i = 0; i < m_numBanks; ++i)
        Manager::LoadSpeechBank(m_clumpIdx, type, i, &m_speechBanks[i]);
    Manager::AddHeaders(&m_bankHeaders, m_speechBanks, m_numBanks);
    bFree(m_clumpIdx);
    m_clumpIdx = 0;
}

char* Speech::SED_NISSFX::m_tempCharPtr = 0;

// PC 0070D0F0; R24 independent native audit in evidence.
void Speech::SED_NISSFX::LoadingCallback(int param, int error_status )
{
    SED_NISSFX* nativeObject = reinterpret_cast<SED_NISSFX*>(param);
    if (!nativeObject->mLoadState.empty()) {
        int loadstate = nativeObject->mLoadState.front();
        switch (loadstate) {
        case 1: {
            m_clumpIdx = reinterpret_cast<CLUMP_IDX_FILEtag*>(m_tempCharPtr);
            int numbanktypes = static_cast<int>(m_clumpIdx->numtypes);
            for (int i = 0; i < numbanktypes; ++i)
                nativeObject->m_numBanks = static_cast<int>(
                    static_cast<unsigned int>(nativeObject->m_numBanks) + m_clumpIdx->numbanks[i]);
            break;
        }
        case 2:
            m_dataIsLoaded = true;
            Manager::Init2();
            break;
        }
        if (!nativeObject->mLoadState.empty()) nativeObject->mLoadState.pop_front();
    }
}

extern EAXS_StreamManager* gpEAXS_StrmMgr;

Speech::SED_NISSFX::SED_NISSFX()
    : m_moduleIsInitted(false), m_speechCycle(0), m_paused(false)
{
    mLoadState.clear();
    if (m_pSFXOBJ_NISStream)
        static_cast<SFXObj_NISStream*>(m_pSFXOBJ_NISStream)->NISActivityDone();
    m_strm = 0;
}

Speech::SED_NISSFX::~SED_NISSFX()
{
    if (m_strm) m_strm->Stop();
    if (m_bankHeaders) {
        gAudioMemoryManager.FreeMemory(m_bankHeaders);
        m_bankHeaders = 0;
    }
    if (m_eventDat) {
        gAudioMemoryManager.FreeMemory(m_eventDat);
        m_eventDat = 0;
    }
    if (m_speechBanks) {
        gAudioMemoryManager.FreeMemory(m_speechBanks);
        m_speechBanks = 0;
        m_numBanks = 0;
    }
    if (m_csisData) {
        Csis::System::Unsubscribe(m_csisData);
        gAudioMemoryManager.FreeMemory(m_csisData);
        m_csisData = 0;
    }
    m_dataIsLoaded = false;
    if (m_SyncObject.qsObject) {
        gAudioMemoryManager.FreeMemory(m_SyncObject.qsObject);
        m_SyncObject.qsObject = 0;
    }
    mLoadState.clear();
    if (m_strm) {
        gpEAXS_StrmMgr->RemoveStreamChannel(STYPE_NISSFX);
        m_strm = 0;
    }
}

// PC 00712F30: native NIS-enabled gate and retained collection instance.
void Speech::SED_NISSFX::Init(int channel)
{
    if (!IsNISAudioEnabled) return;
    m_channel = channel;
    Attrib::Gen::audiosystem* attributes = new Attrib::Gen::audiosystem(g_pEAXSound->GetAttributes().nissfxstreams().GetCollection(), 0, 0);
    m_strm = gpEAXS_StrmMgr->GetStreamChannel(STYPE_NISSFX);
    m_filename = attributes->BIGPath();
    const char* evtfile = attributes->EVTPath().GetString();
    const char* idxfile = attributes->IDXPath().GetString();
    const char* csifile = attributes->CSIPath().GetString();
    int nfilesize = bFileSize(evtfile);
    if (nfilesize > 0) {
        m_eventDat = gAudioMemoryManager.AllocateMemoryChar(nfilesize, "AUD: SED_NISSFX events", false);
        if (m_eventDat) {
            mLoadState.push_back(0);
            AddQueuedFile(m_eventDat, evtfile, 0, nfilesize, LoadingCallback,
                          static_cast<int>(reinterpret_cast<std::uintptr_t>(this)), 0);
        }
    } else m_eventDat = 0;
    nfilesize = bFileSize(idxfile);
    if (nfilesize > 0) {
        m_tempCharPtr = static_cast<char*>(bMalloc(nfilesize, 0x1040));
        if (m_tempCharPtr) {
            mLoadState.push_back(1);
            AddQueuedFile(m_tempCharPtr, idxfile, 0, nfilesize, LoadingCallback,
                          static_cast<int>(reinterpret_cast<std::uintptr_t>(this)), 0);
        }
    } else m_tempCharPtr = 0;
    nfilesize = bFileSize(csifile);
    if (nfilesize > 0) {
        m_csisData = gAudioMemoryManager.AllocateMemoryChar(nfilesize, "AUD: SED_NISSFX CSIS data", false);
        if (m_csisData) {
            mLoadState.push_back(2);
            AddQueuedFile(m_csisData, csifile, 0, nfilesize, LoadingCallback,
                          static_cast<int>(reinterpret_cast<std::uintptr_t>(this)), 0);
        }
    } else m_csisData = 0;
}
