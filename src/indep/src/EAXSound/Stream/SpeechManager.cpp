#include <C99Format.h>
#include "../../Generated/Messages/MNotifyCellCallStarted.h"
#include "../../frontend/database/FEDatabase.hpp"
#include <cstring>
#include "../../speech/SpeechCache.h"
#include <algorithm>
#include "../CSISAllocator.h"
#include "../../Generated/Messages/MNotifyCellCallComplete.h"
#include "../../Generated/Messages/MNotifySpeechStatus.h"
#include "../EAXSound.hpp"
#include "../../world/TrackStreamer.hpp"
#include "../../Math/SimRandom.h"
#include "../../Sim/Simulation.h"
#include "../../speech/SoundAI.h"
#include "GameSpeech.hpp"
#include "NISSFXModule.hpp"
#include "SpeechManager.hpp"
#include "bware.hpp"
#include <cstdarg>
#include <cstdio>
#include <cmath>
#include <new>
#include "../../interfaces/simables/IRenderable.h"

extern int IsSoundEnabled, IsSpeechEnabled, IsNISAudioEnabled;
static unsigned int gSpeechSeed;

#pragma bss_seg(".bss$505")
Speech::Module* Speech::Manager::m_SpeechModule[2];
#pragma bss_seg()
#pragma bss_seg(push, ".bss$854")
SPEECH_MODE Speech::Manager::m_speechMode;
#pragma bss_seg(pop)
int Speech::Manager::m_numberSpeechBanks;
bool Speech::Manager::m_SPEECH_initted;
char* Speech::Manager::m_SPEECH_bankPtrMem;
#pragma bss_seg(".bss$507")
bool Speech::Manager::m_speechDisable;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$855")
float Speech::Manager::m_clock_in_ms;
#pragma bss_seg(pop)
int Speech::Manager::m_gameSpeechInitted;
int Speech::Manager::m_NISAudioInitted;
float Speech::Manager::m_timestep;
float Speech::Manager::m_deadair;
short Speech::Manager::m_frameindex;
#pragma bss_seg(".bss$134")
short Speech::Manager::mLastSpeakerID;
#pragma bss_seg()

// PC 0071DD20: complete runtime initialization, including constructor cleanup.
void Speech::Manager::Init(SPEECH_MODE mode)
{
    if (!IsSoundEnabled) return;
    mEvtHistory.clear();
    for (int num = 0; num < 4; ++num)
        mEvents[num].ReleaseStorage();
    mGlobalHistory.clear();
    mSampleRequests.reserve(20);
    mSampleRequests.ReleaseStorage();
    m_numberSpeechBanks = 0;
    m_speechMode = mode;

    int rate = SPCH_GetSampleDataRate(22050, 16, kSPCH_Compression_MicroTalk);
    SPCHType_ExtVecs* spchVecs = SPCH_GetExtVecs();
    if (gSpeechSeed == 0) gSpeechSeed = g_pEAXSound->Random(-1);
    else ++gSpeechSeed;
    SPCH_SetMemCallbacks(CSISAllocatorMemAlloc, CSISAllocatorMemFree);
    // The original SDK signature returns int, while the game's callback uses
    // unsigned int. The native x86 boundary passes the same 32-bit result.
    SPCH_Init(reinterpret_cast<int (*)(SPCHType_SampleRequestData*)>(SampleRequestCallback),
              static_cast<int>(gSpeechSeed) < 0 ? 0u - gSpeechSeed : gSpeechSeed,
              rate);
    spchVecs->spchAbortMessage = SpchLibAbort;
    spchVecs->spchGetTick = GetTicker;
    SPCH_InitRuleCallbacks(TestSentenceRuleCallback, SetSentenceRuleCallback);
    SPCH_InitEventRuleCallback(EventRuleCallback);
    SPCH_InitReparmCallback(ReparmCallback);

    switch (m_speechMode) {
    case SPEECH_GAME_MODE:
        m_gameSpeechInitted = 0;
        m_NISAudioInitted = 0;
        if (IsSpeechEnabled) {
            void* gameSpeechStorage = gAudioMemoryManager.AllocateMemory(
                sizeof(GameSpeech), "AUD:GameSpeech", false);
            try {
                m_SpeechModule[COPSPEECH_MODULE] = gameSpeechStorage
                    ? ::new (gameSpeechStorage) GameSpeech : 0;
            } catch (...) {
                AudioMemBase::operator delete(gameSpeechStorage, "AUD:GameSpeech");
                throw;
            }
            m_SpeechModule[COPSPEECH_MODULE]->Init(0);
        }
        if (IsNISAudioEnabled) {
            void* nisSpeechStorage = gAudioMemoryManager.AllocateMemory(
                sizeof(SED_NISSFX), "AUD:NISSFXModule", false);
            try {
                m_SpeechModule[NISSFX_MODULE] = nisSpeechStorage
                    ? ::new (nisSpeechStorage) SED_NISSFX : 0;
            } catch (...) {
                AudioMemBase::operator delete(nisSpeechStorage, "AUD:NISSFXModule");
                throw;
            }
            m_SpeechModule[NISSFX_MODULE]->Init(2);
        }
        break;
    case SPEECH_SPLITSCREEN_MODE:
        m_NISAudioInitted = 0;
        m_gameSpeechInitted = 0;
        if (IsNISAudioEnabled) {
            void* nisSpeechStorage = gAudioMemoryManager.AllocateMemory(
                sizeof(SED_NISSFX), "AUD:NISSFXModule", false);
            try {
                m_SpeechModule[NISSFX_MODULE] = nisSpeechStorage
                    ? ::new (nisSpeechStorage) SED_NISSFX : 0;
            } catch (...) {
                AudioMemBase::operator delete(nisSpeechStorage, "AUD:NISSFXModule");
                throw;
            }
            m_SpeechModule[NISSFX_MODULE]->Init(2);
        }
        break;
    default:
        break;
    }
    PopulateHashMap();
    mGlobalHistory.Init();
}


Speech::Module* Speech::Manager::GetSpeechModule(int nindex)
{
    if (nindex < 2) return m_SpeechModule[nindex];
    return 0;
}


bool Speech::Manager::IsPlaying(SpeechModuleIndex idx)
{
    Module* module = m_SpeechModule[idx];
    if (module && module->GetStreamChannel()) return module->GetStreamChannel()->IsPlaying();
    return false;
}


Timer Speech::Manager::GetTimeSinceLastEvent(SpeechModuleIndex idx)
{
    Timer time = WorldTimer;
    if (m_SpeechModule[idx] && !IsPlaying(idx)) return m_SpeechModule[idx]->GetLastEventTimestamp();
    return time;
}


void Speech::Manager::ToggleSpeech(bool status)
{
    m_speechDisable = status;
}


void Speech::Manager::AttachSFXOBJ(SpeechModuleIndex idx, SFX_Base* psfx, eSFXOBJ_MAIN_TYPES sfxtype)
{
    if (m_SpeechModule[idx]) m_SpeechModule[idx]->AttachSFXOBJ(psfx, sfxtype);
}


#pragma optimize("s", on)
#pragma auto_inline(off)
void Speech::Manager::SpchLibAbort(const char* format, ...)
{
    static char msg[512];
    va_list args;
    va_start(args, format);
    C99Format::VPrint(msg, sizeof(msg), format, args);
    va_end(args);
}
#pragma auto_inline(on)
#pragma optimize("", on)


int Speech::Manager::GetTicker()
{
    m_clock_in_ms = static_cast<float>(RealTimeFrames) * 16.666667938232421875f;
    return static_cast<int>(static_cast<long long>(m_clock_in_ms));
}


int Speech::Manager::TestSentenceRuleCallback(EventSpec* eventInfo , int ruleID , int parmValue , int userNum )
{
    return 0;
}


int Speech::Manager::ReparmCallback(int ruleID , unsigned int* parms )
{
    return 0;
}


void Speech::Manager::SetSentenceRuleCallback(EventSpec* eventInfo , int ruleID , int parmValue , int userNum )
{

}


SPCHType_EventRuleResult Speech::Manager::EventRuleCallback(EventSpec* eventInfo )
{
    return kSPCH_EventRule_OK;
}


int Speech::Manager::LoadSpeechBank(CLUMP_IDX_FILEtag* index, int& type, int& number, SPEECH_BANK* sb)
{
    unsigned int key = (static_cast<unsigned int>(type) << 24) + number;
    int lower = 0;
    int upper = static_cast<int>(index->count - 1);
    int i = upper >> 1;
    while (index->item[i].key != key && i != lower && i != upper) {
        if (index->item[i].key < key) lower = i;
        else upper = i;
        i = (lower + upper) >> 1;
    }
    if (index->item[i].key != key) {
        if (index->item[lower].key == key) i = lower;
        else if (index->item[upper].key == key) i = upper;
        else {
            sb->mem = 0;
            sb->offset = 0;
            sb->bank = -1;
            return -1;
        }
    }
    if (index->item[i].size == 0) {
        sb->mem = 0;
        sb->offset = 0;
        sb->bank = -1;
        return -1;
    }
    sb->mem = reinterpret_cast<char*>(index) + index->item[i].header;
    sb->bank = index->item[i].size;
    sb->offset = index->item[i].sample;
    return 0;
}


int Speech::Manager::AddHeaders(char** dest, SPEECH_BANK* banks, int numBanks)
{
    int size = 0;
    for (SPEECH_BANK* sb = banks; sb < banks + numBanks; ++sb)
        if (sb->mem) size += sb->bank;
    *dest = gAudioMemoryManager.AllocateMemoryChar(size, "AUD:Relocated speech headers", false);
    char* mem = *dest;
    for (SPEECH_BANK* sb = banks; sb < banks + numBanks; ++sb) {
        if (sb->mem) {
            std::memcpy(mem, sb->mem, sb->bank);
            sb->mem = mem;
            mem += sb->bank;
            sb->bank = SPCH_AddBank(sb->mem);
        }
    }
    return 0;
}


bool Speech::Manager::IsCopSpeechPlaying(SPCHType_1_EventID event_id)
{
    if (m_SpeechModule[COPSPEECH_MODULE] != 0) {
        GameSpeech *gamespeech = static_cast<GameSpeech *>(m_SpeechModule[COPSPEECH_MODULE]);
        {
            ScheduledSpeechEvent *curr = gamespeech->GetCurrentEvent();
            if (curr != 0 && curr->ID == event_id) {
                return true;
            }
        }
    }
    return false;
}


