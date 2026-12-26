#include "../../Identifiers/MemoryFlags.hpp"
#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Events.hpp"
#include "../../Identifiers/Sound.hpp"
#include <cstdint>
#include "../../generated/attribsys/classes/audiosystem.h"
#include "../../misc/QueuedFile.hpp"
#include "../../misc/bFile.hpp"
#include "GameSpeech.hpp"
#include "SpeechManager.hpp"
#include "../../speech/SpeechCache.h"
#include "../../../bware/inc/bMath.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../Generated/Messages/MNotifySpeechStatus.h"
#include "../../Generated/Messages/MNotifyCellCallStarted.h"
#include "../../Generated/Messages/MNotifyCellCallComplete.h"
#include <algorithm>
extern int IsSpeechEnabled;

char* Speech::GameSpeech::m_tempCharPtr = 0;
CLUMP_IDX_FILEtag* Speech::GameSpeech::m_clumpIdx = 0;
#pragma bss_seg(".bss$120")
char* Speech::GameSpeech::m_csisData;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$118")
int Speech::GameSpeech::m_channel;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$122")
char* Speech::GameSpeech::m_eventDat;
#pragma bss_seg(MW_ZERO_SECTION)

int Speech::GameSpeech::TestSentenceRuleCallback(int eventID , int ruleID , int parmValue )
{
    return 0;
}

int Speech::GameSpeech::SetSentenceRuleCallback(int eventID , int ruleID , int parmValue )
{
    return 0;
}

SPCHType_EventRuleResult Speech::GameSpeech::EventRuleCallback(int eventID )
{
    return kSPCH_EventRule_OK;
}

unsigned int Speech::GameSpeech::SampleRequestCallback(SPCHType_SampleRequestData* data )
{
    IssueSampleRequests();
    return 1;
}

void Speech::GameSpeech::ReleaseResource()
{
    m_strm->PurgeStream();
    ClearCompletedRequests();
}

void Speech::GameSpeech::UpdateChirps()
{
    if (m_Chirper) {
        if (!m_Chirper->IsPlaying()) {
            delete m_Chirper;
            m_Chirper = 0;
        } else {
            m_ChirpParams.Vol = m_pSFXOBJ_Speech->GetDMixOutput(13, DMX_VOL);
            m_Chirper->Update(&m_ChirpParams);
        }
    }
}

void Speech::GameSpeech::RadioChirp(unsigned char type)
{
    if (m_pSFXOBJ_Speech && !m_Chirper && TestFlag(SPEECH_FLAG_RADIO_CHIRP_INT)) {
        int stich_id;
        if (type > 0) {
            if (bRandom(1.0f) > 0.67f) stich_id = bRandom(4);
            else stich_id = bRandom(15) + 7;
        } else stich_id = bRandom(6) + 4;
        SND_Stich& chirpData = g_pEAXSound->GetStichPlayer()->GetStich(STICH_TYPE_STATIC, stich_id);
        m_Chirper = new cStichWrapper(chirpData);
        m_Chirper->Play(&m_ChirpParams);
    }
}