bool Speech::Manager::IsCopSpeechBusy()
{
    bool module_busy = false;
    GameSpeech *gamespeech = static_cast<GameSpeech *>(m_SpeechModule[COPSPEECH_MODULE]);
    bool speech_busy;
    if (gamespeech != 0) {
        speech_busy = gamespeech->IsBusy();
        if (speech_busy || !gamespeech->DonePlaying()) {
            module_busy = true;
        }
    }
    if (!module_busy) {
        return false;
    }
    return true;
}

float Speech::Manager::mProbPlayback = 1.0f;


bool Speech::Manager::IsCacheable(SPCHType_1_EventID id)
{
    const unsigned int key = mHashMap.GetHash(id);
    if (key) {
        Attrib::Gen::speech event(key, 0, 0);
        return event.cache_OnCreate();
    }
    return false;
}


float Speech::Manager::IsEventDead(ScheduledSpeechEvent* event)
{
    Attrib::Gen::speech data(mHashMap.GetHash(event->ID), 0, 0);
    const float enforce = data.EnforceDeadAir();
    if (enforce <= 0.0f) return -1.0f;
    const float elapsed = static_cast<float>((WorldTimer - event->finish_time).GetPackedTime()) * 0.00025f;
    return elapsed >= enforce ? -1.0f : static_cast<float>(enforce - elapsed);
}


bool Speech::Manager::CanPlayback(Attrib::Gen::speech& event)
{
    if (GetHistory().GetCount(event.SpeechID()) == 0) return true;
    static Attrib::Gen::speechtune tune(static_cast<const Attrib::Collection*>(0), 0, 0);
    if (!tune.IsValid()) tune.ChangeWithDefault(0);
    const float probability = Sim::GetRandom()._SimRandom_FloatRange(1.0f);
    return probability <= mProbPlayback;
}


void Speech::Manager::CalcProbPlayback()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai) return;
    float probability = 0.0f;
    if (ai->GetPursuitDuration() >= ai->GetTune().SpeechDropoffRamp().x &&
        ai->GetPursuitDuration() <= ai->GetTune().SpeechDropoffRamp().y) {
        probability = 1.0f - (ai->GetPursuitDuration() - ai->GetTune().SpeechDropoffRamp().x) /
            (ai->GetTune().SpeechDropoffRamp().y - ai->GetTune().SpeechDropoffRamp().x);
    } else if (ai->GetPursuitDuration() < ai->GetTune().SpeechDropoffRamp().x) {
        probability = 1.0f;
    } else if (ai->GetPursuitDuration() > ai->GetTune().SpeechDropoffRamp().y) {
        probability = 0.0f;
    }
    mProbPlayback = probability;
}


void Speech::Manager::PopulateHashMap()
{
    if (mHashMap.empty()) {
        const Attrib::Class* events = Attrib::Database::Get()->GetClass(Attrib::Gen::speech::ClassKey());
        unsigned int key = events->GetFirstCollection();
        while (key) {
            Attrib::Gen::speech event(key, 0, 0);
            mHashMap.Add(key, event.SpeechID());
            key = events->GetNextCollection(key);
        }
    }
    for (unsigned int index=0; index<mHashMap.size(); ++index) {
        const SpeechEventPair& event = mHashMap.at(index);
        mHashMap.GetID(event.hash);
        mHashMap.GetHash(event.id);
    }
}

#pragma bss_seg(push, ".bss$858")
Speech::SpeechHashIDMap Speech::Manager::mHashMap;
#pragma bss_seg(pop)

#pragma bss_seg(".bss$510")
Speech::EventHistory Speech::Manager::mGlobalHistory;
#pragma bss_seg()

int SPEECH_DISPLAY_HISTORY=0;
#pragma bss_seg(push, ".bss$857")
Speech::SchedSpchEvents Speech::Manager::mEvents[4];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X51")
Speech::SPCHEventList Speech::Manager::mEvtHistory;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$856")
Speech::ScheduledSpeechEvent* Speech::Manager::mCurrentEvent;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$859")
Speech::SampleReqList Speech::Manager::mSampleRequests;
#pragma bss_seg(pop)
int SPCH_Choose(unsigned int channel);
int SPCH_Play(unsigned int channel);

Speech::SpeechValRtnType Speech::Manager::PostValidate(ScheduledSpeechEvent* evt,unsigned int mask)
{
    if (!evt) return kDitchEvt;
    History* history=mGlobalHistory.Find(evt->ID);
    Attrib::Gen::speech event(mHashMap.GetHash(evt->ID),0,0);
    SoundAI* ai=SoundAI::Get();
    struct EventTime { static long double Elapsed(Timer since) {
        const unsigned int ticks=static_cast<unsigned int>(WorldTimer.GetPackedTime())-
            static_cast<unsigned int>(since.GetPackedTime());
        return static_cast<long double>(static_cast<int>(ticks))*0.00025f;
    } };
    if (evt->flags&2) {
        const float delay=event.InitDelay();
        const Timer now=WorldTimer;
        if (EventTime::Elapsed(evt->entry_time)<delay) return kDeferEvt;
        evt->entry_time=now;
        evt->flags=static_cast<short>(evt->flags&~2);
    }
    if (EventTime::Elapsed(evt->entry_time)>event.expiry() && (mask&1)) return kDitchEvt;
    if (event.MaxPlayback()>-1 && (mask&2)) {
        const int& limit=event.MaxPlayback();
        const int count=mGlobalHistory.GetCount(evt->ID);
        if (count>limit) return kDitchEvt;
    }
    if (mask&4) {
        if (event.DeadAir()>0.0f) {
            const float& deadAir=event.DeadAir();
            if (m_deadair<deadAir) return kDeferEvt;
        }
    }
    if (history->count>0 && (mask&8) && EventTime::Elapsed(history->time)<event.Interval()) return kDeferEvt;
    if (evt->actor && evt->actor->GetDistance()>event.CullingRange() && (mask&0x10)) return kDeferEvt;
    if (event.Num_DepFollow()>0 && (mask&0x20)) {
        bool allowed=false;
        if (event.DependencyWindow()>0.0f) {
            for (unsigned int index=0;index<event.Num_DepFollow();++index) {
                Attrib::Gen::speech dependency(event.DepFollow(index).GetCollectionKey(),0,0);
                const SPCHType_1_EventID id=dependency.SpeechID();
                const Timer last=mGlobalHistory.GetTime(id);
                const int count=mGlobalHistory.GetCount(dependency.SpeechID());
                const bool playing=IsCopSpeechPlaying(dependency.SpeechID());
                if ((EventTime::Elapsed(last)<event.DependencyWindow() && count>0) || playing) {
                    allowed=true;
                    break;
                }
            }
        }
        else {
            if (mEvtHistory.empty()) return kDeferEvt;
            const unsigned int last=mHashMap.GetHash(mEvtHistory.front());
            for (unsigned int index=0;index<event.Num_DepFollow();++index) {
                Attrib::Gen::speech dependency(event.DepFollow(index).GetCollectionKey(),0,0);
                const bool playing=IsCopSpeechPlaying(dependency.SpeechID());
                if (dependency.GetCollection()==last || playing) {
                    allowed=true;
                    break;
                }
            }
        }
        if (!allowed) return kDeferEvt;
    }
    if (event.OnScreenOnly() && (mask&0x40) && evt->actor) {
        ISimable* owner=ISimable::FindInstance(evt->actor->GetHandle());
        if (owner) {
            IRenderable* renderable=owner->PcQueryInterface<IRenderable>();
            if (renderable && !renderable->InView()) return kDeferEvt;
        }
    }
    if (event.reqLOS() && (mask&0x80) && evt->actor && !evt->actor->HasLOS()) return kDeferEvt;
    const short heat=static_cast<short>(ai->GetHeat());
    if ((heat>event.MaxHeat() || heat<event.MinHeat()) && (mask&0x100)) return kDeferEvt;
    const float speed=std::fabs(ai->GetPlayerSpeed());
    if ((speed<event.MinPlayerSpeed() || speed>event.MaxPlayerSpeed()) && (mask&0x200)) return kDeferEvt;
    return kKeepEvt;
}

Speech::SpeechValRtnType Speech::Manager::PreValidate(ScheduledSpeechEvent& evt)
{
    if (evt.flags&1) return kDeferEvt;
    Attrib::Gen::speech event(mHashMap.GetHash(evt.ID),0,0);
    if (evt.flags&2) {
        const float delay=event.InitDelay();
        const Timer now=WorldTimer;
        const float elapsed=static_cast<float>((now-evt.entry_time).GetPackedTime())*0.00025f;
        if (elapsed<delay) return kDeferEvt;
        evt.entry_time=now;
        evt.flags=static_cast<short>(evt.flags&~2);
    }
    if (event.interrupt()) {
        const SpeechValRtnType result=PostValidate(&evt,0xFFFFFFFFu);
        if (result==kKeepEvt) return kIntEvt;
        return result;
    }
    return kKeepEvt;
}


void Speech::Manager::Update(float t)
{
    static unsigned int max_samplerequests=0;
    m_timestep=t;
    m_frameindex=0;
    switch (m_speechMode) {
    case SPEECH_SPLITSCREEN_MODE:
        if (m_SpeechModule[NISSFX_MODULE] && IsNISAudioEnabled)
            m_SpeechModule[NISSFX_MODULE]->Update();
        break;
    case SPEECH_GAME_MODE:
        if (m_SpeechModule[NISSFX_MODULE] && IsNISAudioEnabled)
            m_SpeechModule[NISSFX_MODULE]->Update();
        if (m_SpeechModule[COPSPEECH_MODULE] && IsSpeechEnabled) {
            m_deadair=g_EAXIsPaused() ? 65535.0f : (WorldTimer-GetTimeSinceLastEvent(COPSPEECH_MODULE)).GetSeconds();
            CalcProbPlayback();
            const bool track_streamer_busy=TheTrackStreamer.GetLoadingBacklog()>=1.0f;
            if (mSampleRequests.size()>0 && !track_streamer_busy) {
                for (int ndx=0; ndx<4; ++ndx) {
                    for (SchedSpchEvents::iterator i=mEvents[ndx].begin(); i!=mEvents[ndx].end(); ++i)
                        if ((*i)->flags&1) (*i)->flags=static_cast<short>((*i)->flags&~1);
                }
                if (mSampleRequests.size()>max_samplerequests)
                    max_samplerequests=mSampleRequests.size();
                m_SpeechModule[COPSPEECH_MODULE]->SampleRequestCallback(0);
            }
            m_SpeechModule[COPSPEECH_MODULE]->Update();
            if (SPEECH_DISPLAY_HISTORY) {
                for (SPCHEventList::iterator i=mEvtHistory.begin(); i!=mEvtHistory.end(); ++i) {
                    const SPCHType_1_EventID id=*i;
                    if (mGlobalHistory.Find(id)) {
                        Attrib::Gen::speech event(mHashMap.GetHash(id),0,0);
                    }
                }
            }
        }
        break;
    default: break;
    }
}


bool Speech::Manager::HasBeenSaid(SPCHType_1_EventID event_id)
{
    for (SPCHEventList::iterator i=mEvtHistory.begin(); i!=mEvtHistory.end(); ++i)
        if (*i==event_id) return true;
    return false;
}


Speech::ScheduledSpeechEvent* Speech::Manager::GetCorrelatedEvent(SpeechSampleData* sample)
{
    if (mEvents[2].size()>0) {
        for (SchedSpchEvents::iterator i=mEvents[2].begin(); i!=mEvents[2].end(); ++i) {
            ScheduledSpeechEvent* event=*i;
            if (event->assoc_samples_count>0)
                for (short index=0; index!=7; ++index)
                    if (event->assoc_samples[index]==sample) return event;
        }
    }
    return 0;
}


void Speech::Manager::Expire(ScheduledSpeechEvent* event)
{
    if (!event) return;
    for (SchedSpchEvents::iterator i=mEvents[2].begin(); i!=mEvents[2].end(); ++i) {
        if (*i==event) {
            mEvents[2].erase(i);
            return;
        }
    }
}


int Speech::Manager::FlushSpeechForActor(EAXCharacter* actor)
{
    int count=0;
    if (actor) {
        for (int ndx=0; ndx<4; ++ndx) {
            if (mEvents[ndx].size()>0) {
                for (SchedSpchEvents::iterator i=mEvents[ndx].begin(); i!=mEvents[ndx].end();) {
                    if ((*i)->actor && (*i)->actor==actor) {
                        (*i)->actor=0;
                        ++count;
                    } else ++i;
                }
            }
        }
        if (mCurrentEvent && mCurrentEvent->actor==actor) mCurrentEvent->actor=0;
        ScheduledSpeechEvent* current=static_cast<GameSpeech*>(m_SpeechModule[COPSPEECH_MODULE])->GetCurrentEvent();
        if (current && current->actor && current->actor==actor) current->actor=0;
    }
    return count;
}


void Speech::Manager::NotifyEventCompletion(ScheduledSpeechEvent* evt, bool playback_complete)
{
    if (!evt) return;
    unsigned short speaker_id=static_cast<unsigned short>(evt->actor ? evt->actor->GetSpeakerID() : 0);
    mLastSpeakerID=speaker_id>1 ? speaker_id : mLastSpeakerID;
    if (!playback_complete) {
        mGlobalHistory.Touch(evt->ID,speaker_id);
        mEvtHistory.push_front(evt->ID);
        if (mEvtHistory.size()>10) mEvtHistory.pop_back();
    } else {
        MNotifySpeechStatus(evt).Send(UCrc32(0x20D60DBFu));
        if (evt->ID==kSPCH1_EventID_CellCall)
            MNotifyCellCallComplete().Send(UCrc32(0x20D60DBFu));
    }
}


Csis::Result Speech::Manager::IndirectSpeechEvent(ScheduledSpeechEvent* evt, bool test_only)
{
    if (!IsSpeechEnabled || m_speechMode==SPEECH_SPLITSCREEN_MODE || !evt)
        return Csis::RESULT_ERR_ALLOCATE;
    Csis::Result result=Csis::Function::Call(evt->fh,evt->GetData(0));
    if (result<0) {
        evt->fh->Set(evt->iid);
        result=Csis::Function::Call(evt->fh,evt->GetData(0));
    }
    mCurrentEvent=evt;
    if (SPCH_Choose(m_SpeechModule[COPSPEECH_MODULE]->GetChannel())) {
        if (!test_only) {
            evt->assoc_samples_count=static_cast<unsigned char>(SPCH_Play(m_SpeechModule[COPSPEECH_MODULE]->GetChannel()));
            if (!evt->assoc_samples_count) result=Csis::RESULT_ERR_ALLOCATE;
        }
    } else result=Csis::RESULT_ERR_NOTFOUND;
    return result;
}


bool Speech::Manager::IsQueued(SPCHType_1_EventID event_id, int indices)
{
    const int first=indices==4 ? 0 : indices;
    const int last=indices==4 ? 4 : indices+1;
    for (int ndx=first; ndx<last; ++ndx) {
        if (mEvents[ndx].size()>0) {
            for (SchedSpchEvents::iterator i=mEvents[ndx].begin(); i!=mEvents[ndx].end(); ++i)
                if ((*i)->ID==event_id) return true;
        }
    }
    return false;
}


bool Speech::Manager::RecallSpeechEvent(SPCHType_1_EventID recall_id)
{
    bool recalled=false;
    for (int ndx=0; ndx<4; ++ndx) {
        if (mEvents[ndx].size()>0) {
            for (SchedSpchEvents::iterator i=mEvents[ndx].begin(); i!=mEvents[ndx].end();) {
                if ((*i)->ID==recall_id) {
                    delete *i;
                    i=mEvents[ndx].erase(i);
                    recalled=true;
                } else ++i;
            }
        }
    }
    return recalled;
}



template <class DATA> void Speech::Manager::ScheduleSpeech(DATA& data, Csis::InterfaceId& iid, Csis::FunctionHandle& fh, EAXCharacter* actor)
{
    ScheduleSpeechPartII(sizeof(DATA), &data, iid, fh, actor);
}

// PC 0070E570; complete queue and request-buffer cleanup.
void Speech::Manager::ClearPlayback()
{
    for (int index = 0; index < 4; ++index) {
        if (!mEvents[index].empty()) {
            for (SchedSpchEvents::iterator event = mEvents[index].begin();
                 event != mEvents[index].end(); ++event)
                delete *event;
            UTL::Std::vector<ScheduledSpeechEvent*, _type_SchedSpchEvents>().swap(mEvents[index]);
        }
    }
    UTL::Std::vector<SPCHSampleRequest, _type_SampleReqList>().swap(mSampleRequests);
}

// PC 0070F230; the game-mode branch intentionally falls through to NIS teardown.
void Speech::Manager::Destroy()
{
    switch (m_speechMode) {
    case SPEECH_GAME_MODE:
        delete m_SpeechModule[COPSPEECH_MODULE];
        m_SpeechModule[COPSPEECH_MODULE] = 0;
        
    case SPEECH_SPLITSCREEN_MODE:
        if (m_SpeechModule[NISSFX_MODULE]) {
            delete m_SpeechModule[NISSFX_MODULE];
            m_SpeechModule[NISSFX_MODULE] = 0;
        }
        break;
    default:
        break;
    }
    if (m_SPEECH_bankPtrMem) {
        gAudioMemoryManager.FreeMemory(m_SPEECH_bankPtrMem);
        m_SPEECH_bankPtrMem = 0;
    }
    ClearPlayback();
    mEvtHistory.clear();
    mGlobalHistory.clear();
    UTL::Std::vector<SPCHSampleRequest, _type_SampleReqList>().swap(mSampleRequests);
}

// Original private static field, raw FDR28/01663C94; native 00992710.
Timer Speech::Manager::mSampleReqTimer;

void Speech::Manager::ServiceFilteredEvents()
{
    if (mEvents[1].empty()) return;
    // The PC comparison uses pointer values, with no priority comparator.
    std::sort(mEvents[1].begin(), mEvents[1].end());
    for (SchedSpchEvents::iterator i = mEvents[1].begin(); i != mEvents[1].end();) {
        ScheduledSpeechEvent* this_event = *i;
        if (this_event->assoc_samples_count < 1) {
            Csis::Result rval = IndirectSpeechEvent(this_event, false);
            if (static_cast<int>(rval) == -5) {
                delete this_event;
                i = mEvents[1].erase(i);
                continue;
            }
            if (static_cast<int>(rval) == -2) {
                if (PostValidate(this_event, 1) != kDitchEvt)
                    mEvents[0].insert(mEvents[0].begin(), this_event);
            } else mEvents[2].push_back(this_event);
        }
        ++i;
    }
    UTL::Std::vector<ScheduledSpeechEvent*, _type_SchedSpchEvents>().swap(mEvents[1]);
}

unsigned int Speech::Manager::SampleRequestCallback(SPCHType_SampleRequestData* data)
{
    if (m_speechDisable) return 0;
    if (data->channel == 2)
        return m_SpeechModule[NISSFX_MODULE]->SampleRequestCallback(data);
    if (data->channel != 0) return 0;
    if (mSampleRequests.empty()) mSampleReqTimer = RealTimer;
    const SPCHType_1_EventID event_id = static_cast<SPCHType_1_EventID>(data->eventSpec.eventID);
    const bool track_streamer_busy = TheTrackStreamer.GetLoadingBacklog() >= 1.0f;
    if (track_streamer_busy) mCurrentEvent->flags = static_cast<short>(mCurrentEvent->flags | 1);
    if (gSpeechCache.IsCached(data, false)) {
        SpeechSampleData* sample = gSpeechCache.GetSample(m_SpeechModule[COPSPEECH_MODULE], data);
        if (sample) mCurrentEvent->AddSample(sample, 0xff);
    } else if (IsCacheable(event_id)) {
        SPCHSampleRequest new_req;
        new_req.data = *data;
        new_req.offset = m_SpeechModule[COPSPEECH_MODULE]->GetBankOffset(data->bankNum) + data->sampleOffset;
        new_req.owner = mCurrentEvent;
        new_req.sample_index = mCurrentEvent->ReserveSample();
        mSampleRequests.push_back(new_req);
    } else {
        SpeechSampleData* sample = gSpeechCache.GetUncached(m_SpeechModule[COPSPEECH_MODULE], data);
        mCurrentEvent->AddSample(sample, 0xff);
    }
    return 0;
}