int Speech::GameSpeech::GetVolForSpeaker(int id)
{
    int vol = 0;
    if (m_pSFXOBJ_Speech) {
        switch (id) {
        case 1: vol = m_pSFXOBJ_Speech->GetDMixOutput(11, DMX_VOL); break;
        case 2: vol = m_pSFXOBJ_Speech->GetDMixOutput(10, DMX_VOL); break;
        case 3: vol = m_pSFXOBJ_Speech->GetDMixOutput(3, DMX_VOL); break;
        case 4: vol = m_pSFXOBJ_Speech->GetDMixOutput(4, DMX_VOL); break;
        case 5: vol = m_pSFXOBJ_Speech->GetDMixOutput(5, DMX_VOL); break;
        case 6: vol = m_pSFXOBJ_Speech->GetDMixOutput(6, DMX_VOL); break;
        case 7: vol = m_pSFXOBJ_Speech->GetDMixOutput(7, DMX_VOL); break;
        case 8: vol = m_pSFXOBJ_Speech->GetDMixOutput(8, DMX_VOL); break;
        default:
            vol = m_pSFXOBJ_Speech->GetDMixOutput(14, DMX_VOL);
            if (m_currEvent && m_currEvent->ID == kSPCH1_EventID_CellCall && m_currEvent->GetData(0)) {
                Csis::CellCallStruct* data = static_cast<Csis::CellCallStruct*>(m_currEvent->GetData(0));
                if (data && data->cell_call_bucket == Csis::Type_cell_call_bucket_bucket_01 &&
                    data->cell_call_number == Csis::Type_cell_call_number_call_07) {
                    vol += vol;
                    if (vol <= 0) vol = 0;
                    else if (vol > 32767) vol = 32767;
                }
            }
            break;
        }
    }
    if (!TestFlag(SPEECH_FLAG_MUTE_UNPANNED)) return vol;
    if (TestFlag(SPEECH_FLAG_PAN_INT)) return vol;
    return 0;
}

void Speech::GameSpeech::LoadingCallback(int param, int error_status )
{
    GameSpeech* obj = reinterpret_cast<GameSpeech*>(param);
    if (!obj->mLoadState.empty()) {
        int loadstate = obj->mLoadState.front();
        switch (loadstate) {
        case 0: Manager::GetCopSpeechModule()->SetFlag(SPEECH_FLAG_LOAD_STAGE_FIRST_COMPLETE); break;
        case 1:
            m_clumpIdx = reinterpret_cast<CLUMP_IDX_FILEtag*>(m_tempCharPtr);
            for (int i = 0; i < static_cast<int>(m_clumpIdx->numtypes); ++i)
                obj->m_numBanks += m_clumpIdx->numbanks[i];
            Manager::GetCopSpeechModule()->SetFlag(SPEECH_FLAG_CLUMP_INDEX_READY);
            break;
        case 2: Manager::GetCopSpeechModule()->SetFlag(SPEECH_FLAG_LOAD_STAGE_FINAL_COMPLETE); break;
        }
        obj->mLoadState.pop_front();
    }
    if (Manager::GetCopSpeechModule()->TestFlag(SPEECH_FLAG_LOAD_STAGE_FINAL_COMPLETE) &&
        Manager::GetCopSpeechModule()->TestFlag(SPEECH_FLAG_CLUMP_INDEX_READY) &&
        Manager::GetCopSpeechModule()->TestFlag(SPEECH_FLAG_LOAD_STAGE_FIRST_COMPLETE)) {
        Manager::GetCopSpeechModule()->SetFlag(1);
        Manager::Init2();
    }
}

#pragma optimize("y", off)
void Speech::GameSpeech::IssueSampleRequests()
{
    if (!IsSpeechEnabled) return;
    SampleReqList& requests = Manager::GetSampleRequests();
    if (requests.empty()) return;
    if (requests.size() > 1) std::sort(requests.begin(), requests.end());
    for (SampleReqList::iterator i = requests.begin(); i != requests.end();) {
        SPCHSampleRequest& req = *i;
        SpeechSampleData* sample = gSpeechCache.LoadSample(this, &req.data);
        if (sample) {
            if (req.owner) req.owner->AddSample(sample, req.sample_index);
            else if (!sample->cached) gSpeechCache.TossSample(sample);
        } else if (req.owner) {
            sample = gSpeechCache.GetUncached(this, &req.data);
            if (gSpeechCache.IsCached(&req.data, false)) req.owner->AddSample(sample, req.sample_index);
        }
        i = requests.erase(i);
    }
}
#pragma optimize("", on)