namespace Csis {
extern InterfaceId AcknowledgeId; extern FunctionHandle gAcknowledgeHandle;
extern InterfaceId Setup_SpotterId; extern FunctionHandle gSetup_SpotterHandle;
extern InterfaceId Setup_SpotterWantedId; extern FunctionHandle gSetup_SpotterWantedHandle;
extern InterfaceId Setup_SpotterReplyId; extern FunctionHandle gSetup_SpotterReplyHandle;
extern InterfaceId Setup_AttmptVehStpId; extern FunctionHandle gSetup_AttmptVehStpHandle;
extern InterfaceId Setup_DispGoAheadId; extern FunctionHandle gSetup_DispGoAheadHandle;
extern InterfaceId Setup_PrimaryEngageId; extern FunctionHandle gSetup_PrimaryEngageHandle;
extern InterfaceId Setup_InitPursuitId; extern FunctionHandle gSetup_InitPursuitHandle;
extern InterfaceId Setup_SuspectConfirmedId; extern FunctionHandle gSetup_SuspectConfirmedHandle;
extern InterfaceId Setup_ReInitPursuitId; extern FunctionHandle gSetup_ReInitPursuitHandle;
extern InterfaceId Setup_VehicleReportId; extern FunctionHandle gSetup_VehicleReportHandle;
extern InterfaceId Setup_VehicleReportTagId; extern FunctionHandle gSetup_VehicleReportTagHandle;
extern InterfaceId Setup_DispVehDescripId; extern FunctionHandle gSetup_DispVehDescripHandle;
extern InterfaceId Setup_DispVehDescripVinylsId; extern FunctionHandle gSetup_DispVehDescripVinylsHandle;
extern InterfaceId Setup_DispNoVehDescripId; extern FunctionHandle gSetup_DispNoVehDescripHandle;
extern InterfaceId Setup_DispCustPaintId; extern FunctionHandle gSetup_DispCustPaintHandle;
extern InterfaceId Setup_MoreDetailsId; extern FunctionHandle gSetup_MoreDetailsHandle;
extern InterfaceId Setup_LocationReportId; extern FunctionHandle gSetup_LocationReportHandle;
extern InterfaceId Setup_BullhornPrefixId; extern FunctionHandle gSetup_BullhornPrefixHandle;
extern InterfaceId Setup_BullhornId; extern FunctionHandle gSetup_BullhornHandle;
extern InterfaceId Setup_SelfStrategyId; extern FunctionHandle gSetup_SelfStrategyHandle;
extern InterfaceId Setup_InitialCallForBUId; extern FunctionHandle gSetup_InitialCallForBUHandle;
extern InterfaceId Setup_InitialCallForBU_MSId; extern FunctionHandle gSetup_InitialCallForBU_MSHandle;
extern InterfaceId Backup_CallForBUId; extern FunctionHandle gBackup_CallForBUHandle;
extern InterfaceId Backup_UnitBUReplyId; extern FunctionHandle gBackup_UnitBUReplyHandle;
extern InterfaceId Backup_DispBackupReplyId; extern FunctionHandle gBackup_DispBackupReplyHandle;
extern InterfaceId Backup_CallForSwarmingId; extern FunctionHandle gBackup_CallForSwarmingHandle;
extern InterfaceId Backup_DispBUETAId; extern FunctionHandle gBackup_DispBUETAHandle;
extern InterfaceId Backup_DispHeliBUETAId; extern FunctionHandle gBackup_DispHeliBUETAHandle;
extern InterfaceId Backup_BUReminderId; extern FunctionHandle gBackup_BUReminderHandle;
extern InterfaceId Backup_NegativeBUReplyId; extern FunctionHandle gBackup_NegativeBUReplyHandle;
extern InterfaceId Backup_DispBackupUpdateId; extern FunctionHandle gBackup_DispBackupUpdateHandle;
extern InterfaceId Backup_BUArrivesId; extern FunctionHandle gBackup_BUArrivesHandle;
extern InterfaceId StaticRoadblock_CallForRBId; extern FunctionHandle gStaticRoadblock_CallForRBHandle;
extern InterfaceId StaticRoadblock_RBReminderId; extern FunctionHandle gStaticRoadblock_RBReminderHandle;
extern InterfaceId StaticRoadblock_NegativeRBReplyId; extern FunctionHandle gStaticRoadblock_NegativeRBReplyHandle;
extern InterfaceId StaticRoadblock_DispRBReplyId; extern FunctionHandle gStaticRoadblock_DispRBReplyHandle;
extern InterfaceId StaticRoadblock_DispRBUpdateId; extern FunctionHandle gStaticRoadblock_DispRBUpdateHandle;
extern InterfaceId StaticRoadblock_PursuitApproachingId; extern FunctionHandle gStaticRoadblock_PursuitApproachingHandle;
extern InterfaceId StaticRoadblock_RBApproachId; extern FunctionHandle gStaticRoadblock_RBApproachHandle;
extern InterfaceId StaticRoadblock_RBEngageId; extern FunctionHandle gStaticRoadblock_RBEngageHandle;
extern InterfaceId StaticRoadblock_RBAvertedId; extern FunctionHandle gStaticRoadblock_RBAvertedHandle;
extern InterfaceId StaticRoadblock_CallForRB_subId; extern FunctionHandle gStaticRoadblock_CallForRB_subHandle;
extern InterfaceId StaticRoadblock_DispSubRBId; extern FunctionHandle gStaticRoadblock_DispSubRBHandle;
extern InterfaceId Projectile_CallForSafetyId; extern FunctionHandle gProjectile_CallForSafetyHandle;
extern InterfaceId Projectile_ProjectileLaunchId; extern FunctionHandle gProjectile_ProjectileLaunchHandle;
extern InterfaceId Projectile_ProjectileHitId; extern FunctionHandle gProjectile_ProjectileHitHandle;
extern InterfaceId Projectile_ProjectileMissId; extern FunctionHandle gProjectile_ProjectileMissHandle;
extern InterfaceId RollingStrategy_InitStrategyId; extern FunctionHandle gRollingStrategy_InitStrategyHandle;
extern InterfaceId RollingStrategy_CallToPositionId; extern FunctionHandle gRollingStrategy_CallToPositionHandle;
extern InterfaceId RollingStrategy_CallToPositionRemId; extern FunctionHandle gRollingStrategy_CallToPositionRemHandle;
extern InterfaceId RollingStrategy_StrategyExecuteId; extern FunctionHandle gRollingStrategy_StrategyExecuteHandle;
extern InterfaceId Outcome_AnticipateFailId; extern FunctionHandle gOutcome_AnticipateFailHandle;
extern InterfaceId Outcome_AnticipateSuccessId; extern FunctionHandle gOutcome_AnticipateSuccessHandle;
extern InterfaceId Outcome_OutcomeFailId; extern FunctionHandle gOutcome_OutcomeFailHandle;
extern InterfaceId Outcome_StrategyResetId; extern FunctionHandle gOutcome_StrategyResetHandle;
extern InterfaceId Arrest_BullhornArrestId; extern FunctionHandle gArrest_BullhornArrestHandle;
extern InterfaceId Arrest_ArrestId; extern FunctionHandle gArrest_ArrestHandle;
extern InterfaceId Arrest_DispArrestReplyId; extern FunctionHandle gArrest_DispArrestReplyHandle;
extern InterfaceId AnytimeEvents_CollisionWorldId; extern FunctionHandle gAnytimeEvents_CollisionWorldHandle;
extern InterfaceId AnytimeEvents_CollWorld_CiviId; extern FunctionHandle gAnytimeEvents_CollWorld_CiviHandle;
extern InterfaceId AnytimeEvents_CollWorld_SpinId; extern FunctionHandle gAnytimeEvents_CollWorld_SpinHandle;
extern InterfaceId AnytimeEvents_CollWorld_AirId; extern FunctionHandle gAnytimeEvents_CollWorld_AirHandle;
extern InterfaceId AnytimeEvents_CollWorld_FlipId; extern FunctionHandle gAnytimeEvents_CollWorld_FlipHandle;
extern InterfaceId AnytimeEvents_DispPursuitUpdateId; extern FunctionHandle gAnytimeEvents_DispPursuitUpdateHandle;
extern InterfaceId AnytimeEvents_PursuitUpdateRepId; extern FunctionHandle gAnytimeEvents_PursuitUpdateRepHandle;
extern InterfaceId AnytimeEvents_Disp911ReportId; extern FunctionHandle gAnytimeEvents_Disp911ReportHandle;
extern InterfaceId AnytimeEvents_Disp911CsPntId; extern FunctionHandle gAnytimeEvents_Disp911CsPntHandle;
extern InterfaceId AnytimeEvents_Disp911NoDescripId; extern FunctionHandle gAnytimeEvents_Disp911NoDescripHandle;
extern InterfaceId AnytimeEvents_Unit911ReplyId; extern FunctionHandle gAnytimeEvents_Unit911ReplyHandle;
extern InterfaceId AnytimeEvents_SuspectUTurnId; extern FunctionHandle gAnytimeEvents_SuspectUTurnHandle;
extern InterfaceId AnytimeEvents_SuspectOutrunId; extern FunctionHandle gAnytimeEvents_SuspectOutrunHandle;
extern InterfaceId AnytimeEvents_LostVisualId; extern FunctionHandle gAnytimeEvents_LostVisualHandle;
extern InterfaceId AnytimeEvents_RegainVisualId; extern FunctionHandle gAnytimeEvents_RegainVisualHandle;
extern InterfaceId AnytimeEvents_LostSuspectId; extern FunctionHandle gAnytimeEvents_LostSuspectHandle;
extern InterfaceId AnytimeEvents_DispBreakAwayId; extern FunctionHandle gAnytimeEvents_DispBreakAwayHandle;
extern InterfaceId AnytimeEvents_DispTimeExpiredId; extern FunctionHandle gAnytimeEvents_DispTimeExpiredHandle;
extern InterfaceId AnytimeEvents_DispPursuitEscalationId; extern FunctionHandle gAnytimeEvents_DispPursuitEscalationHandle;
extern InterfaceId AnytimeEvents_DispPursEscGenId; extern FunctionHandle gAnytimeEvents_DispPursEscGenHandle;
extern InterfaceId AnytimeEvents_UnitDisabledId; extern FunctionHandle gAnytimeEvents_UnitDisabledHandle;
extern InterfaceId AnytimeEvents_CallForEVId; extern FunctionHandle gAnytimeEvents_CallForEVHandle;
extern InterfaceId AnytimeEvents_DispEVReplyId; extern FunctionHandle gAnytimeEvents_DispEVReplyHandle;
extern InterfaceId AnytimeEvents_IntentToRamId; extern FunctionHandle gAnytimeEvents_IntentToRamHandle;
extern InterfaceId AnytimeEvents_BailoutId; extern FunctionHandle gAnytimeEvents_BailoutHandle;
extern InterfaceId AnytimeEvents_BailoutDenyId; extern FunctionHandle gAnytimeEvents_BailoutDenyHandle;
extern InterfaceId AnytimeEvents_FocusChangeId; extern FunctionHandle gAnytimeEvents_FocusChangeHandle;
extern InterfaceId AnytimeEvents_SuspectBehaviourId; extern FunctionHandle gAnytimeEvents_SuspectBehaviourHandle;
extern InterfaceId AnytimeEvents_DriverHistoryId; extern FunctionHandle gAnytimeEvents_DriverHistoryHandle;
extern InterfaceId AnytimeEvents_OffroadMomentId; extern FunctionHandle gAnytimeEvents_OffroadMomentHandle;
extern InterfaceId AnytimeEvents_SpottedId; extern FunctionHandle gAnytimeEvents_SpottedHandle;
extern InterfaceId AnytimeEvents_SuspectBrakeId; extern FunctionHandle gAnytimeEvents_SuspectBrakeHandle;
extern InterfaceId AnytimeEvents_WeatherReportId; extern FunctionHandle gAnytimeEvents_WeatherReportHandle;
extern InterfaceId AnytimeEvents_HeatJumpId; extern FunctionHandle gAnytimeEvents_HeatJumpHandle;
extern InterfaceId AnytimeEvents_DirectionHighId; extern FunctionHandle gAnytimeEvents_DirectionHighHandle;
extern InterfaceId AnytimeEvents_DispJurisShiftId; extern FunctionHandle gAnytimeEvents_DispJurisShiftHandle;
extern InterfaceId HeliSpecific_HeliSelfStrategyId; extern FunctionHandle gHeliSpecific_HeliSelfStrategyHandle;
extern InterfaceId HeliSpecific_HeliLostVisualId; extern FunctionHandle gHeliSpecific_HeliLostVisualHandle;
extern InterfaceId HeliSpecific_HeliIntentToBailId; extern FunctionHandle gHeliSpecific_HeliIntentToBailHandle;
extern InterfaceId HeliSpecific_HeliBailoutId; extern FunctionHandle gHeliSpecific_HeliBailoutHandle;
extern InterfaceId HeliSpecific_HeliSwarmingId; extern FunctionHandle gHeliSpecific_HeliSwarmingHandle;
extern InterfaceId HeliSpecific_HeliSpotterId; extern FunctionHandle gHeliSpecific_HeliSpotterHandle;
extern InterfaceId HeliSpecific_HeliHazardAlertId; extern FunctionHandle gHeliSpecific_HeliHazardAlertHandle;
extern InterfaceId HeliSpecific_HeliQuadrentId; extern FunctionHandle gHeliSpecific_HeliQuadrentHandle;
extern InterfaceId HeliSpecific_HeliQuadrentMovingId; extern FunctionHandle gHeliSpecific_HeliQuadrentMovingHandle;
extern InterfaceId HeliSpecific_HeliBullhornArrestId; extern FunctionHandle gHeliSpecific_HeliBullhornArrestHandle;
extern InterfaceId E3_Events_E3_SetupId; extern FunctionHandle gE3_Events_E3_SetupHandle;
extern InterfaceId Interrupts_InterruptId; extern FunctionHandle gInterrupts_InterruptHandle;
extern InterfaceId Interrupts_InterruptRamId; extern FunctionHandle gInterrupts_InterruptRamHandle;
extern InterfaceId Interrupts_InterruptRam_REId; extern FunctionHandle gInterrupts_InterruptRam_REHandle;
extern InterfaceId Interrupts_InterruptRam_HOId; extern FunctionHandle gInterrupts_InterruptRam_HOHandle;
extern InterfaceId Interrupts_InterruptRam_SSId; extern FunctionHandle gInterrupts_InterruptRam_SSHandle;
extern InterfaceId Interrupts_InterruptRam_TBId; extern FunctionHandle gInterrupts_InterruptRam_TBHandle;
extern InterfaceId Interrupts_InterruptRamHighId; extern FunctionHandle gInterrupts_InterruptRamHighHandle;
extern InterfaceId Interrupts_StaticInterruptId; extern FunctionHandle gInterrupts_StaticInterruptHandle;
extern InterfaceId Interrupts_RegainVisualInterruptId; extern FunctionHandle gInterrupts_RegainVisualInterruptHandle;
extern InterfaceId CellCallId; extern FunctionHandle gCellCallHandle;
extern InterfaceId ExtraCops_SwarmingReplyId; extern FunctionHandle gExtraCops_SwarmingReplyHandle;
extern InterfaceId ExtraCops_SuperPursuitReplyId; extern FunctionHandle gExtraCops_SuperPursuitReplyHandle;
extern InterfaceId ExtraCops_SwarmingReplyFollowId; extern FunctionHandle gExtraCops_SwarmingReplyFollowHandle;
extern InterfaceId ExtraCops_QuadrentFormingId; extern FunctionHandle gExtraCops_QuadrentFormingHandle;
extern InterfaceId ExtraCops_SuspectPossiblyGoneId; extern FunctionHandle gExtraCops_SuspectPossiblyGoneHandle;
extern InterfaceId ExtraCops_QuadrentMovingId; extern FunctionHandle gExtraCops_QuadrentMovingHandle;
extern InterfaceId ExtraCops_OtherLeadId; extern FunctionHandle gExtraCops_OtherLeadHandle;
extern InterfaceId ExtraCops_PossibleSuspectId; extern FunctionHandle gExtraCops_PossibleSuspectHandle;
extern InterfaceId ExtraCops_WrongSuspectId; extern FunctionHandle gExtraCops_WrongSuspectHandle;
extern InterfaceId ExtraCops_SuspectGoneId; extern FunctionHandle gExtraCops_SuspectGoneHandle;
extern InterfaceId ExtraCops_RBWarningId; extern FunctionHandle gExtraCops_RBWarningHandle;
extern InterfaceId ExtraCops_RBPositionId; extern FunctionHandle gExtraCops_RBPositionHandle;
extern InterfaceId ExtraCops_ExtraRBEngageId; extern FunctionHandle gExtraCops_ExtraRBEngageHandle;
extern InterfaceId ExtraCops_ExtraRBAvertedId; extern FunctionHandle gExtraCops_ExtraRBAvertedHandle;
extern InterfaceId Cross_CrossBUReplyId; extern FunctionHandle gCross_CrossBUReplyHandle;
extern InterfaceId Cross_CrossFailReplyId; extern FunctionHandle gCross_CrossFailReplyHandle;
extern InterfaceId Cross_CrossRBFailReplyId; extern FunctionHandle gCross_CrossRBFailReplyHandle;
extern InterfaceId Cross_CrossPursuitEscId; extern FunctionHandle gCross_CrossPursuitEscHandle;
extern InterfaceId Cross_CrossSelfStrategyId; extern FunctionHandle gCross_CrossSelfStrategyHandle;
extern InterfaceId Cross_CrossMultiStrategyId; extern FunctionHandle gCross_CrossMultiStrategyHandle;
extern InterfaceId Cross_CrossBailoutDeny_subId; extern FunctionHandle gCross_CrossBailoutDeny_subHandle;
extern InterfaceId D_DayId; extern FunctionHandle gD_DayHandle;
extern InterfaceId DispIntroRaceId; extern FunctionHandle gDispIntroRaceHandle;
extern InterfaceId NIS_Select_StartId; extern FunctionHandle gNIS_Select_StartHandle;
extern InterfaceId SoundFX_SelectId; extern FunctionHandle gSoundFX_SelectHandle;
extern InterfaceId NIS_Select_BlacklistId; extern FunctionHandle gNIS_Select_BlacklistHandle;
extern InterfaceId NIS_Select_EndId; extern FunctionHandle gNIS_Select_EndHandle;
}

static Csis::Result PcRegisterCopSpeechFunctions()
{
    int result = static_cast<int>(Csis::gAcknowledgeHandle.Set(&Csis::AcknowledgeId));
    result |= static_cast<int>(Csis::gSetup_SpotterHandle.Set(&Csis::Setup_SpotterId));
    result |= static_cast<int>(Csis::gSetup_SpotterWantedHandle.Set(&Csis::Setup_SpotterWantedId));
    result |= static_cast<int>(Csis::gSetup_SpotterReplyHandle.Set(&Csis::Setup_SpotterReplyId));
    result |= static_cast<int>(Csis::gSetup_AttmptVehStpHandle.Set(&Csis::Setup_AttmptVehStpId));
    result |= static_cast<int>(Csis::gSetup_DispGoAheadHandle.Set(&Csis::Setup_DispGoAheadId));
    result |= static_cast<int>(Csis::gSetup_PrimaryEngageHandle.Set(&Csis::Setup_PrimaryEngageId));
    result |= static_cast<int>(Csis::gSetup_InitPursuitHandle.Set(&Csis::Setup_InitPursuitId));
    result |= static_cast<int>(Csis::gSetup_SuspectConfirmedHandle.Set(&Csis::Setup_SuspectConfirmedId));
    result |= static_cast<int>(Csis::gSetup_ReInitPursuitHandle.Set(&Csis::Setup_ReInitPursuitId));
    result |= static_cast<int>(Csis::gSetup_VehicleReportHandle.Set(&Csis::Setup_VehicleReportId));
    result |= static_cast<int>(Csis::gSetup_VehicleReportTagHandle.Set(&Csis::Setup_VehicleReportTagId));
    result |= static_cast<int>(Csis::gSetup_DispVehDescripHandle.Set(&Csis::Setup_DispVehDescripId));
    result |= static_cast<int>(Csis::gSetup_DispVehDescripVinylsHandle.Set(&Csis::Setup_DispVehDescripVinylsId));
    result |= static_cast<int>(Csis::gSetup_DispNoVehDescripHandle.Set(&Csis::Setup_DispNoVehDescripId));
    result |= static_cast<int>(Csis::gSetup_DispCustPaintHandle.Set(&Csis::Setup_DispCustPaintId));
    result |= static_cast<int>(Csis::gSetup_MoreDetailsHandle.Set(&Csis::Setup_MoreDetailsId));
    result |= static_cast<int>(Csis::gSetup_LocationReportHandle.Set(&Csis::Setup_LocationReportId));
    result |= static_cast<int>(Csis::gSetup_BullhornPrefixHandle.Set(&Csis::Setup_BullhornPrefixId));
    result |= static_cast<int>(Csis::gSetup_BullhornHandle.Set(&Csis::Setup_BullhornId));
    result |= static_cast<int>(Csis::gSetup_SelfStrategyHandle.Set(&Csis::Setup_SelfStrategyId));
    result |= static_cast<int>(Csis::gSetup_InitialCallForBUHandle.Set(&Csis::Setup_InitialCallForBUId));
    result |= static_cast<int>(Csis::gSetup_InitialCallForBU_MSHandle.Set(&Csis::Setup_InitialCallForBU_MSId));
    result |= static_cast<int>(Csis::gBackup_CallForBUHandle.Set(&Csis::Backup_CallForBUId));
    result |= static_cast<int>(Csis::gBackup_UnitBUReplyHandle.Set(&Csis::Backup_UnitBUReplyId));
    result |= static_cast<int>(Csis::gBackup_DispBackupReplyHandle.Set(&Csis::Backup_DispBackupReplyId));
    result |= static_cast<int>(Csis::gBackup_CallForSwarmingHandle.Set(&Csis::Backup_CallForSwarmingId));
    result |= static_cast<int>(Csis::gBackup_DispBUETAHandle.Set(&Csis::Backup_DispBUETAId));
    result |= static_cast<int>(Csis::gBackup_DispHeliBUETAHandle.Set(&Csis::Backup_DispHeliBUETAId));
    result |= static_cast<int>(Csis::gBackup_BUReminderHandle.Set(&Csis::Backup_BUReminderId));
    result |= static_cast<int>(Csis::gBackup_NegativeBUReplyHandle.Set(&Csis::Backup_NegativeBUReplyId));
    result |= static_cast<int>(Csis::gBackup_DispBackupUpdateHandle.Set(&Csis::Backup_DispBackupUpdateId));
    result |= static_cast<int>(Csis::gBackup_BUArrivesHandle.Set(&Csis::Backup_BUArrivesId));
    result |= static_cast<int>(Csis::gStaticRoadblock_CallForRBHandle.Set(&Csis::StaticRoadblock_CallForRBId));
    result |= static_cast<int>(Csis::gStaticRoadblock_RBReminderHandle.Set(&Csis::StaticRoadblock_RBReminderId));
    result |= static_cast<int>(Csis::gStaticRoadblock_NegativeRBReplyHandle.Set(&Csis::StaticRoadblock_NegativeRBReplyId));
    result |= static_cast<int>(Csis::gStaticRoadblock_DispRBReplyHandle.Set(&Csis::StaticRoadblock_DispRBReplyId));
    result |= static_cast<int>(Csis::gStaticRoadblock_DispRBUpdateHandle.Set(&Csis::StaticRoadblock_DispRBUpdateId));
    result |= static_cast<int>(Csis::gStaticRoadblock_PursuitApproachingHandle.Set(&Csis::StaticRoadblock_PursuitApproachingId));
    result |= static_cast<int>(Csis::gStaticRoadblock_RBApproachHandle.Set(&Csis::StaticRoadblock_RBApproachId));
    result |= static_cast<int>(Csis::gStaticRoadblock_RBEngageHandle.Set(&Csis::StaticRoadblock_RBEngageId));
    result |= static_cast<int>(Csis::gStaticRoadblock_RBAvertedHandle.Set(&Csis::StaticRoadblock_RBAvertedId));
    result |= static_cast<int>(Csis::gStaticRoadblock_CallForRB_subHandle.Set(&Csis::StaticRoadblock_CallForRB_subId));
    result |= static_cast<int>(Csis::gStaticRoadblock_DispSubRBHandle.Set(&Csis::StaticRoadblock_DispSubRBId));
    result |= static_cast<int>(Csis::gProjectile_CallForSafetyHandle.Set(&Csis::Projectile_CallForSafetyId));
    result |= static_cast<int>(Csis::gProjectile_ProjectileLaunchHandle.Set(&Csis::Projectile_ProjectileLaunchId));
    result |= static_cast<int>(Csis::gProjectile_ProjectileHitHandle.Set(&Csis::Projectile_ProjectileHitId));
    result |= static_cast<int>(Csis::gProjectile_ProjectileMissHandle.Set(&Csis::Projectile_ProjectileMissId));
    result |= static_cast<int>(Csis::gRollingStrategy_InitStrategyHandle.Set(&Csis::RollingStrategy_InitStrategyId));
    result |= static_cast<int>(Csis::gRollingStrategy_CallToPositionHandle.Set(&Csis::RollingStrategy_CallToPositionId));
    result |= static_cast<int>(Csis::gRollingStrategy_CallToPositionRemHandle.Set(&Csis::RollingStrategy_CallToPositionRemId));
    result |= static_cast<int>(Csis::gRollingStrategy_StrategyExecuteHandle.Set(&Csis::RollingStrategy_StrategyExecuteId));
    result |= static_cast<int>(Csis::gOutcome_AnticipateFailHandle.Set(&Csis::Outcome_AnticipateFailId));
    result |= static_cast<int>(Csis::gOutcome_AnticipateSuccessHandle.Set(&Csis::Outcome_AnticipateSuccessId));
    result |= static_cast<int>(Csis::gOutcome_OutcomeFailHandle.Set(&Csis::Outcome_OutcomeFailId));
    result |= static_cast<int>(Csis::gOutcome_StrategyResetHandle.Set(&Csis::Outcome_StrategyResetId));
    result |= static_cast<int>(Csis::gArrest_BullhornArrestHandle.Set(&Csis::Arrest_BullhornArrestId));
    result |= static_cast<int>(Csis::gArrest_ArrestHandle.Set(&Csis::Arrest_ArrestId));
    result |= static_cast<int>(Csis::gArrest_DispArrestReplyHandle.Set(&Csis::Arrest_DispArrestReplyId));
    result |= static_cast<int>(Csis::gAnytimeEvents_CollisionWorldHandle.Set(&Csis::AnytimeEvents_CollisionWorldId));
    result |= static_cast<int>(Csis::gAnytimeEvents_CollWorld_CiviHandle.Set(&Csis::AnytimeEvents_CollWorld_CiviId));
    result |= static_cast<int>(Csis::gAnytimeEvents_CollWorld_SpinHandle.Set(&Csis::AnytimeEvents_CollWorld_SpinId));
    result |= static_cast<int>(Csis::gAnytimeEvents_CollWorld_AirHandle.Set(&Csis::AnytimeEvents_CollWorld_AirId));
    result |= static_cast<int>(Csis::gAnytimeEvents_CollWorld_FlipHandle.Set(&Csis::AnytimeEvents_CollWorld_FlipId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DispPursuitUpdateHandle.Set(&Csis::AnytimeEvents_DispPursuitUpdateId));
    result |= static_cast<int>(Csis::gAnytimeEvents_PursuitUpdateRepHandle.Set(&Csis::AnytimeEvents_PursuitUpdateRepId));
    result |= static_cast<int>(Csis::gAnytimeEvents_Disp911ReportHandle.Set(&Csis::AnytimeEvents_Disp911ReportId));
    result |= static_cast<int>(Csis::gAnytimeEvents_Disp911CsPntHandle.Set(&Csis::AnytimeEvents_Disp911CsPntId));
    result |= static_cast<int>(Csis::gAnytimeEvents_Disp911NoDescripHandle.Set(&Csis::AnytimeEvents_Disp911NoDescripId));
    result |= static_cast<int>(Csis::gAnytimeEvents_Unit911ReplyHandle.Set(&Csis::AnytimeEvents_Unit911ReplyId));
    result |= static_cast<int>(Csis::gAnytimeEvents_SuspectUTurnHandle.Set(&Csis::AnytimeEvents_SuspectUTurnId));
    result |= static_cast<int>(Csis::gAnytimeEvents_SuspectOutrunHandle.Set(&Csis::AnytimeEvents_SuspectOutrunId));
    result |= static_cast<int>(Csis::gAnytimeEvents_LostVisualHandle.Set(&Csis::AnytimeEvents_LostVisualId));
    result |= static_cast<int>(Csis::gAnytimeEvents_RegainVisualHandle.Set(&Csis::AnytimeEvents_RegainVisualId));
    result |= static_cast<int>(Csis::gAnytimeEvents_LostSuspectHandle.Set(&Csis::AnytimeEvents_LostSuspectId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DispBreakAwayHandle.Set(&Csis::AnytimeEvents_DispBreakAwayId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DispTimeExpiredHandle.Set(&Csis::AnytimeEvents_DispTimeExpiredId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DispPursuitEscalationHandle.Set(&Csis::AnytimeEvents_DispPursuitEscalationId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DispPursEscGenHandle.Set(&Csis::AnytimeEvents_DispPursEscGenId));
    result |= static_cast<int>(Csis::gAnytimeEvents_UnitDisabledHandle.Set(&Csis::AnytimeEvents_UnitDisabledId));
    result |= static_cast<int>(Csis::gAnytimeEvents_CallForEVHandle.Set(&Csis::AnytimeEvents_CallForEVId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DispEVReplyHandle.Set(&Csis::AnytimeEvents_DispEVReplyId));
    result |= static_cast<int>(Csis::gAnytimeEvents_IntentToRamHandle.Set(&Csis::AnytimeEvents_IntentToRamId));
    result |= static_cast<int>(Csis::gAnytimeEvents_BailoutHandle.Set(&Csis::AnytimeEvents_BailoutId));
    result |= static_cast<int>(Csis::gAnytimeEvents_BailoutDenyHandle.Set(&Csis::AnytimeEvents_BailoutDenyId));
    result |= static_cast<int>(Csis::gAnytimeEvents_FocusChangeHandle.Set(&Csis::AnytimeEvents_FocusChangeId));
    result |= static_cast<int>(Csis::gAnytimeEvents_SuspectBehaviourHandle.Set(&Csis::AnytimeEvents_SuspectBehaviourId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DriverHistoryHandle.Set(&Csis::AnytimeEvents_DriverHistoryId));
    result |= static_cast<int>(Csis::gAnytimeEvents_OffroadMomentHandle.Set(&Csis::AnytimeEvents_OffroadMomentId));
    result |= static_cast<int>(Csis::gAnytimeEvents_SpottedHandle.Set(&Csis::AnytimeEvents_SpottedId));
    result |= static_cast<int>(Csis::gAnytimeEvents_SuspectBrakeHandle.Set(&Csis::AnytimeEvents_SuspectBrakeId));
    result |= static_cast<int>(Csis::gAnytimeEvents_WeatherReportHandle.Set(&Csis::AnytimeEvents_WeatherReportId));
    result |= static_cast<int>(Csis::gAnytimeEvents_HeatJumpHandle.Set(&Csis::AnytimeEvents_HeatJumpId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DirectionHighHandle.Set(&Csis::AnytimeEvents_DirectionHighId));
    result |= static_cast<int>(Csis::gAnytimeEvents_DispJurisShiftHandle.Set(&Csis::AnytimeEvents_DispJurisShiftId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliSelfStrategyHandle.Set(&Csis::HeliSpecific_HeliSelfStrategyId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliLostVisualHandle.Set(&Csis::HeliSpecific_HeliLostVisualId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliIntentToBailHandle.Set(&Csis::HeliSpecific_HeliIntentToBailId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliBailoutHandle.Set(&Csis::HeliSpecific_HeliBailoutId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliSwarmingHandle.Set(&Csis::HeliSpecific_HeliSwarmingId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliSpotterHandle.Set(&Csis::HeliSpecific_HeliSpotterId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliHazardAlertHandle.Set(&Csis::HeliSpecific_HeliHazardAlertId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliQuadrentHandle.Set(&Csis::HeliSpecific_HeliQuadrentId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliQuadrentMovingHandle.Set(&Csis::HeliSpecific_HeliQuadrentMovingId));
    result |= static_cast<int>(Csis::gHeliSpecific_HeliBullhornArrestHandle.Set(&Csis::HeliSpecific_HeliBullhornArrestId));
    result |= static_cast<int>(Csis::gE3_Events_E3_SetupHandle.Set(&Csis::E3_Events_E3_SetupId));
    result |= static_cast<int>(Csis::gInterrupts_InterruptHandle.Set(&Csis::Interrupts_InterruptId));
    result |= static_cast<int>(Csis::gInterrupts_InterruptRamHandle.Set(&Csis::Interrupts_InterruptRamId));
    result |= static_cast<int>(Csis::gInterrupts_InterruptRam_REHandle.Set(&Csis::Interrupts_InterruptRam_REId));
    result |= static_cast<int>(Csis::gInterrupts_InterruptRam_HOHandle.Set(&Csis::Interrupts_InterruptRam_HOId));
    result |= static_cast<int>(Csis::gInterrupts_InterruptRam_SSHandle.Set(&Csis::Interrupts_InterruptRam_SSId));
    result |= static_cast<int>(Csis::gInterrupts_InterruptRam_TBHandle.Set(&Csis::Interrupts_InterruptRam_TBId));
    result |= static_cast<int>(Csis::gInterrupts_InterruptRamHighHandle.Set(&Csis::Interrupts_InterruptRamHighId));
    result |= static_cast<int>(Csis::gInterrupts_StaticInterruptHandle.Set(&Csis::Interrupts_StaticInterruptId));
    result |= static_cast<int>(Csis::gInterrupts_RegainVisualInterruptHandle.Set(&Csis::Interrupts_RegainVisualInterruptId));
    result |= static_cast<int>(Csis::gCellCallHandle.Set(&Csis::CellCallId));
    result |= static_cast<int>(Csis::gExtraCops_SwarmingReplyHandle.Set(&Csis::ExtraCops_SwarmingReplyId));
    result |= static_cast<int>(Csis::gExtraCops_SuperPursuitReplyHandle.Set(&Csis::ExtraCops_SuperPursuitReplyId));
    result |= static_cast<int>(Csis::gExtraCops_SwarmingReplyFollowHandle.Set(&Csis::ExtraCops_SwarmingReplyFollowId));
    result |= static_cast<int>(Csis::gExtraCops_QuadrentFormingHandle.Set(&Csis::ExtraCops_QuadrentFormingId));
    result |= static_cast<int>(Csis::gExtraCops_SuspectPossiblyGoneHandle.Set(&Csis::ExtraCops_SuspectPossiblyGoneId));
    result |= static_cast<int>(Csis::gExtraCops_QuadrentMovingHandle.Set(&Csis::ExtraCops_QuadrentMovingId));
    result |= static_cast<int>(Csis::gExtraCops_OtherLeadHandle.Set(&Csis::ExtraCops_OtherLeadId));
    result |= static_cast<int>(Csis::gExtraCops_PossibleSuspectHandle.Set(&Csis::ExtraCops_PossibleSuspectId));
    result |= static_cast<int>(Csis::gExtraCops_WrongSuspectHandle.Set(&Csis::ExtraCops_WrongSuspectId));
    result |= static_cast<int>(Csis::gExtraCops_SuspectGoneHandle.Set(&Csis::ExtraCops_SuspectGoneId));
    result |= static_cast<int>(Csis::gExtraCops_RBWarningHandle.Set(&Csis::ExtraCops_RBWarningId));
    result |= static_cast<int>(Csis::gExtraCops_RBPositionHandle.Set(&Csis::ExtraCops_RBPositionId));
    result |= static_cast<int>(Csis::gExtraCops_ExtraRBEngageHandle.Set(&Csis::ExtraCops_ExtraRBEngageId));
    result |= static_cast<int>(Csis::gExtraCops_ExtraRBAvertedHandle.Set(&Csis::ExtraCops_ExtraRBAvertedId));
    result |= static_cast<int>(Csis::gCross_CrossBUReplyHandle.Set(&Csis::Cross_CrossBUReplyId));
    result |= static_cast<int>(Csis::gCross_CrossFailReplyHandle.Set(&Csis::Cross_CrossFailReplyId));
    result |= static_cast<int>(Csis::gCross_CrossRBFailReplyHandle.Set(&Csis::Cross_CrossRBFailReplyId));
    result |= static_cast<int>(Csis::gCross_CrossPursuitEscHandle.Set(&Csis::Cross_CrossPursuitEscId));
    result |= static_cast<int>(Csis::gCross_CrossSelfStrategyHandle.Set(&Csis::Cross_CrossSelfStrategyId));
    result |= static_cast<int>(Csis::gCross_CrossMultiStrategyHandle.Set(&Csis::Cross_CrossMultiStrategyId));
    result |= static_cast<int>(Csis::gCross_CrossBailoutDeny_subHandle.Set(&Csis::Cross_CrossBailoutDeny_subId));
    result |= static_cast<int>(Csis::gD_DayHandle.Set(&Csis::D_DayId));
    result |= static_cast<int>(Csis::gDispIntroRaceHandle.Set(&Csis::DispIntroRaceId));
    return static_cast<Csis::Result>(result);
}

static Csis::Result PcRegisterNisSpeechFunctions()
{
    int result = static_cast<int>(Csis::gNIS_Select_StartHandle.Set(&Csis::NIS_Select_StartId));
    result |= static_cast<int>(Csis::gSoundFX_SelectHandle.Set(&Csis::SoundFX_SelectId));
    result |= static_cast<int>(Csis::gNIS_Select_BlacklistHandle.Set(&Csis::NIS_Select_BlacklistId));
    result |= static_cast<int>(Csis::gNIS_Select_EndHandle.Set(&Csis::NIS_Select_EndId));
    return static_cast<Csis::Result>(result);
}

// SDK declarations only, independently named by original debug call records.
int SPCH_AddEventDB(char* data, unsigned int channel);
int SPCH_GetBankPtrMemSize(int banks);
void SPCH_InitBankMem(int banks, char* memory);

void Speech::Manager::Init2()
{
    if (!IsSoundEnabled) return;
    switch (m_speechMode) {
    case SPEECH_GAME_MODE:
        if (IsSpeechEnabled && m_SpeechModule[COPSPEECH_MODULE]->IsDataLoaded() && !m_gameSpeechInitted) {
            m_numberSpeechBanks += m_SpeechModule[COPSPEECH_MODULE]->GetNumBanks();
            Csis::System::Subscribe(m_SpeechModule[COPSPEECH_MODULE]->GetCSIptr());
            PcRegisterCopSpeechFunctions();
            SPCH_AddEventDB(m_SpeechModule[COPSPEECH_MODULE]->GetEventDat(), m_SpeechModule[COPSPEECH_MODULE]->GetChannel());
            m_gameSpeechInitted = 1;
        }
        if (IsNISAudioEnabled && m_SpeechModule[NISSFX_MODULE]->IsDataLoaded() && !m_NISAudioInitted) {
            m_numberSpeechBanks += m_SpeechModule[NISSFX_MODULE]->GetNumBanks();
            Csis::System::Subscribe(m_SpeechModule[NISSFX_MODULE]->GetCSIptr());
            PcRegisterNisSpeechFunctions();
            SPCH_AddEventDB(m_SpeechModule[NISSFX_MODULE]->GetEventDat(), m_SpeechModule[NISSFX_MODULE]->GetChannel());
            m_NISAudioInitted = 1;
        }
        if (m_SpeechModule[COPSPEECH_MODULE] && !m_gameSpeechInitted) return;
        if (m_SpeechModule[NISSFX_MODULE] && !m_NISAudioInitted) return;
        break;
    case SPEECH_SPLITSCREEN_MODE:
        if (IsNISAudioEnabled && m_SpeechModule[NISSFX_MODULE]->IsDataLoaded() && !m_NISAudioInitted) {
            m_numberSpeechBanks += m_SpeechModule[NISSFX_MODULE]->GetNumBanks();
            Csis::System::Subscribe(m_SpeechModule[NISSFX_MODULE]->GetCSIptr());
            PcRegisterNisSpeechFunctions();
            SPCH_AddEventDB(m_SpeechModule[NISSFX_MODULE]->GetEventDat(), m_SpeechModule[NISSFX_MODULE]->GetChannel());
            m_NISAudioInitted = 1;
        }
        break;
    default:
        break;
    }
    m_SPEECH_bankPtrMem = gAudioMemoryManager.AllocateMemoryChar(
        SPCH_GetBankPtrMemSize(m_numberSpeechBanks), "AUD:Speech Bank Ptrs", false);
    SPCH_InitBankMem(m_numberSpeechBanks, m_SPEECH_bankPtrMem);
    if (m_speechMode == SPEECH_GAME_MODE) {
        if (IsSpeechEnabled) m_SpeechModule[COPSPEECH_MODULE]->LoadBanks();
        if (IsNISAudioEnabled) m_SpeechModule[NISSFX_MODULE]->LoadBanks();
    } else if (m_speechMode == SPEECH_SPLITSCREEN_MODE && IsNISAudioEnabled) {
        m_SpeechModule[NISSFX_MODULE]->LoadBanks();
    }
    m_SPEECH_initted = true;
}

// PC 007042D0: real predicate supplied to interrupt-queue removal.
static bool PcDiscardInterruptiblePendingSpeech(Speech::ScheduledSpeechEvent* event)
{
    Attrib::Gen::speech data(Speech::Manager::GetHashIDMap().GetHash(event->ID), 0, 0);
    if (data.interrupt() && !(event->flags & 2)) {
        delete event;
        return true;
    }
    return false;
}

Speech::ScheduledSpeechEvent* Speech::Manager::GetNextEvent()
{
    if (mEvents[2].empty()) return 0;
    // PC keeps the first priority in a register throughout its prefix walk.
    if (mEvents[2].size() > 1 && mEvents[2].front()->priority <= 100)
        std::sort(mEvents[2].begin(), mEvents[2].end(), ScheduledSpeechEvent::sort_nested_priority);
    SchedSpchEvents::iterator i = mEvents[2].begin();
    while (i != mEvents[2].end()) {
        ScheduledSpeechEvent* event = *i;
        if (!event->assoc_samples_prep) {
            short prepared = 0;
            for (int index = 0; index < 7; ++index)
                if (event->assoc_samples[index] && event->assoc_samples[index]->ready) ++prepared;
            if (prepared == event->assoc_samples_count) {
                event->assoc_samples_prep = 1;
                if (!(event->flags & 2)) event->entry_time = WorldTimer;
            } else {
                SpeechValRtnType result = PostValidate(event, 1);
                if (!event->assoc_samples_count || result == kDitchEvt) {
                    mEvents[2].erase(i);
                    delete event;
                    return 0;
                }
                Attrib::Gen::speech data(mHashMap.GetHash(event->ID), 0, 0);
                if (data.interrupt()) return 0;
            }
            if (!event->assoc_samples_prep) return 0;
        }
        SpeechValRtnType result = PostValidate(event, 0xffffffffu);
        if (result == kDitchEvt) {
            mEvents[2].erase(i);
            delete event;
            return 0;
        }
        if (result == kDeferEvt) ++i;
        else if (result == kKeepEvt) return event;
    }
    return 0;
}

bool Speech::Manager::ServiceInterruptEvents()
{
    if (mEvents[3].empty()) return true;
    if (mEvents[3].size() > 1) std::sort(mEvents[3].begin(), mEvents[3].end());
    GameSpeech* game = static_cast<GameSpeech*>(m_SpeechModule[COPSPEECH_MODULE]);
    ScheduledSpeechEvent* current = game->GetCurrentEvent();
    ScheduledSpeechEvent* next = mEvents[3].front();
    bool allowed = true;
    if (current) {
        Attrib::Gen::speech data(mHashMap.GetHash(current->ID), 0, 0);
        const bool interrupt = data.interrupt();
        allowed = data.Interruptable();
        if (game->TestFlag(4)) allowed = true;
        if (interrupt && next->priority > current->priority) allowed = true;
    }
    if (allowed) {
        if (!mEvents[1].empty()) {
            mEvents[0] = mEvents[1];
            UTL::Std::vector<ScheduledSpeechEvent*, _type_SchedSpchEvents>().swap(mEvents[1]);
        }
        Csis::Result result = IndirectSpeechEvent(next, false);
        if (result == Csis::RESULT_ERR_NOTFOUND) {
            delete next;
            mEvents[3].erase(mEvents[3].begin());
            return false;
        }
        if (result == Csis::RESULT_ERR_ALLOCATE && PostValidate(next, 1) != kDitchEvt) {
            mEvents[0].insert(mEvents[0].begin(), next);
            mEvents[3].erase(mEvents[3].begin());
            return true;
        }
        if (!mEvents[2].empty()) {
            SchedSpchEvents::iterator finish = std::remove_if(
                mEvents[2].begin(), mEvents[2].end(), PcDiscardInterruptiblePendingSpeech);
            mEvents[2].erase(finish, mEvents[2].end());
        }
        mEvents[2].insert(mEvents[2].begin(), next);
    } else {
        mEvents[0] = mEvents[3];
    }
    UTL::Std::vector<ScheduledSpeechEvent*, _type_SchedSpchEvents>().swap(mEvents[3]);
    return true;
}

void Speech::Manager::Deduce()
{
    SchedSpchEvents deferredEvents;
    if (!mEvents[0].empty()) {
        while (!mEvents[0].empty()) {
            ScheduledSpeechEvent* this_event = mEvents[0].front();
            SpeechValRtnType keep = PreValidate(*this_event);
            switch (keep) {
            case kKeepEvt: mEvents[1].push_back(this_event); break;
            case kIntEvt: mEvents[3].push_back(this_event); break;
            case kDeferEvt: deferredEvents.push_back(this_event); break;
            default: delete this_event; break;
            }
            mEvents[0].erase(mEvents[0].begin());
        }
        UTL::Std::vector<ScheduledSpeechEvent*, _type_SchedSpchEvents>().swap(mEvents[0]);
        if (!deferredEvents.empty()) {
            for (SchedSpchEvents::iterator i = deferredEvents.begin(); i != deferredEvents.end(); ++i) {
                ScheduledSpeechEvent* deferral = *i;
                if (PostValidate(deferral, 1) == kDitchEvt) {
                    deferredEvents.erase(i);
                    delete deferral;
                } else {
                    Attrib::Gen::speech deferral_atr(mHashMap.GetHash(deferral->ID), 0, 0);
                    if (deferral_atr.interrupt()) mEvents[3].push_back(deferral);
                    else mEvents[0].insert(mEvents[0].begin(), deferral);
                }
            }
            UTL::Std::vector<ScheduledSpeechEvent*, _type_SchedSpchEvents>().swap(deferredEvents);
        }
    }
    ServiceFilteredEvents();
    while (!ServiceInterruptEvents()) {}
}

Speech::ScheduledSpeechEvent* Speech::Manager::ScheduleSpeechPartII(
    unsigned int size, void* data, Csis::InterfaceId& iid,
    Csis::FunctionHandle& fh, EAXCharacter* actor)
{
    if (!IsSpeechEnabled || m_speechMode == SPEECH_SPLITSCREEN_MODE ||
        !g_pEAXSound || !g_pEAXSound->m_pCurAudioSettings ||
        g_pEAXSound->m_pCurAudioSettings->SpeechVol == 0.0f) {
        const unsigned int eventkey = Attrib::StringToLowerCaseKey(iid.pString);
        if (mHashMap.GetID(eventkey) == kSPCH1_EventID_CellCall) {
            MNotifyCellCallStarted().Send(UCrc32(0x20D60DBFu));
            MNotifyCellCallComplete().Send(UCrc32(0x20D60DBFu));
        }
        return 0;
    }
    if (gSpeechCache.GetEventPool()->IsFull()) return 0;
    const unsigned int eventkey = Attrib::StringToLowerCaseKey(iid.pString);
    const SPCHType_1_EventID eventID = mHashMap.GetID(eventkey);
    Attrib::Gen::speech event_atr(eventkey, 0, 0);
    for (int i = 0; i < 4; ++i) {
        for (SchedSpchEvents::iterator iter = mEvents[i].begin(); iter != mEvents[i].end(); ++iter) {
            ScheduledSpeechEvent* this_event = *iter;
            if (this_event->ID != eventID) continue;
            if ((!actor && !this_event->actor) ||
                (actor && this_event->actor && this_event->actor != actor)) {
                this_event->entry_time = WorldTimer;
                this_event->actor = actor;
                if (size > 0) std::memcpy(this_event->GetData(0), data, size);
            }
            return 0;
        }
    }
    if (!event_atr.DoNotDropout() && !CanPlayback(event_atr)) return 0;
    if (event_atr.Num_RecallList() > 0) {
        for (unsigned int i = 0; i < event_atr.Num_RecallList(); ++i) {
            Attrib::Gen::speech recall(event_atr.RecallList(i).GetCollectionKey(), 0, 0);
            const SPCHType_1_EventID recall_id = recall.SpeechID();
            if (IsQueued(recall_id, 4)) RecallSpeechEvent(recall_id);
        }
    }
    void* buff = ScheduledSpeechEvent::operator new(sizeof(ScheduledSpeechEvent), size);
    ScheduledSpeechEvent* event = buff ? ::new (buff) ScheduledSpeechEvent : 0;
    if (!event) return 0;
    event->iid = &iid;
    event->fh = &fh;
    event->actor = actor;
    event->ID = eventID;
    if (event_atr.interrupt()) event->priority = static_cast<unsigned char>(event_atr.priority() + 100);
    else event->priority = static_cast<unsigned char>(event_atr.priority());
    if (event_atr.InitDelay() > 0.0f) event->flags = static_cast<short>(event->flags | 2);
    mEvents[0].push_back(event);
    if (size > 0) std::memcpy(event->GetData(0), data, size);
    return event;
}