void Speech::GameSpeech::LoadBanks()
{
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

extern EAXS_StreamManager* gpEAXS_StrmMgr;

static bool PcRemoveCompletedSpeechSample(Speech::SpeechSampleData* sample)
{
    if (!sample->cached) {
        gSpeechCache.TossSample(sample);
        return true;
    }
    return static_cast<bool>(!sample->lock);
}

Speech::GameSpeech::GameSpeech()
    : m_speechCycle(0), m_currEvent(0), m_currEventTime(0),
      mPcSpeakerId(0), m_Chirper(0)
{
    mLoadState.clear();
    if (!m_strm && IsSpeechEnabled) mPcPendingSamples.reserve(7);
    m_ChirpParams.Vol = 0;
    m_ChirpParams.Az = 0;
    m_ChirpParams.Pitch = 4096;
}

void Speech::GameSpeech::ClearCompletedRequests()
{
    if (m_strm && m_strm->IsPlaying()) m_strm->Stop();
    if (!mPcPendingSamples.empty()) {
        SpeechSampleVec::iterator finish = std::remove_if(
            mPcPendingSamples.begin(), mPcPendingSamples.end(),
            PcRemoveCompletedSpeechSample);
        mPcPendingSamples.erase(finish, mPcPendingSamples.end());
        for (SpeechSampleVec::iterator sample = mPcPendingSamples.begin();
             sample != mPcPendingSamples.end(); ++sample)
            if (*sample) (*sample)->Unlock();
    }
    mPcPendingSamples.ReleaseStorage();
    delete m_currEvent;
    m_currEvent = 0;
    m_flags &= ~SPEECH_FLAG_PLAYBACK_AND_NOTIFICATION_MASK;
}

Speech::GameSpeech::~GameSpeech()
{
    ClearCompletedRequests();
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
    mLoadState.clear();
    if (m_strm) {
        gpEAXS_StrmMgr->RemoveStreamChannel(STYPE_COPSPEECH);
        m_strm = 0;
    }
    mPcPendingSamples.ReleaseStorage();
    m_pSFXOBJ_Speech = 0;
    delete m_Chirper;
    m_Chirper = 0;
}

void Speech::GameSpeech::Init(int channel)
{
    m_channel = channel;
    Attrib::Gen::audiosystem* attributes = new Attrib::Gen::audiosystem(g_pEAXSound->GetLocalAttr());
    m_strm = gpEAXS_StrmMgr->GetStreamChannel(STYPE_COPSPEECH);
    m_filename = attributes->BIGPath();
    const char* evtfile = attributes->EVTPath().GetString();
    const char* idxfile = attributes->IDXPath().GetString();
    const char* csifile = attributes->CSIPath().GetString();
    int nfilesize = bFileSize(evtfile);
    if (nfilesize > 0) {
        m_eventDat = gAudioMemoryManager.AllocateMemoryChar(nfilesize, "AUD: Game speech events", false);
        if (m_eventDat) {
            mLoadState.push_back(0);
            AddQueuedFile(m_eventDat, evtfile, 0, nfilesize, LoadingCallback,
                          static_cast<int>(reinterpret_cast<std::uintptr_t>(this)), 0);
        }
    } else m_eventDat = 0;
    nfilesize = bFileSize(idxfile);
    if (nfilesize > 0) {
        m_tempCharPtr = static_cast<char*>(bMalloc(nfilesize, B_MEMORY_ALIGN_64_FROM_TOP));
        if (m_tempCharPtr) {
            mLoadState.push_back(1);
            AddQueuedFile(m_tempCharPtr, idxfile, 0, nfilesize, LoadingCallback,
                          static_cast<int>(reinterpret_cast<std::uintptr_t>(this)), 0);
        }
    } else m_tempCharPtr = 0;
    nfilesize = bFileSize(csifile);
    if (nfilesize > 0) {
        m_csisData = gAudioMemoryManager.AllocateMemoryChar(nfilesize, "AUD: Game speech CSIS data", false);
        if (m_csisData) {
            mLoadState.push_back(2);
            AddQueuedFile(m_csisData, csifile, 0, nfilesize, LoadingCallback,
                          static_cast<int>(reinterpret_cast<std::uintptr_t>(this)), 0);
        }
    } else m_csisData = 0;
}

Speech::SpeechSampleData* Speech::SpeechSampleVec::FindByStreamRequest(int requestHandle)
{
    for (iterator sample = begin(); sample != end(); ++sample)
        if ((*sample)->HSTRM == requestHandle)
            return *sample;
    return 0;
}

void Speech::GameSpeech::IssuePlayback(ScheduledSpeechEvent* nextevent)
{
    const volatile float maxMixLevel = 32767.0f;
    Attrib::Gen::speech speech(Manager::GetHashIDMap().GetHash(nextevent->ID), 0, 0);
    if (m_pSFXOBJ_Speech)
        mPcEventMixValue = static_cast<int>(
            static_cast<float>(speech.Clarity()) * 0.1f * maxMixLevel);

    const UCrc32 playStartPort("PlayStart");
    MNotifySpeechStatus(nextevent).Send(playStartPort);
    if (nextevent->ID == kSPCH1_EventID_CellCall)
        MNotifyCellCallStarted().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));

    if (speech.Pan()) m_flags |= SPEECH_FLAG_PAN;
    else m_flags &= ~SPEECH_FLAG_PAN;
    if (speech.RadioChirp()) m_flags |= SPEECH_FLAG_RADIO_CHIRP;
    else m_flags &= ~SPEECH_FLAG_RADIO_CHIRP;

    unsigned char failedSamples = 0;
    for (short i = 0; i < nextevent->assoc_samples_count; ++i) {
        SpeechSampleData* sample = nextevent->assoc_samples[i];
        if (sample && (!sample->cached ||
                       *static_cast<unsigned int*>(sample->GetData()) == AUDIO_CHUNK_STREAM_HEADER)) {
            sample->t_load = WorldTimer;
            sample->lock = true;
            mPcPendingSamples.push_back(sample);
            if (sample->cached)
                sample->HSTRM = m_strm->AddToStream(0, sample->GetData(), 0, 0);
            else
                sample->HSTRM = m_strm->AddToStrmReq(GetFilename(), sample->dataoffset, 0);
            m_flags |= 8u;
        } else {
            ++failedSamples;
        }
    }
    m_currEventTime = 0;
    m_flags &= ~SPEECH_FLAG_COMPLETION_NOTIFIED;
    if (failedSamples > 0) {
        MNotifySpeechStatus(nextevent).Send(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        if (nextevent->ID == kSPCH1_EventID_CellCall)
            MNotifyCellCallComplete().Send(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        delete nextevent;
        nextevent = 0;
    }
    m_currEvent = nextevent;
    Manager::Expire(nextevent);
    mPcSpeakerId = 0;
    if (m_currEvent && m_currEvent->actor)
        mPcSpeakerId = static_cast<short>(m_currEvent->actor->GetSpeakerID());
}

void Speech::GameSpeech::DispatchNextEventForPlayback()
{
    ScheduledSpeechEvent* nextevent = Manager::GetNextEvent();
    if (!nextevent) return;
    if (nextevent->priority <= 100) {
        if (m_flags & 8u) return;
    } else {
        ReleaseResource();
    }
    IssuePlayback(nextevent);
    RadioChirp(0);
}

#pragma optimize("y", off)
void Speech::GameSpeech::Update()
{
    const volatile float percentScale = 100.0f;
    if (m_flags & 2u) return;
    UpdateChirps();
    if (!m_strm || !IsSpeechEnabled || !m_pSFXOBJ_Speech) return;

    m_strm->SetLowPass(m_pSFXOBJ_Speech->GetDMixOutput(12, DMX_FREQ));
    SNDSTREAMSTATUS ss;
    m_strm->GetStatus(&ss);
    static int lastOutstandingRequests = ss.outstandingrequests;
    static int req_timer = 0;
    if (ss.outstandingrequests > 0) {
        m_flags |= 8u;
        lastOutstandingRequests = ss.outstandingrequests;
        SNDREQUESTSTATUS srs;
        if (m_strm->GetRequestStatus(ss.currentrequest, &srs) >= 0) {
            SpeechSampleData* sample = mPcPendingSamples.empty()
                ? 0 : mPcPendingSamples.FindByStreamRequest(ss.currentrequest);
            switch (srs.state) {
            case 3:
                if (sample) {
                    sample->t_play = WorldTimer;
                    sample->lock = false;
                }
                req_timer = 0;
                break;
            case 0:
            case 1:
                m_pSFXOBJ_Speech->SetDMIX_Input(2, (m_flags & SPEECH_FLAG_PAN) ? 32767 : 0);
                break;
            case 2: {
                m_currEventTime += static_cast<unsigned int>(srs.currenttime) -
                                   static_cast<unsigned int>(req_timer);
                req_timer = srs.currenttime;
                if (m_currEventTime > 3000u && !(m_flags & SPEECH_FLAG_COMPLETION_NOTIFIED)) {
                    Manager::NotifyEventCompletion(m_currEvent, false);
                    m_flags |= SPEECH_FLAG_COMPLETION_NOTIFIED;
                }
                if (m_flags & SPEECH_FLAG_PAN) {
                    m_pSFXOBJ_Speech->SetDMIX_Input(2, 32767);
                    m_strm->SetAz(m_pSFXOBJ_Speech->GetDMixOutput(0, DMX_AZIM));
                } else {
                    m_pSFXOBJ_Speech->SetDMIX_Input(2, 0);
                    m_strm->SetAz(0);
                }
                const int volume = GetVolForSpeaker(mPcSpeakerId);
                m_pSFXOBJ_Speech->SetDMIX_Input(3, mPcEventMixValue);
                m_strm->SetVol(m_enable
                    ? static_cast<int>(static_cast<float>(volume) * 0.000030517578125f * percentScale)
                    : 0, false);
                DispatchNextEventForPlayback();
                break;
            }
            }
        }
        if (!mPcPendingSamples.empty()) {
            SpeechSampleVec::iterator finish = std::remove_if(
                mPcPendingSamples.begin(), mPcPendingSamples.end(),
                PcRemoveCompletedSpeechSample);
            mPcPendingSamples.erase(finish, mPcPendingSamples.end());
        }
        mLastEventTimestamp = WorldTimer;
        return;
    }
    if (ss.outstandingrequests < 0) return;

    if (lastOutstandingRequests > 0) {
        if (!m_currEvent) {
            lastOutstandingRequests = 0;
            m_flags &= ~SPEECH_FLAG_PLAYBACK_MASK;
            return;
        }
        if (m_currEvent->finish_time.GetPackedTime() == 0) {
            m_currEvent->finish_time = WorldTimer;
            if (!(m_flags & SPEECH_FLAG_COMPLETION_NOTIFIED)) {
                Manager::NotifyEventCompletion(m_currEvent, false);
                m_flags |= SPEECH_FLAG_COMPLETION_NOTIFIED;
            }
            Manager::NotifyEventCompletion(m_currEvent, true);
            RadioChirp(1);
        }
        if (Manager::IsEventDead(m_currEvent) < 0.0f) {
            mLastEventTimestamp = WorldTimer;
            lastOutstandingRequests = ss.outstandingrequests;
            if (m_currEvent) {
                delete m_currEvent;
                m_currEvent = 0;
                for (unsigned int index = 0; index < mPcPendingSamples.size(); ++index)
                    mPcPendingSamples[index]->lock = false;
                mPcPendingSamples.ReleaseStorage();
                m_flags &= ~SPEECH_FLAG_PLAYBACK_MASK;
            }
            return;
        }
        m_flags |= SPEECH_FLAG_PLAYBACK_MASK;
    }
    DispatchNextEventForPlayback();
}
#pragma optimize("", on)
