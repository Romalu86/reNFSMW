#include "../Generated/AttribSys/classes/aivehicle.h"
#include <cmath>
#include "../interfaces/simables/IINput.h"
#include "../interfaces/simmodels/IModel.h"
#include "../generated/attribsys/classes/smackable.h"
#include "../interfaces/simables/IRenderable.h"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simables/IRigidBody.h"
#include "../interfaces/simactivities/ICopMgr.h"
#include "../world/WRoadNetwork.h"
#include "../world/ParameterMaps.hpp"
#include "../Gameplay/GRaceStatus.h"
#include "../Gameplay/GRaceDatabase.h"
#include "../eaxsound/Stream/SpeechModule.hpp"
#include "../Sim/Simulation.h"
#include "../interfaces/simables/IVehicle.h"
#include "../Generated/Messages/MControlPathfinder.h"
#include "../Generated/Messages/MRestartRace.h"
#include "../Generated/Messages/MPerpBusted.h"
#include "../generated/messages/MGamePlayMoment.h"
#include "../generated/messages/MMiscSound.h"
#include "../../bware/inc/bMath.hpp"
// Original PS2 global spelling, native zero-initialized request flag.
int FORCE_VOICE_RANDOMIZATION = 0;
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "Observer.h"
#include "../Generated/Messages/MUnspawnCop.h"
#include "SpeechCache.h"
#include "SoundAI.h"
#pragma bss_seg(".bss$116")
int SoundAI::mRefCount;
#pragma bss_seg(MW_ZERO_SECTION)
#include "PursuitFlow.h"
#include <new>
#include "RoadblockFlow.h"
extern int IsSpeechEnabled;
extern int IsSoundEnabled;



bool SoundAI::IsMusicActive()
{
    if (this->mMusicFlow == 0) {
        return false;
    }
    return static_cast<bool>(this->mMusicFlow->GetState() != -1);
}


void SoundAI::UpdateStateMachines()
{
    if ((IsSpeechEnabled != 0) && ((this->mFlags & BUSTED) == 0)) {
        switch (this->mFocus) {
            case kPursuitFlow:
                this->mPursuitFlow->Update();
                if (this->mPursuitFlow->IsTransitionable()) {
                    this->mFocus = kStrategyFlow;
                    this->mStrategyFlow->ChangeStateTo(0);
                }
                break;

            case kRoadblockFlow:
            case kStrategyFlow:
                if (this->mStrategyFlow->IsTransitionable()) {
                    this->mStrategyFlow->ChangeStateTo(kWaiting);
                }
                this->mStrategyFlow->Update();
                break;

            case kLost:
                if ((this->mPursuit != 0) && (this->mPursuitState == kSearching)) {
                    if (this->mStrategyFlow->GetState() != kOtherTarget) {
                        this->mStrategyFlow->ChangeStateTo(kOtherTarget);
                    }
                    this->mStrategyFlow->Update();
                }
                break;

            case kTerminal + 1:
                break;

            default:
                break;
        }
    }

    this->mMusicFlow->Update();
}


bool SoundAI::IsHeadingValid()
{
    if (this->mPlayerCurrent[0].roadID > untagged && this->mPlayerCurrent[0].roadID < Seaside_Interchange &&
        (this->mPlayerCurrent[0].direction > 0)) {
        return true;
    }
    return false;
}


void SoundAI::RemoveCop(HSIMABLE__* handle)
{
    if (mActors.size() == 0) return;
    EAXCop* cop = mActors.Remove(handle);
    if (!cop) return;
    gSpeechCache.RemoveSpeaker(cop->GetSpeakerID());
    if (!mCopsInFormation.empty()) {
        for (Speech::copList::iterator item=mCopsInFormation.begin(); item!=mCopsInFormation.end(); ++item) {
            EAXCop* inFormation = *item;
            if (inFormation && inFormation->GetHandle() == cop->GetHandle()) {
                mCopsInFormation.erase(item);
                break;
            }
        }
    }
    if (mLastCopInFormation) {
        const HSIMABLE lastHandle = mLastCopInFormation->GetHandle();
        if (lastHandle == cop->GetHandle()) mLastCopInFormation = 0;
    }
    if (mLeader == cop) mLeader = 0;
    if (mHeli == cop) mHeli = 0;
    if (mLatestCop == cop) mLatestCop = 0;
    mPursuitFlow->OnCopRemoved(cop);
    mUsage.voices.push_back(cop->GetSpeakerID());
    delete cop;
}


void SoundAI::MessageUnspawnCop(const MUnspawnCop& message)
{
    EAXCop* cop = mActors.Find(message.GetCopHandle());
    if (!cop) return;
    switch (message.GetParam()) {
        case 1: case 3: case 4: case 5: case 6:
            cop->SetActive(false);
            return;
        default:
            RemoveCop(message.GetCopHandle());
            return;
    }
}


EAXCop* SoundAI::FindClosestCop(bool enforceLOS, bool includeHeli)
{
    if (mActors.size() == 0) return 0;
    EAXCop* closest = 0;
    for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
        EAXCop* cop = item->cop;
        if (!cop) continue;
        if (enforceLOS && !cop->HasLOS()) continue;
        if (!includeHeli && cop->IsHeli()) continue;
        if (!closest) closest = cop;
        float distance = cop->GetDistance();
        if (closest->GetDistance() > distance) closest = cop;
    }
    return closest;
}


EAXCop* SoundAI::GetCop(int speaker)
{
    for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
        EAXCop* cop = item->cop;
        if (cop && cop->GetSpeakerID() == speaker) return item->cop;
    }
    return 0;
}


IRoadBlock* SoundAI::GetRoadblock()
{
    if (mPursuit) return mPursuit->GetRoadBlock();
    const IRoadBlock::List& blocks = IRoadBlock::GetList();
    for (IRoadBlock* const* item = blocks.begin(); item != blocks.end(); ++item) {
        IRoadBlock* block = *item;
        if (block) {
            IPursuit* pursuit = block->GetPursuit();
            if (pursuit && pursuit->IsPlayerPursuit()) return block;
        }
    }
    return 0;
}


bool SoundAI::OnTask(HSIMTASK htask, float dT )
{
    mDeadAir = Speech::Manager::HasPendingCopSpeech() ? 0.0f
        : (WorldTimer - Speech::Manager::GetTimeSinceLastEvent(COPSPEECH_MODULE)).GetSeconds();
    if (htask == mMainUpdate) {
        if (FORCE_VOICE_RANDOMIZATION != 0) {
            ForceGlobalVoiceChange();
            FORCE_VOICE_RANDOMIZATION = 0;
        }
        if (!(mFlags & BUSTED)) {
            SyncPursuit();
            SyncCarsToActors();
            SyncPlayers();
            SyncFormations();
            ShuffleActors();
            UpdateStateMachines();
            if (IsSpeechEnabled != 0 && mDeadAir > 0.0f) DealWithDeadAir();
        }
    }
    if (htask == mProcessObservations) {
        if (!(mFlags & BUSTED)) {
            mObserver->Update();
            mRoadblockFlow->Update();
        }
        Speech::Manager::Deduce();
    }
    return true;
}


EAXCop* SoundAI::FindFurthestCop(bool includeHeli)
{
    if (mActors.size() == 0) return 0;
    EAXCop* furthest = 0;
    for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
        EAXCop* cop = item->cop;
        if (!cop) continue;
        if (furthest) {
            float distance = cop->GetDistance();
            if (!(furthest->GetDistance() < distance)) continue;
        }
        if ((cop->IsHeli() && includeHeli) || !cop->IsHeli()) furthest = cop;
    }
    return furthest;
}


#pragma optimize("s", on)
EAXCop* SoundAI::GetRandomActiveCop(int type, bool reqLOS)
{
    Speech::copList active;
    active.reserve(mActors.size());
    for (Speech::copMap::iterator iter = mActors.begin(); iter != mActors.end(); ++iter) {
        EAXCop* cop = iter->cop;
        if (cop->IsActive() && (!reqLOS || cop->HasLOS())) active.push_back(cop);
    }
    if (active.empty()) return 0;
    EAXCop* spkr = 0;
    if (type == 0 && active.size() > 1) {
        spkr = active[bRandom(static_cast<int>(active.size()))];
    } else if (active.size() == 1) {
        switch (type) {
            case 0: spkr = active[0]; break;
            case 1: if (active[0]->IsPrimary()) spkr = active[0]; break;
            case 2: if (!active[0]->IsPrimary()) spkr = active[0]; break;
        }
    } else if (type == 1) {
        UTL::Std::vector<EAXCop*> primaries;
        primaries.reserve(active.size());
        for (Speech::copList::iterator i = active.begin(); i != active.end(); ++i)
            if ((*i)->IsPrimary()) primaries.push_back(*i);
        if (!primaries.empty()) spkr = primaries[bRandom(static_cast<int>(primaries.size()))];
    } else if (type == 2) {
        UTL::Std::vector<EAXCop*> secondaries;
        secondaries.reserve(active.size());
        for (Speech::copList::iterator i = active.begin(); i != active.end(); ++i)
            if (!(*i)->IsPrimary()) secondaries.push_back(*i);
        if (!secondaries.empty()) spkr = secondaries[bRandom(static_cast<int>(secondaries.size()))];
    }
    return spkr;
}
#pragma optimize("", on)


#pragma optimize("s", on)
#pragma inline_depth(0)
EAXCop* SoundAI::GetRandomCop(int type)
{
    EAXCop* spkr = 0;
    if (type == 0 && mActors.size() > 1) {
        unsigned int index = bRandom(static_cast<int>(mActors.size()));
        spkr = mActors[index].cop;
    } else if (mActors.size() == 1) {
        switch (type) {
            case 0: spkr = mActors[0].cop; break;
            case 1: if (mActors[0].cop->IsPrimary()) spkr = mActors[0].cop; break;
            case 2: if (!mActors[0].cop->IsPrimary()) spkr = mActors[0].cop; break;
        }
    } else if (type == 1) {
        UTL::Std::vector<EAXCop*> primaries;
        primaries.reserve(mActors.size());
        for (Speech::copMap::iterator i = mActors.begin(); i != mActors.end(); ++i)
            if (i->cop->IsPrimary()) primaries.push_back(i->cop);
        if (!primaries.empty()) spkr = primaries[bRandom(static_cast<int>(primaries.size()))];
    } else if (type == 2) {
        UTL::Std::vector<EAXCop*> secondaries;
        secondaries.reserve(mActors.size());
        for (Speech::copMap::iterator i = mActors.begin(); i != mActors.end(); ++i)
            if (!i->cop->IsPrimary()) secondaries.push_back(i->cop);
        if (!secondaries.empty()) spkr = secondaries[bRandom(static_cast<int>(secondaries.size()))];
    }
    return spkr;
}
#pragma inline_depth()
#pragma optimize("", on)

EAXCop* SoundAI::GetCopInRB()
{
    IRoadBlock* block=GetRoadblock();
    if (!block) return 0;
    for (Speech::copMap::iterator it=mActors.begin();it!=mActors.end();++it) {
        EAXCop* cop=it->cop;
        if (cop->IsActive() && !cop->IsHeli() && block->IsComprisedOf(cop->GetHandle()))
            return cop;
    }
    return 0;
}

void SoundAI::Force911State()
{
    IPerpetrator* perpetrator=IPlayer::First(PLAYER_LOCAL)->GetSimable()->PcQueryInterface<IPerpetrator>();
    ICopMgr* cops=ICopMgr::Get();
    if (cops && !ICopMgr::mDisableCops && perpetrator && mPursuitLevel.IsValid()) {
        mFlags|=DISP911_ACTIVE;
        perpetrator->Set911CallTime(mPursuitLevel.Lifetime911());
        cops->LockoutCops(false);
    }
}


int SoundAI::GetBattalionFromKey(unsigned int theKey)
{
    if (theKey == 0x38B38226u || theKey == 0x54B10E38u || theKey == 0x2E149EACu)
        return Csis::Type_speaker_battalion_Rhino_Units;
    if (theKey == 0x7A49CCCBu || theKey == 0xA4EB6688u || theKey == 0xB2F32FE2u || theKey == 0xD37C806Du)
        return Csis::Type_speaker_battalion_Super_Pursuit;
    return -1;
}


int SoundAI::GetBattalionFromRoadID(int roadID)
{
    Csis::Type_location_region region;
    Csis::Type_location location;
    if (!MiscSpeech::GetLocation(static_cast<RoadNames>(roadID), region, location)) return -1;
    switch (region) {
        case Csis::Type_location_region_city: return Csis::Type_speaker_battalion_City;
        case Csis::Type_location_region_coastal:
        case Csis::Type_location_region_coastal_extra: return Csis::Type_speaker_battalion_Coastal;
        case Csis::Type_location_region_college_town: return Csis::Type_speaker_battalion_Rosewood;
        default: return -1;
    }
}


unsigned int SoundAI::CalcPlayerDirection(bool force_set)
{
    static unsigned int dir_tracking = 0;
    static Timer t_currdir(0);
    float zmag = mSmoothedFWRoad.z;
    if (zmag < 0.0f) zmag = -zmag;
    float xmag = mSmoothedFWRoad.x;
    if (xmag < 0.0f) xmag = -xmag;
    unsigned int dir;
    if (xmag > zmag) dir = mSmoothedFWRoad.x > 0.0f ? 4u : 8u;
    else dir = mSmoothedFWRoad.z > 0.0f ? 2u : 1u;
    if (dir != dir_tracking) {
        dir_tracking = dir;
        t_currdir = WorldTimer;
    }
    if ((WorldTimer - t_currdir).GetSeconds() > 3.0f || force_set) return dir;
    return 0;
}


void SoundAI::Release()
{
    if (mRefCount != 0 && --mRefCount == 0) Sim::Activity::Release();
}


#pragma optimize("s", on)
#pragma inline_depth(1)
void SoundAI::MessagePerpBusted(const MPerpBusted& message )
{
    Speech::MusicFlow* music = mMusicFlow;
    mFocus = kTerminal;
    if (music) {
        UCrc32 port("Event");
        MControlPathfinder(false, 15, 0, 0).Send(port);
    }
    mFlags |= BUSTED;
}
#pragma inline_depth()
#pragma optimize("", on)


void SoundAI::MessageAIPerpBusted(const MPerpBusted& message )
{
    if (mPursuitState != kInactive) {
        EAXCop* cop = FindFurthestCop(true);
        if (cop) cop->Arrest();
    }
}


void SoundAI::MessageInfraction(const MMiscSound& message)
{
    mInfraction = message.GetSoundID();
}


void SoundAI::MessageRestart(const MRestartRace& message )
{
    ResetPursuit(true);
    Speech::Module* copSpeech = Speech::Manager::GetCopSpeechModule();
    if (copSpeech) copSpeech->ReleaseResource();
    Speech::Manager::ClearPlayback();
}


void SoundAI::MessageTireBlown(const MGamePlayMoment& message )
{
    if (mRoadblockFlow) mRoadblockFlow->NailedSomethingInRB(Speech::RoadblockFlow::NAILED_SPIKES);
    EAXCop* spkr = FindClosestCop(true, true);
    if (mObserver && spkr) {
        int speaker = spkr->GetSpeakerID();
        mObserver->Observe(Speech::Collision_Suspect_Spikebelt, speaker, 1.0f);
    }
}

// Original Sim::Collision boundaries. PC AddListener adds the traced debug name argument.
namespace Sim { namespace Collision {
void AddListener(IListener*, const UTL::COM::IUnknown*, const char*);
void RemoveListener(IListener*, const UTL::COM::IUnknown*);
}}


void SoundAI::OnVehicleAdded(IVehicle* ivehicle)
{
    Sim::Collision::AddListener(this, ivehicle, "SoundAI");
}


void SoundAI::OnVehicleRemoved(IVehicle* ivehicle)
{
    Sim::Collision::RemoveListener(this, ivehicle);
    EAXCop* ramCop = mObserver->GetRamCop();
    if (ramCop) {
        EAXCop* cop = mActors.Find(ivehicle->GetSimable()->GetOwnerHandle());
        if (cop == ramCop) mObserver->DetachRamCop();
    }
}


void SoundAI::DealWithDeadAir()
{
    if (mPursuitState != kActive || !mLeader || mFocus == kPursuitFlow) return;
    if (!Speech::Manager::IsQueued(kSPCH1_EventID_DispPursuitUpdate, 4) && mPursuitDuration > 60.0f)
        mDispatch->PursuitUpdate(mLeader);
    const int elapsedTicks = static_cast<int>(static_cast<unsigned int>(WorldTimer.GetPackedTime()) -
                                              static_cast<unsigned int>(mT_noLOS.GetPackedTime()));
    const long double elapsed = static_cast<float>(elapsedTicks) * 0.00025000001187436283f;
    if (elapsed >= mTune.NoLOSCommentaryTime()) {
        if (!mHeli) {
            mLeader->LostVisual();
        } else if (mHeli->HasLOS()) {
            if (!IsHeadingValid() || mPlayerOffroadID < 0 || bRandom(1.0f) > 0.5f)
                mHeli->PursuitUpdateReply();
            else
                mHeli->LocationReport();
        } else {
            mHeli->LostVisual();
        }
    } else if (!Speech::Manager::IsQueued(kSPCH1_EventID_PursuitUpdateRep, 4) &&
               !Speech::Manager::IsQueued(kSPCH1_EventID_LocationReport, 4) && mPursuitDuration > 60.0f) {
        if (!IsHeadingValid() || mPlayerOffroadID < 0 || bRandom(1.0f) > 0.5f)
            mLeader->PursuitUpdateReply();
        else
            mLeader->LocationReport();
    }
    if (Speech::Manager::IsQueued(kSPCH1_EventID_LocationReport, 4) &&
        Speech::Manager::HasBeenSaid(kSPCH1_EventID_DispPursuitUpdate))
        mLeader->PursuitUpdateReply();
}


void SoundAI::SyncFormations()
{
    for (Speech::copMap::iterator iter=mActors.begin(); iter!=mActors.end(); ++iter) {
        EAXCop* cop = iter->cop;
        if (cop->GetInFormation() && !cop->IsHeli()) {
            bool found = false;
            for (Speech::copList::iterator item=mCopsInFormation.begin(); item!=mCopsInFormation.end(); ++item) {
                EAXCop* inFormation = *item;
                if (inFormation) {
                    HSIMABLE__* handle = cop->GetHandle();
                    if (inFormation->GetHandle() == handle) found = true;
                }
            }
            if (!found && !cop->IsHeli()) mCopsInFormation.push_back(cop);
        } else if (!mCopsInFormation.empty()) {
            for (Speech::copList::iterator item=mCopsInFormation.begin(); item!=mCopsInFormation.end(); ++item) {
                EAXCop* inFormation = *item;
                if (inFormation) {
                    HSIMABLE__* handle = inFormation->GetHandle();
                    if (handle == cop->GetHandle()) {
                        mCopsInFormation.erase(item);
                        break;
                    }
                }
            }
        }
    }
    if (mCopsInFormation.size() == 1) mLastCopInFormation = *mCopsInFormation.begin();
    if (!mCopsInFormation.empty()) mT_outofFormation = WorldTimer;
}


void SoundAI::RandomBailoutDeny(EAXCop* wimp)
{
    if (wimp->GetInFormation() == true && mActors.size() > 1 && mPursuitState != kInactive) {
        for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
            if (item->cop->IsPrimary()) {
                EAXCop* actor = item->cop;
                int speaker = wimp->GetSpeakerID();
                if (actor->GetSpeakerID() != speaker)
                    item->cop->DenyBailout();
            }
        }
    }
}

// PC 00715B00; R24 independent native audit in evidence.
#pragma optimize("s", on)
#pragma inline_depth(1)
void SoundAI::RandomizeCallsign(Speech::voiceIDs& cs, Csis::Type_speaker_call_sign_id start, Csis::Type_speaker_call_sign_id finish)
{
    if (!cs.empty()) return;
    for (int i = start; i <= finish; i = static_cast<int>(static_cast<unsigned int>(i) * 2u)) {
        cs.push_back(i);
    }
    for (unsigned int i = 0; i < cs.size(); ++i) {
        int rand_cs = bRandom(static_cast<int>(cs.size()));
        int curr_cs = cs[i];
        if (cs[rand_cs] != curr_cs) {
            cs[i] = cs[rand_cs];
            cs[rand_cs] = curr_cs;
        }
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 0070DB50; R24 independent native audit in evidence.
int SoundAI::GetVoice(int type)
{
    int return_voice = -1;
    if (mUsage.voices.empty()) return return_voice;
    switch (type) {
        case 1: {
            for (Speech::voiceIDs::iterator i = mUsage.voices.begin(); i < mUsage.voices.end(); ++i) {
                if (*i == Speech::Primary1 || *i == Speech::Primary2 || *i == Speech::Primary3) {
                    return_voice = *i;
                    mUsage.voices.erase(i);
                    break;
                }
            }
            break;
        }
        case 2: {
            for (Speech::voiceIDs::iterator i = mUsage.voices.begin(); i < mUsage.voices.end(); ++i) {
                if (*i == Speech::Secondary1 || *i == Speech::Secondary2 || *i == Speech::Secondary3) {
                    return_voice = *i;
                    mUsage.voices.erase(i);
                    break;
                }
            }
            break;
        }
        case 3: {
            for (Speech::voiceIDs::iterator i = mUsage.voices.begin(); i < mUsage.voices.end(); ++i) {
                if (*i == Speech::Cross) {
                    return_voice = *i;
                    mUsage.voices.erase(i);
                    break;
                }
            }
            break;
        }
        default: {
            for (Speech::voiceIDs::iterator i = mUsage.voices.begin(); i < mUsage.voices.end(); ++i) {
                if (*i == Speech::Primary1 || *i == Speech::Primary2 || *i == Speech::Primary3 ||
                    *i == Speech::Secondary1 || *i == Speech::Secondary2 || *i == Speech::Secondary3) {
                    return_voice = *i;
                    mUsage.voices.erase(i);
                    break;
                }
            }
            break;
        }
    }
    return return_voice;
}

// PC 0071D730; R24 independent native audit in evidence.
int SoundAI::GetCallsign(Csis::Type_speaker_battalion battalion)
{
    Speech::voiceIDs* cs_pool = 0;
    switch (battalion) {
        case Csis::Type_speaker_battalion_Rosewood:
            cs_pool = &mUsage.cs_Rosewood;
            if (cs_pool->empty()) RandomizeCallsign(*cs_pool, Csis::Type_speaker_call_sign_id_CallSign01, Csis::Type_speaker_call_sign_id_CallSign10);
            break;
        case Csis::Type_speaker_battalion_Coastal:
            cs_pool = &mUsage.cs_Coastal;
            if (cs_pool->empty()) RandomizeCallsign(*cs_pool, Csis::Type_speaker_call_sign_id_CallSign01, Csis::Type_speaker_call_sign_id_CallSign10);
            break;
        case Csis::Type_speaker_battalion_City:
            cs_pool = &mUsage.cs_City;
            if (cs_pool->empty()) RandomizeCallsign(*cs_pool, Csis::Type_speaker_call_sign_id_CallSign01, Csis::Type_speaker_call_sign_id_CallSign20);
            break;
        case Csis::Type_speaker_battalion_Alpine:
            cs_pool = &mUsage.mPcAlpineCallsigns;
            if (cs_pool->empty()) RandomizeCallsign(*cs_pool, Csis::Type_speaker_call_sign_id_CallSign01, Csis::Type_speaker_call_sign_id_CallSign10);
            break;
        case Csis::Type_speaker_battalion_Super_Pursuit:
            cs_pool = &mUsage.cs_SuperPursuit;
            if (cs_pool->empty()) RandomizeCallsign(*cs_pool, Csis::Type_speaker_call_sign_id_CallSign01, Csis::Type_speaker_call_sign_id_CallSign05);
            break;
        case Csis::Type_speaker_battalion_Rhino_Units:
            cs_pool = &mUsage.cs_Rhino;
            if (cs_pool->empty()) RandomizeCallsign(*cs_pool, Csis::Type_speaker_call_sign_id_CallSign01, Csis::Type_speaker_call_sign_id_CallSign06);
            break;
        default:
            break;
    }
    if (!cs_pool) return -1;
    int id = *cs_pool->begin();
    cs_pool->erase(cs_pool->begin());
    return id;
}

// PC 00713310; R24 independent native audit in evidence.
bool SoundAI::MakeLeader(EAXCop* newprim)
{
    if (mLeader && newprim && mLeader->GetSpeakerID() == newprim->GetSpeakerID()) return true;
    if (newprim->IsActive() &&
        (newprim->GetSpeakerID() == Speech::Primary3 || newprim->GetSpeakerID() == Speech::Primary2 ||
         newprim->GetSpeakerID() == Speech::Primary1 || newprim->GetSpeakerID() == Speech::Heli ||
         newprim->GetSpeakerID() == Speech::Cross)) {
        if (mLeader != newprim) {
            mLeader = newprim;
            if (mFocus == kStrategyFlow) newprim->PrimaryEngage();
        }
        return true;
    }
    EAXCop* wannab = mActors.Find(newprim->GetHandle());
    if (!wannab) return false;
    Speech::copMap::iterator primary = mActors.begin();
    for (; primary != mActors.end(); ++primary) {
        EAXCop* cop = primary->cop;
        if (cop->GetSpeakerID() == Speech::Primary3 || cop->GetSpeakerID() == Speech::Primary2 ||
            cop->GetSpeakerID() == Speech::Primary1 || cop->GetSpeakerID() == Speech::Cross) break;
    }
    if (primary == mActors.end()) {
        int rand = bRandom(3);
        switch (rand) {
            case 0: newprim->SetSpeakerID(Speech::Primary1); break;
            case 1: newprim->SetSpeakerID(Speech::Primary2); break;
            case 2: newprim->SetSpeakerID(Speech::Primary3); break;
            default: newprim->SetSpeakerID(Speech::Primary1); break;
        }
        for (Speech::voiceIDs::iterator i = mUsage.voices.begin(); i != mUsage.voices.end(); ++i) {
            if (*i == newprim->GetSpeakerID()) {
                mUsage.voices.erase(i);
                break;
            }
        }
        if (mLeader != newprim) {
            mLeader = newprim;
            if (mFocus == kStrategyFlow) newprim->PrimaryEngage();
        }
        gSpeechCache.AddSpeaker(mLeader->GetSpeakerID());
    } else {
        int spkrA = wannab->GetSpeakerID();
        wannab->SetSpeakerID(primary->cop->GetSpeakerID());
        primary->cop->SetSpeakerID(spkrA);
        if (mLeader != newprim) {
            mLeader = newprim;
            if (mFocus == kStrategyFlow) newprim->PrimaryEngage();
        }
    }
    return true;
}

// PC 00704E70; R24 independent native audit in evidence.
#pragma optimize("y", off)
void SoundAI::AttemptReattachPursuit()
{
    short playerfound = mPursuit && mPursuit->IsPlayerPursuit();
    short aifound = mAIPursuit && !mAIPursuit->IsPlayerPursuit();
    IPursuit::List& pursuits = IPursuit::GetList();
    if (pursuits.size() > 0 && !playerfound) {
        for (IPursuit** i = pursuits.begin(); i != pursuits.end(); ++i) {
            IPursuit* pursuit = *i;
            if (pursuit->IsPlayerPursuit() && !playerfound) {
                playerfound = 1;
                if (mPursuit != pursuit) {
                    ++mPursuitCount;
                    if (!mPursuit) {
                        mT_pursuitStart = WorldTimer;
                    } else {
                        if (static_cast<IAttachable*>(this)->IsAttached(mPursuit))
                            static_cast<Sim::IActivity*>(this)->Detach(mPursuit);
                        mPursuit = 0;
                    }
                    if (!static_cast<IAttachable*>(this)->IsAttached(pursuit))
                        static_cast<Sim::IActivity*>(this)->Attach(pursuit);
                    mPursuit = pursuit;
                }
            } else if (!aifound) {
                aifound = 1;
                if (mAIPursuit != pursuit) {
                    if (mAIPursuit) {
                        if (static_cast<IAttachable*>(this)->IsAttached(mAIPursuit))
                            static_cast<Sim::IActivity*>(this)->Detach(mAIPursuit);
                        mAIPursuit = 0;
                    }
                    if (!static_cast<IAttachable*>(this)->IsAttached(pursuit)) {
                        if (static_cast<Sim::IActivity*>(this)->Attach(pursuit))
                            mAIPursuit = pursuit;
                    }
                    mAIPursuit = pursuit;
                }
            }
        }
    }
    if (!playerfound) {
        mPursuit = 0;
        mT_pursuitStart = WorldTimer;
        mPursuitState = kInactive;
    }
    if (!aifound) {
        mAIPursuit = 0;
        if (mPursuitState == kOtherTarget && !mPursuit)
            mPursuitState = kInactive;
    }
}
#pragma optimize("", on)

#include "../frontend/database/VehicleDB.hpp"

// Original SoundAI.cpp local record and native thirteen-entry colour mapping.
struct ColourHashToSoundColour { unsigned long Hash; Csis::Type_car_color SoundColour; };
ColourHashToSoundColour ColourHashToSoundColourMap[13] = {
    {0x0000D99Aul, static_cast<Csis::Type_car_color>(0x1u)},
    {0x027FF2DCul, static_cast<Csis::Type_car_color>(0x2u)},
    {0x03F9E820ul, static_cast<Csis::Type_car_color>(0x4u)},
    {0x00136707ul, static_cast<Csis::Type_car_color>(0x8u)},
    {0x02DDC8F0ul, static_cast<Csis::Type_car_color>(0x10u)},
    {0x713E201Bul, static_cast<Csis::Type_car_color>(0x20u)},
    {0x79F61014ul, static_cast<Csis::Type_car_color>(0x40u)},
    {0x00163085ul, static_cast<Csis::Type_car_color>(0x80u)},
    {0x73D2EDD7ul, static_cast<Csis::Type_car_color>(0x100u)},
    {0x02837B47ul, static_cast<Csis::Type_car_color>(0x200u)},
    {0x87AC789Bul, static_cast<Csis::Type_car_color>(0x400u)},
    {0x001B06B1ul, static_cast<Csis::Type_car_color>(0x800u)},
    {0x027C3EBBul, static_cast<Csis::Type_car_color>(0x1000u)},
};
int NumberOfColourHashToSoundColourMaps = 13;

// PC 007012E0; R24 independent native audit in evidence.
unsigned char SoundAI::GetCustomized(IVehicle* vehicle, CarCustomizations& custrec)
{
    const FECustomizationRecord* record = vehicle->GetCustomizations();
    custrec.flags = 0;
    bool has_vinyls = false;
    bool has_racing_numbers = false;
    bool has_decals = false;
    if (record) {
        CarPart* paint_part = record->GetInstalledPart(vehicle->GetModelType(), 76);
        if (!paint_part) return 1;
        unsigned long colour_hash = paint_part->GetAppliedAttributeUParam(0xD68A7BABu, 0);
        for (int i = 0; i < NumberOfColourHashToSoundColourMaps; ++i) {
            if (ColourHashToSoundColourMap[i].Hash == colour_hash) {
                custrec.color = ColourHashToSoundColourMap[i].SoundColour;
                break;
            }
        }
        if (record->GetInstalledPart(vehicle->GetModelType(), 77)) has_vinyls = true;
        CarPart* left_number1 = record->GetInstalledPart(vehicle->GetModelType(), 105);
        CarPart* left_number2 = record->GetInstalledPart(vehicle->GetModelType(), 106);
        CarPart* right_number1 = record->GetInstalledPart(vehicle->GetModelType(), 113);
        CarPart* right_number2 = record->GetInstalledPart(vehicle->GetModelType(), 114);
        if (left_number1 || left_number2 || right_number1 || right_number2) has_racing_numbers = true;
        CarPart* left_door_decal = record->GetInstalledPart(vehicle->GetModelType(), 72);
        CarPart* right_door_decal = record->GetInstalledPart(vehicle->GetModelType(), 73);
        CarPart* left_quarter = record->GetInstalledPart(vehicle->GetModelType(), 74);
        CarPart* right_quarter = record->GetInstalledPart(vehicle->GetModelType(), 75);
        if (left_door_decal || right_door_decal || left_quarter || right_quarter) has_decals = true;
    } else {
        const unsigned int nativeBasePaint = static_cast<unsigned int>(CarTypeInfoArray[vehicle->GetModelType()].DefaultBasePaint);
        CarPart* paint_part = CarPartDB.NewGetCarPart(vehicle->GetModelType(), 76, nativeBasePaint, 0, -1);
        if (!paint_part) return 1;
        unsigned long colour_hash = paint_part->GetAppliedAttributeUParam(0xD68A7BABu, 0);
        for (int i = 0; i < NumberOfColourHashToSoundColourMaps; ++i) {
            if (ColourHashToSoundColourMap[i].Hash == colour_hash) {
                custrec.color = ColourHashToSoundColourMap[i].SoundColour;
                break;
            }
        }
        return 1;
    }
    if (has_vinyls) custrec.flags |= VINYLS;
    if (has_racing_numbers) custrec.flags |= RACING_NUMS;
    if (has_decals) custrec.flags |= DECALS;
    return 1;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SoundAI::OnAttached(IAttachable* pOther)
{
    IVehicle* ivehicle = pOther->PcQueryInterface<IVehicle>();
    if (ivehicle) OnVehicleAdded(ivehicle);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SoundAI::OnDetached(IAttachable* pOther)
{
    IVehicle* ivehicle = pOther->PcQueryInterface<IVehicle>();
    if (ivehicle) OnVehicleRemoved(ivehicle);
    if (mPursuit && UTL::COM::Comparator(pOther)(mPursuit)) {
        mPursuit = 0;
        mT_pursuitStart = WorldTimer;
        mPursuitState = mAIPursuit ? kOtherTarget : kInactive;
    }
    if (mAIPursuit && UTL::COM::Comparator(pOther)(mAIPursuit)) {
        mAIPursuit = 0;
        if (mPursuitState == kOtherTarget && !mPursuit) mPursuitState = kInactive;
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SoundAI::AddNewHeli(IVehicle* heli)
{
    HSIMABLE handle = heli->GetSimable()->GetOwnerHandle();
    void* nativeStorage = EAXCharacter::operator new(sizeof(EAXAirSupport));
    EAXAirSupport* nativeHeli = 0;
    if (nativeStorage) {
        try {
            nativeHeli = ::new (nativeStorage) EAXAirSupport(Speech::Heli, handle);
        } catch (...) {
            EAXCharacter::operator delete(nativeStorage);
            throw;
        }
    }
    mActors.Add(handle, nativeHeli);
    const int nativeFocus = mFocus;
    mHeli = nativeHeli;
    if (nativeFocus == kPursuitFlow) mFlags |= HELI_INTRO_REQ;
    else if (nativeFocus != kTerminal && nativeFocus != kCullCheck)
        nativeHeli->BackupArrives();
}

// PC 0070EF40; actor destruction precedes both native vector-buffer releases.
void SoundAI::ForceGlobalVoiceChange()
{
    for (Speech::copMap::iterator actor = mActors.begin(); actor != mActors.end(); ++actor)
        delete actor->cop;
    UTL::Std::vector<Speech::copPair, Speech::_type_copMap>().swap(mActors);
    UTL::Std::vector<EAXCop*, Speech::_type_copList>().swap(mCopsInFormation);
}

#include "../Sim/SimTypes.h"
#include "../eaxsound/AudioMemoryManager.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Speech::PursuitFlow) == 0x20, "Native pursuit flow allocation");
static_assert(sizeof(Speech::StrategyFlow) == 0x48, "Native strategy flow allocation");
static_assert(sizeof(Speech::RoadblockFlow) == 0x44, "Native roadblock flow allocation");
static_assert(sizeof(Speech::MusicFlow) == 0x64, "Native music flow allocation");
#endif

// Original factory registration. Native CRT00889C50 stores the signature,
// Construct pointer and previous IActivity prototype head.
Sim::IActivity::Prototype _SoundAI(UCrc32("SoundAI"), SoundAI::Construct);

// Full native007200C0..007207BF, including every observed exception state.
SoundAI::SoundAI()
    : Sim::Activity(1), Sim::Collision::IListener(),
      UTL::Collections::Singleton<SoundAI>(),
      mMainUpdate(AddTask(UCrc32("Speech"), 0.1f, 0.0f, Sim::TASK_FRAME_FIXED)),
      mProcessObservations(AddTask(UCrc32("Comment"), 0.25f, 0.0f, Sim::TASK_FRAME_FIXED)),
      mFlags(0), mActors(10), mUsage(), mDispatch(0), mLeader(0),
      mHeli(0), mDeadAir(0.0f),
      mLastCopInFormation(0), mLatestCop(0), mPlayerHeat(0),
      mPlayerSpeed(0.0f), mPlayerPos(UMath::Vector3::kZero),
      mSmoothedFWRoad(UMath::Vector3::kZero), mPursuit(0), mAIPursuit(0),
      mFocus(kPursuitFlow), mPursuitDist(0.0f), mT_PerpLastSeen(0.0f),
      mTrafficHits911(0), mCTS911(0), mHavoc(0), mPursuitCount(0),
      mNumRoadBlocks(0), mRacerCount(0), mTimeBeforeCurrentPursuit(0.0f),
      mPVehicle(static_cast<const Attrib::Collection*>(0),0,0),
      mTune(static_cast<const Attrib::Collection*>(0),0,0),
      mPursuitLevel(static_cast<const Attrib::Collection*>(0),0,0), mPursuitState(kInactive),
      mQuadrantState(kReset), mInfraction(-1), mNumCopsInWave(0),
      mNumActiveCopCars(0), mPlayerOffroadID(-1), mCopsInView(0),
      mPursuitFlow(0), mStrategyFlow(0), mObserver(0),
      mRoadblockFlow(0), mMusicFlow(0), mT_outofFormation(0),
      mT_reallylowspeed(0), mT_noLOS(0), mT_LOS(0), mT_lastCrashed(0),
      mT_lastCopNailed(0), mT_pursuitStart(WorldTimer), mT_sinceLastPursuit(0),
      mPlayerCarCustom(0), mAICarCustom(0), mActorPool(0),
      mMsgPerpBusted(Hermes::Handler::PcCreateMember<MPerpBusted>(this,
          &SoundAI::MessagePerpBusted, UCrc32(0x20D60DBFu), 0)),
      mMsgAIPerpBusted(Hermes::Handler::PcCreateMember<MPerpBusted>(this,
          &SoundAI::MessageAIPerpBusted, UCrc32("AIRacerBusted"), 0)),
      mMsgRestartRace(Hermes::Handler::PcCreateMember<MRestartRace>(this,
          &SoundAI::MessageRestart, UCrc32(0x20D60DBFu), 0)),
      mMsgInfraction(Hermes::Handler::PcCreateMember<MMiscSound>(this,
          &SoundAI::MessageInfraction, UCrc32("Infraction"), 0)),
      mMsgUnspawnCop(Hermes::Handler::PcCreateMember<MUnspawnCop>(this,
          &SoundAI::MessageUnspawnCop, UCrc32("SoundAI"), 0)),
      mMsgTireBlown(Hermes::Handler::PcCreateMember<MGamePlayMoment>(this,
          &SoundAI::MessageTireBlown, UCrc32("TireBlo"), 0))
{
    mRefCount = 1;
    mCopsInFormation.ReleaseStorage();
    mRecentBlowby.Reset();
    Sim::ProfileTask(mMainUpdate, "Speech");
    Sim::ProfileTask(mProcessObservations, "Speech");
    mTune.Attrib::Instance::Change(Attrib::FindCollectionWithDefault(0xBC683501u, 0));
    mPursuitLevel.Attrib::Instance::Change(Attrib::FindCollectionWithDefault(0x551E22B3u, 0));
    mActorPool = bNewSlotPool(160, 10, "VoiceActors slotpool", AudioMemoryPool);
    mActorPool->ClearFlag(SLOTPOOL_FLAG_OVERFLOW_IF_FULL);
    mActorPool->ClearFlag(SLOTPOOL_FLAG_WARN_IF_NONEMPTY_DELETE);

    void* dispatchMemory = EAXCharacter::operator new(sizeof(EAXDispatch));
    mDispatch = dispatchMemory ? ::new(dispatchMemory) EAXDispatch(1) : 0;

    void* memory = ::operator new(sizeof(Speech::PursuitFlow), "SpeechFlow: Pursuit", 0);
    if (memory) {
        try { mPursuitFlow = ::new(memory) Speech::PursuitFlow; }
        catch (...) { ::operator delete(memory, "SpeechFlow: Pursuit", 0); throw; }
    }
    memory = ::operator new(sizeof(Speech::StrategyFlow), "SpeechFlow: Strategy", 0);
    if (memory) {
        try { mStrategyFlow = ::new(memory) Speech::StrategyFlow; }
        catch (...) { ::operator delete(memory, "SpeechFlow: Strategy", 0); throw; }
    }
    memory = ::operator new(sizeof(Speech::Observer), "SpeechFlow: Observer", 0);
    if (memory) {
        try { mObserver = ::new(memory) Speech::Observer; }
        catch (...) { ::operator delete(memory, "SpeechFlow: Observer", 0); throw; }
    }
    memory = ::operator new(sizeof(Speech::RoadblockFlow), "SpeechFlow: Roadblock", 0);
    if (memory) {
        try { mRoadblockFlow = ::new(memory) Speech::RoadblockFlow; }
        catch (...) { ::operator delete(memory, "SpeechFlow: Roadblock", 0); throw; }
    }
    memory = ::operator new(sizeof(Speech::MusicFlow), "MusicFlow: Interactive", 0);
    if (memory) {
        try { mMusicFlow = ::new(memory) Speech::MusicFlow; }
        catch (...) { ::operator delete(memory, "MusicFlow: Interactive", 0); throw; }
    }
    for (int index=0; index<2; ++index) {
        mPlayerCurrent[index].direction = CalcPlayerDirection(false);
        mAICurrent[index].direction = 0;
        mAICurrent[index].roadID = untagged;
        mPlayerCurrent[index].roadID = untagged;
    }
    mAILastKnown.direction = 0;
    mLastKnown.direction = 0;
    mAILastKnown.roadID = untagged;
    mLastKnown.roadID = untagged;
    for (int voice=3; voice<10; ++voice) mUsage.voices.push_back(voice);
    for (unsigned int index=0; index<mUsage.voices.size(); ++index) {
        unsigned int other = static_cast<unsigned int>(bRandom(static_cast<int>(mUsage.voices.size())));
        const int voice = mUsage.voices[index];
        if (mUsage.voices[other] != voice) {
            mUsage.voices[index] = mUsage.voices[other];
            mUsage.voices[other] = voice;
        }
    }
    Enable();
}

// Full native0070EBF0..0070EF08. The pool release and container releases occur
// before flow deletion; ordinary member/base cleanup follows the body.
SoundAI::~SoundAI()
{
    mRefCount = 0;
    RemoveTask(mMainUpdate);
    RemoveTask(mProcessObservations);
    for (Speech::copMap::iterator item=mActors.begin(); item!=mActors.end(); ++item)
        delete item->cop;
    mActors.ReleaseStorage();
    mCopsInFormation.ReleaseStorage();
    if (mActorPool) bDeleteSlotPool(mActorPool);
    Sim::Collision::RemoveListener(this);
    mLeader = 0;
    mHeli = 0;
    if (mPursuitFlow) delete mPursuitFlow;
    mPursuitFlow = 0;
    if (mStrategyFlow) delete mStrategyFlow;
    mStrategyFlow = 0;
    if (mObserver) delete mObserver;
    mObserver = 0;
    if (mRoadblockFlow) delete mRoadblockFlow;
    mRoadblockFlow = 0;
    if (mMusicFlow) delete mMusicFlow;
    mMusicFlow = 0;
    if (mPlayerCarCustom) delete mPlayerCarCustom;
    mPlayerCarCustom = 0;
    if (mAICarCustom) delete mAICarCustom;
    mAICarCustom = 0;
    if (mMsgPerpBusted) Hermes::Handler::Destroy(mMsgPerpBusted);
    if (mMsgAIPerpBusted) Hermes::Handler::Destroy(mMsgAIPerpBusted);
    if (mMsgForcePursuitStart) Hermes::Handler::Destroy(mMsgForcePursuitStart);
    if (mMsgRestartRace) Hermes::Handler::Destroy(mMsgRestartRace);
    if (mMsgUnspawnCop) Hermes::Handler::Destroy(mMsgUnspawnCop);
    if (mMsgInfraction) Hermes::Handler::Destroy(mMsgInfraction);
    if (mMsgTireBlown) Hermes::Handler::Destroy(mMsgTireBlown);
}

// Full native007207C0..00720846 and sized-allocation unwind008804B0.
Sim::IActivity* SoundAI::Construct(Sim::Param params )
{
    if (!IsSoundEnabled || Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN)
        return 0;
    SoundAI* existing = SoundAI::Get();
    if (existing) {
        ++mRefCount;
        return existing;
    }
    return new SoundAI;
}

// Native startup00885C90 constructs this actual parameter-map accessor with
// literal "Speech"; atexit0088E280 invokes the original destructor.
// Original PC-only global spelling and placement remain unconfirmed.
static ParameterAccessor speechRoadParameterAccessor("Speech");
const SoundAI::HeatCutoffs SoundAI::heat_cutoffs[4] = {
    {2.0f, static_cast<Csis::Type_heat_level>(1)},
    {3.0f, static_cast<Csis::Type_heat_level>(2)},
    {4.0f, static_cast<Csis::Type_heat_level>(4)},
    {5.0f, static_cast<Csis::Type_heat_level>(8)}
};

// PC0071CB10..0071CC7A.
void SoundAI::ResetPursuit(bool including_music)
{
    mPursuitFlow->Reset();
    mStrategyFlow->Reset();
    mRoadblockFlow->Reset();
    mObserver->Reset();
    if (including_music) mMusicFlow->Reset();
    Speech::Manager::ResetGlobalHistory();
    mFocus = kPursuitFlow;
    mQuadrantState = kReset;
    mRacerCount = 0;
    if (mActors.size() > 0) {
        Speech::copMap::iterator first = mActors.begin();
        while (mActors.size() > 0) RemoveCop(first->hsimable);
    }
    mLeader = 0;
    mCopsInFormation.ReleaseStorage();
    mPursuit = 0;
    mAIPursuit = 0;
    mLastCopInFormation = 0;
    mLatestCop = 0;
    mT_pursuitStart = WorldTimer;
    mT_lastCopNailed = Timer(0);
    mT_lastCrashed = Timer(0);
    mT_noLOS = Timer(0);
    mT_reallylowspeed = Timer(0);
    mT_outofFormation = Timer(0);
    mT_LOS = Timer(0);
    mCopsInView = 0;
    mInfraction = 0;
    mFlags = 0;
    mPursuitDist = 0.0f;
    mTrafficHits911 = 0;
    mCTS911 = 0;
    mHavoc = 0;
    mPursuitState = kInactive;
}

// PC0071F6E0..0071F853, all branches and the inlined no-cop fallback.
void SoundAI::TerminatePursuit(BailoutType type)
{
    switch (type) {
    case kForcedBail: break;
    default:
        bool copInView = false;
        IVehicle::List& cops = IVehicle::GetList(VEHICLE_AICOPS);
        for (IVehicle* const* item = cops.begin(); item != cops.end(); ++item) {
            IRenderable* renderable;
            (*item)->PcQueryInterface(&renderable);
            if (renderable && renderable->InView()) copInView = true;
        }
        Speech::Manager::ClearPlayback();
        if (!copInView) MiscSpeech::LostSuspect(Speech::Manager::GetLastSpeakerID());
        mDispatch->BreakAway();
        mFocus = kLost;
        mQuadrantState = kInitial;
        mFlags &= ~SETUP_RESTARTED;
        return;
    }
    mMusicFlow->ChangeStateTo(kTerminal);
    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    if (!race || !race->GetIsDDayRace()) {
        Speech::Module* module = Speech::Manager::GetCopSpeechModule();
        if (module) module->ReleaseResource();
        Speech::Manager::ClearPlayback();
    }
    EAXCop* cop = GetRandomActiveCop(0, false);
    if (cop) {
        ScheduleForcedPursuitBailout(cop->GetSpeakerID());
    } else if (SoundAI::Get()) {
        Csis::AnytimeEvents_BailoutStruct data;
        data.speaker_id = static_cast<int>(static_cast<float>(bRandom(6.0f)) + 3.0f);
        data.bailout_type = Csis::Type_bailout_type_Generic_high_intensity;
        Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data,
            Csis::AnytimeEvents_BailoutId, Csis::gAnytimeEvents_BailoutHandle, 0);
    }
    mFocus = kTerminal;
}

// PC00720850..00720DB7. Original SoundAI::SyncPursuit.
void SoundAI::SyncPursuit()
{
    struct { float begin, end; } quadrant;
    if (!mPursuit || !mPursuit->IsPlayerPursuit() ||
        !mAIPursuit || mAIPursuit->IsPlayerPursuit())
        AttemptReattachPursuit();
    if (!mPursuit) {
        if (mPursuitState != kOtherTarget && mPursuitState != kInactive) {
            if (mAIPursuit && mRacerCount > 0) {
                mPursuitState = kOtherTarget;
            } else {
                mT_sinceLastPursuit = WorldTimer;
                mPursuitState = kInactive;
            }
        }
    } else {
        const bool searching = mPursuit->AttemptingToReAquire() ||
            !mPursuit->IsPerpInSight() || mPursuit->GetPursuitStatus() == PS_COOL_DOWN;
        const unsigned char heliSeesPlayer = mHeli && mHeli->IsActive() ? mHeli->HasLOS() : false;
        if (searching || (mLOSCount == 0 && !heliSeesPlayer)) {
            mPursuitState = kSearching;
        } else if (mLOSCount > 0 || heliSeesPlayer == 1 || GetRoadblock()) {
            if (mPursuitState != kActive) {
                const unsigned int elapsed = static_cast<unsigned int>(WorldTimer.GetPackedTime()) -
                    static_cast<unsigned int>(mT_sinceLastPursuit.GetPackedTime());
                mTimeBeforeCurrentPursuit = static_cast<float>(
                    static_cast<int>(elapsed) * static_cast<float>(0.00025f));
            }
            mPursuitState = kActive;
        }
        if (mPursuitState == kActive || mPursuitState == kSearching) {
            mTrafficHits911 = 0;
            mCTS911 = 0;
        }
    }
    Timer now = WorldTimer;
    const unsigned int lostTicks = static_cast<unsigned int>(now.GetPackedTime()) -
        static_cast<unsigned int>(mT_noLOS.GetPackedTime());
    const float lostTime = static_cast<float>(static_cast<int>(lostTicks) *
        static_cast<float>(0.00025f));
    if (mPursuitState == kActive) {
        mT_sinceLastPursuit = now;
        mT_noLOS = mT_sinceLastPursuit;
    } else {
        mT_LOS = now;
    }
    const float* firstInactivity = &mTune.PursuitInactivityTimer(0);
    quadrant.begin = static_cast<float>(
        (mTune.TimeConsideredLostNoLOS()) + *firstInactivity);
    const float* secondInactivity = &mTune.PursuitInactivityTimer(1);
    quadrant.end = static_cast<float>(
        (mTune.TimeConsideredLostNoLOS()) + *secondInactivity);
    if (mFocus == kLost && mPursuitState == kActive &&
        mTimeBeforeCurrentPursuit < quadrant.end) {
        mFocus = kPursuitFlow;
        mQuadrantState = kReset;
        mFlags &= ~(SETUP_RESTARTED | PURSUIT_EXPIRY_REPORTED);
        Speech::Manager::ClearPlayback();
        SoundAI* ai = SoundAI::Get();
        Speech::PursuitFlow* flow = mPursuitFlow;
        if (ai && !ai->Is911Active()) {
            flow->SetPursuitCause(Speech::PursuitFlow::kReacquired);
            flow->ChangeStateTo(Speech::PursuitFlow::kPrimaryBranch);
        }
        mMusicFlow->Reacquire();
    }
    if (mFocus == kStrategyFlow &&
        (mPursuitState == kSearching || mPursuitState == kInactive) &&
        lostTime > quadrant.begin &&
        (!mPursuit || (mPursuit->GetPursuitStatus() == PS_COOL_DOWN &&
                      mPursuit->GetCoolDownTimeRemaining() > 0.0f))) {
        TerminatePursuit(kOutrunBail);
    } else if (mFocus == kLost) {
        bool quadrantHandled = false;
        if ((mPursuitState == kSearching || mPursuitState == kInactive) &&
            lostTime > quadrant.begin && lostTime < quadrant.end &&
            !Speech::Manager::IsCopSpeechBusy() &&
            (!mPursuit || (mPursuit->GetPursuitStatus() == PS_COOL_DOWN &&
                          mPursuit->GetCoolDownTimeRemaining() > 0.0f))) {
            switch (mQuadrantState) {
            case kInitial:
                MiscSpeech::QuadrantForming();
                mQuadrantState = kForming;
                break;
            case kForming:
                if (bRandom(1.0f) > 0.5f) {
                    mQuadrantState = kFiction2;
                    MiscSpeech::PossibleSuspect();
                } else {
                    mQuadrantState = kFiction1;
                    const int choice = bRandom(3);
                    switch (choice) {
                    case 0: MiscSpeech::SuspectPossiblyGone(); break;
                    case 1: MiscSpeech::QuadrantMoving(); break;
                    default: MiscSpeech::OtherLead(); break;
                    }
                }
                break;
            case kFiction2:
                MiscSpeech::WrongSuspect();
                mQuadrantState = kExpired;
                break;
            default:
                mQuadrantState = kExpired;
                break;
            }
            quadrantHandled = true;
        }
        if (!quadrantHandled && mFocus == kLost &&
            (mPursuitState == kSearching || mPursuitState == kInactive) &&
            (!mPursuit || (mPursuit->GetPursuitStatus() == PS_COOL_DOWN &&
                          mPursuit->GetCoolDownTimeRemaining() == 0.0f))) {
            if (mQuadrantState == kExpired &&
                (!mPursuit || mPursuit->GetPursuitStatus() == PS_EVADED) &&
                !(mFlags & PURSUIT_EXPIRY_REPORTED)) {
                Speech::Manager::ClearPlayback();
                mDispatch->TimeExpired();
                mQuadrantState = kReset;
                mFlags |= PURSUIT_EXPIRY_REPORTED;
            } else if (lostTime > quadrant.end) {
                ResetPursuit(false);
            }
        }
    }
    if (mFocus == kTerminal) mPursuitState = kInactive;
    float duration;
    if ((mPursuitState == kActive || mPursuitState == kSearching) && mPursuit) {
        const unsigned int elapsed = static_cast<unsigned int>(WorldTimer.GetPackedTime()) -
            static_cast<unsigned int>(mT_pursuitStart.GetPackedTime());
        duration = static_cast<float>(static_cast<int>(elapsed) *
            static_cast<float>(0.00025f));
    } else {
        duration = -1.0f;
    }
    mPursuitDuration = duration;
    if ((mFlags & HELI_INTRO_REQ) && mHeli && mFocus == kStrategyFlow &&
        mPursuitState != kInactive) {
        mHeli->BackupArrives();
        mFlags &= ~HELI_INTRO_REQ;
    }
}

extern "C" float rsqrt(float);
// PC0071F860..0071FA8C. Full original SoundAI::SpawnCop.
EAXCop* SoundAI::SpawnCop()
{
    for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
        EAXCop* cop = item->cop;
        if (!cop->IsHeli() && !cop->IsActive()) return cop;
    }
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    IVehicle* vehicle = player->GetSimable()->PcQueryInterface<IVehicle>();
    vehicle->PcQueryInterface<IVehicleAI>()->GetDriveToNav();
    const int voice = GetVoice(0);
    if (voice < 0) return 0;
    const int callsign = GetCallsign(Csis::Type_speaker_battalion_Coastal);
    void* memory = EAXCharacter::operator new(sizeof(EAXCop));
    EAXCop* cop = 0;
    if (memory) {
        try {
            cop = ::new(memory) EAXCop(voice, 0, Csis::Type_speaker_battalion_Coastal, callsign);
        } catch (...) {
            EAXCharacter::operator delete(memory);
            throw;
        }
    }
    cop->SetRank(static_cast<int>(mActors.size()));
    mActors.Add(0, cop);
    gSpeechCache.AddSpeaker(voice);
    mLatestCop = cop;
    cop->Update();
    return cop;
}

// PC0071FA90..0071FEB1. Full original SoundAI::AddNewCop.
void SoundAI::AddNewCop(IVehicle* newcop)
{
    IVehicleAI* vehicleAI = newcop->PcQueryInterface<IVehicleAI>();
    HSIMABLE handle = newcop->GetSimable()->GetOwnerHandle();
    vehicleAI->GetAttributes();
    const unsigned int roadId = vehicleAI->GetDriveToNav()->GetRoadSpeechId();
    const bool isCross = newcop->GetVehicleKey() == 0xD37C806Du;
    bool inRoadblock = false;
    IRoadBlock* roadblock = GetRoadblock();
    if (roadblock && roadblock->IsComprisedOf(handle) == newcop) inRoadblock = true;
    int battalion = GetBattalionFromKey(newcop->GetVehicleKey());
    if (battalion <= 0) {
        if (roadId == MAX_ROADNAMES) return;
        battalion = GetBattalionFromRoadID(static_cast<int>(roadId));
        if (battalion <= 0) battalion = static_cast<int>(1u << (bRandom(4) & 31));
    }
    EAXCop* cop = 0;
    if (mUsage.voices.empty() || !isCross) {
        const UMath::Vector3 position = newcop->GetPosition();
        const UMath::Vector3 playerPosition = mPlayerPos;
        const long double dx = static_cast<long double>(playerPosition.x) - position.x;
        const long double dy = static_cast<long double>(playerPosition.y) - position.y;
        const long double dz = static_cast<long double>(playerPosition.z) - position.z;
        const float distance = rsqrt(static_cast<float>((dz * dz + dy * dy) + dx * dx));
        for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
            EAXCop* candidate = item->cop;
            if (!candidate->IsHeli() && !inRoadblock && candidate->GetDistance() > distance &&
                !candidate->IsHeli()) {
                cop = candidate;
                break;
            }
        }
    }
    if (cop) {
        if (cop->GetCallsign() != battalion) {
            battalion = GetBattalionFromKey(newcop->GetVehicleKey());
            if (battalion <= 0) {
                if (roadId == MAX_ROADNAMES) return;
                battalion = GetBattalionFromRoadID(static_cast<int>(roadId));
                if (battalion <= 0) battalion = static_cast<int>(1u << (bRandom(4) & 31));
            }
        }
        mActors.ModifyHandle(cop->GetHandle(), handle);
        cop->SetHandle(handle);
        const int callsign = GetCallsign(static_cast<Csis::Type_speaker_battalion>(battalion));
        cop->SetCallsign(battalion);
        cop->SetUnitNumber(callsign);
    } else {
        if (mUsage.voices.empty() && !isCross) return;
        const int voice = GetVoice(isCross ? 3 : inRoadblock ? 2 : 0);
        if (voice <= 0) return;
        const int callsign = GetCallsign(static_cast<Csis::Type_speaker_battalion>(battalion));
        void* memory = EAXCharacter::operator new(sizeof(EAXCop));
        if (memory) {
            try {
                cop = ::new(memory) EAXCop(voice, handle, battalion, callsign);
            } catch (...) {
                EAXCharacter::operator delete(memory);
                throw;
            }
        }
        cop->SetRank(static_cast<int>(mActors.size()));
        mActors.Add(handle, cop);
        gSpeechCache.AddSpeaker(voice);
    }
    cop->Update();
    mLatestCop = cop;
    if ((mPursuitState == kActive || mPursuitState == kSearching) &&
        !inRoadblock && mFocus == kStrategyFlow) {
        if (bRandom(1.0f) > 0.5f) mLatestCop->BackupArrives();
        else mLatestCop->UnitBackupReply();
    }
}

// PC0071CC80..0071D07B. Complete original SoundAI::ShuffleActors.
void SoundAI::ShuffleActors()
{
    if (mActors.empty()) return;
    Speech::copList active;
    Speech::copList inactive;
    active.reserve(mActors.size());
    inactive.reserve(mActors.size());
    for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
        EAXCop* cop = item->cop;
        if (cop->IsActive()) active.push_back(cop);
        else inactive.push_back(cop);
    }
    for (Speech::copList::iterator item = inactive.begin(); item != inactive.end(); ++item) {
        for (Speech::copList::iterator other = active.begin(); other != active.end(); ++other) {
            const int activeSpeaker = (*other)->GetSpeakerID();
            const int inactiveSpeaker = (*item)->GetSpeakerID();
            if (inactiveSpeaker == activeSpeaker) {
                RemoveCop((*item)->GetHandle());
                break;
            }
        }
    }
    Speech::copList::iterator first = active.begin();
    while (active.size() > 1 && first != active.end()) {
        bool removed = false;
        for (Speech::copList::iterator second = first + 1; second != active.end(); ++second) {
            const int firstSpeaker = (*first)->GetSpeakerID();
            const int secondSpeaker = (*second)->GetSpeakerID();
            if (firstSpeaker != secondSpeaker) continue;
            HSIMABLE secondHandle = (*second)->GetHandle();
            HSIMABLE firstHandle = (*first)->GetHandle();
            if (firstHandle == secondHandle) continue;
            const float firstDistance = (*first)->GetDistance();
            if ((*second)->GetDistance() > firstDistance) {
                RemoveCop((*second)->GetHandle());
                active.erase(second);
            } else {
                RemoveCop((*first)->GetHandle());
                active.erase(first);
            }
            removed = true;
            break;
        }
        if (!removed) ++first;
    }
    if (!active.empty()) {
        if ((mLeader && !mLeader->IsActive()) || !mLeader || mLeader->IsHeli()) {
            for (Speech::copList::iterator item = active.begin(); item != active.end(); ++item) {
                EAXCop* cop = *item;
                if (cop->IsPrimary() && cop->HasLOS()) {
                    mLeader = cop;
                    if (mFocus == kStrategyFlow && !cop->IsHeli()) mLeader->PrimaryEngage();
                    break;
                }
            }
        }
        if (mLeader && !mLeader->IsActive() && !MakeLeader(mLeader)) return;
    }
}

// Original _type_IVehiclePtrs is present in PS2 own function scope.
struct _type_IVehiclePtrs;
namespace VehicleClass { extern const UCrc32 CAR; extern const UCrc32 CHOPPER; }
// Original file-static name, PS2 FDR28 record016DD7A0; native word009922BC.
static int DESTROY_COPS_ON_INACTIVITY = 0;

// PC00720DC0..0072155E, complete SoundAI::SyncCarsToActors.
void SoundAI::SyncCarsToActors()
{
    UTL::Std::vector<IVehicle*, _type_IVehiclePtrs> new_cop_cars;
    new_cop_cars.reserve(30);
    new_cop_cars.ReleaseStorage();
    IVehicle::List& racers = IVehicle::GetList(VEHICLE_AIRACERS);
    mRacerCount = static_cast<signed char>(racers.size());
    float closest = 65535.0f;
    for (IVehicle* const* item = racers.begin(); item != racers.end(); ++item) {
        IRenderable* renderable = (*item)->PcQueryInterface<IRenderable>();
        if (renderable) {
            const float distance = renderable->DistanceToView();
            if (distance < closest) closest = static_cast<float>(distance);
        }
    }
    if (closest <= mTune.AIRacerProximity()) {
        mFlags |= RACERS_PROXIMAL;
    } else {
        if (mFlags & RACERS_PROXIMAL) {
            EAXCop* cop = GetRandomActiveCop(0, false);
            if (cop) cop->FocusChange();
        }
        mFlags &= ~RACERS_PROXIMAL;
    }
    unsigned char cops_in_view = 0;
    unsigned char cops_with_los = 0;
    unsigned char cops_ahead = 0;
    unsigned char num_active = 0;
    float pursuit_distance = 65535.0f;
    IVehicle::List& cops = IVehicle::GetList(VEHICLE_AICOPS);
    for (IVehicle* const* item = cops.begin(); item != cops.end(); ++item) {
        IVehicle* vehicle = *item;
        IRenderable* renderable;
        vehicle->PcQueryInterface(&renderable);
        HSIMABLE handle = vehicle->GetSimable()->GetOwnerHandle();
        bool in_view = false;
        bool has_los = false;
        bool is_ahead = false;
        bool is_in_rb = false;
        IRoadBlock* irb = GetRoadblock();
        if (irb && irb->IsComprisedOf(handle) == vehicle) is_in_rb = true;
        if (vehicle->GetDriverClass() != DRIVER_COP) continue;
        IPursuitAI* pursuitAI;
        vehicle->PcQueryInterface(&pursuitAI);
        if (vehicle->GetVehicleClass().GetValue() == VehicleClass::CAR.GetValue()) {
            if (renderable && renderable->InView()) {
                ++cops_in_view;
                in_view = true;
            }
            if (vehicle->IsActive() && pursuitAI &&
                (pursuitAI->GetTimeSinceTargetSeen() < 0.05f || (is_in_rb && in_view))) {
                ++cops_with_los;
                has_los = true;
            }
            const UMath::Vector3 playerPosition = mPlayerPos;
            const UMath::Vector3 carPosition = vehicle->GetPosition();
            const UMath::Vector3 forward = mPlayerFW;
            if (vehicle->IsActive() || (renderable && renderable->InView())) {
                UMath::Vector3 direction;
                direction.x = carPosition.x - playerPosition.x;
                direction.y = carPosition.y - playerPosition.y;
                direction.z = carPosition.z - playerPosition.z;
                PcNormalizeUMathVector3Threshold(direction, direction);
                const float dot =
                    ((forward.z) * direction.z +
                     (forward.y) * direction.y) +
                    (direction.x) * forward.x;
                if (dot > 0.0f) is_ahead = true;
            }
            if (vehicle->IsActive()) {
                ++num_active;
                const float dx = (carPosition.x) - playerPosition.x;
                const float dy = (carPosition.y) - playerPosition.y;
                const float dz = (carPosition.z) - playerPosition.z;
                const float distance = rsqrt(static_cast<float>((dz * dz + dy * dy) + dx * dx));
                if (distance < pursuit_distance) pursuit_distance = static_cast<float>(distance);
                if (is_ahead) ++cops_ahead;
            }
            EAXCop* actor = mActors.Find(handle);
            if (!actor) {
                new_cop_cars.push_back(vehicle);
                continue;
            }
            if (vehicle->IsActive()) {
                if (!actor->IsActive()) actor->SetActive(true);
            } else if (DESTROY_COPS_ON_INACTIVITY) {
                // Native continues using the same actor after this optional call.
                RemoveCop(actor->GetHandle());
            } else {
                actor->SetActive(false);
            }
            actor->SetLOS(has_los);
            actor->SetAhead(is_ahead);
            actor->Update();
            const unsigned int elapsedTicks = static_cast<unsigned int>(WorldTimer.GetPackedTime()) -
                static_cast<unsigned int>(mRecentBlowby.timestamp.GetPackedTime());
            const float elapsed = static_cast<int>(elapsedTicks) * static_cast<float>(0.00025f);
            if (elapsed > mTune.BlowbyInterval() && actor->GetSpeed() < mPlayerSpeed && !is_ahead) {
                const float speed_diff = static_cast<float>(
                    static_cast<float>(mPlayerSpeed) - actor->GetSpeed());
                mRecentBlowby.Set(actor->GetDistance(), speed_diff);
            }
            if (actor->GetDistance() < mRecentBlowby.distance && actor->GetSpeed() < mPlayerSpeed && !is_ahead) {
                const float copSpeed = actor->GetSpeed();
                const float difference = static_cast<float>(mPlayerSpeed) - copSpeed;
                const float threshold = static_cast<float>(mPlayerSpeed) * 0.75f;
                if (difference > threshold) {
                    const float currentCopSpeed = actor->GetSpeed();
                    const float speed_diff = static_cast<float>(
                        static_cast<float>(mPlayerSpeed) - currentCopSpeed);
                    mRecentBlowby.Set(actor->GetDistance(), speed_diff);
                }
            }
        } else if (vehicle->GetVehicleClass().GetValue() == VehicleClass::CHOPPER.GetValue()) {
            if (!mHeli) {
                AddNewHeli(vehicle);
                continue;
            }
            HSIMABLE heliHandle = vehicle->GetSimable()->GetOwnerHandle();
            if (mHeli->GetHandle() != heliHandle) {
                heliHandle = vehicle->GetSimable()->GetOwnerHandle();
                mHeli->SetHandle(heliHandle);
            }
            if (vehicle->IsActive() && !mHeli->IsActive()) mHeli->SetActive(true);
            else if (!vehicle->IsActive() && mHeli->IsActive()) mHeli->SetActive(false);
            if (vehicle->IsActive() && pursuitAI)
                mHeli->SetLOS(pursuitAI->GetTimeSinceTargetSeen() < 0.05f);
            mHeli->Update();
        }
    }
    mLOSCount = static_cast<short>(cops_with_los);
    mCopsInView = cops_in_view;
    mPursuitDist = pursuit_distance;
    mNumActiveCopCars = num_active;
    if (num_active == cops_ahead) mFlags |= COPS_ARE_AHEAD;
    else mFlags &= ~COPS_ARE_AHEAD;
    if (!new_cop_cars.empty()) {
        for (UTL::Std::vector<IVehicle*, _type_IVehiclePtrs>::iterator item = new_cop_cars.begin(); item != new_cop_cars.end(); ++item)
            AddNewCop(*item);
        new_cop_cars.ReleaseStorage();
    }
    for (Speech::copMap::iterator item = mActors.begin(); item != mActors.end(); ++item) {
        EAXCop* actor = item->cop;
        if (actor && actor->IsActive() && !ISimable::FindInstance(actor->GetHandle())) {
            RemoveCop(actor->GetHandle());
            break;
        }
    }
    if (mDispatch) mDispatch->Update();
}


// PC0071D080..0071D72D. Original SoundAI::SyncPlayers.
void SoundAI::SyncPlayers()
{
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    IVehicle* vehicle = player->GetSimable()->PcQueryInterface<IVehicle>();
    IPerpetrator* perpetrator = player->GetSimable()->PcQueryInterface<IPerpetrator>();
    mPlayerCurrent[0].roadID = static_cast<RoadNames>(
        vehicle->PcQueryInterface<IVehicleAI>()->GetDriveToNav()->GetRoadSpeechId());
    const unsigned int dir = CalcPlayerDirection(false);
    mPlayerCurrent[0].direction = dir;
    if (mPlayerCurrent[0].roadID > untagged &&
        mPlayerCurrent[0].roadID < Seaside_Interchange && dir > 0) {
        const bool changedRoad = mPlayerCurrent[1].roadID != mPlayerCurrent[0].roadID;
        mPlayerCurrent[1].roadID = mPlayerCurrent[0].roadID;
        mPlayerCurrent[1].direction = dir;
        if (mLastKnown.direction != dir && mPursuit &&
            mPursuit->IsPerpInSight() && changedRoad) {
            if (mPursuitState == kActive && mFocus != kPursuitFlow) {
                EAXCop* cop = FindClosestCop(true, true);
                if (cop) cop->DirectionChange();
            }
            mLastKnown.direction = dir;
            mLastKnown.roadID = mPlayerCurrent[0].roadID;
        }
    }
    if (!perpetrator) return;
    const unsigned int playerCollection = player->GetSimable()->GetAttributes().GetCollection();
    if (mPVehicle.GetCollection() != playerCollection) {
        const unsigned int key = player->GetSimable()->GetAttributes().GetCollection();
        mPVehicle.Attrib::Instance::Change(Attrib::FindCollectionWithDefault(0x4A97EC8Fu, key));
    }
    if (!mPlayerCarCustom || mPlayerCarCustom->color == 0) {
        if (mPlayerCarCustom) ::operator delete(mPlayerCarCustom);
        // The native boundary is array allocation and scalar deallocation.
        mPlayerCarCustom = static_cast<CarCustomizations*>(::operator new[](sizeof(CarCustomizations)));
        if (!GetCustomized(vehicle, *mPlayerCarCustom)) {
            ::operator delete(mPlayerCarCustom);
            mPlayerCarCustom = 0;
        }
    }
    const long double speed = static_cast<long double>(vehicle->GetSpeed()) * 2.236989974975586f;
    mPlayerSpeed = static_cast<float>(speed);
    if (speed < mTune.MinSpeedConsideredStopped() && !(mFlags & LOWSPEEDTIMER)) {
        mT_reallylowspeed = WorldTimer;
        mFlags |= LOWSPEEDTIMER;
    } else if (speed >= mTune.MinSpeedConsideredStopped()) {
        mFlags &= ~LOWSPEEDTIMER;
        mT_reallylowspeed = WorldTimer;
    }
    mPlayerPos = player->GetPosition();
    if (speechRoadParameterAccessor.IsValid()) {
        speechRoadParameterAccessor.ParameterAccessor::CaptureData(mPlayerPos.z, -mPlayerPos.x);
        mPlayerOffroadID = speechRoadParameterAccessor.ParameterAccessor::GetDataInt(1);
    }
    mPlayerHeat = static_cast<int>(perpetrator->GetHeat());
    static float prev_heat = 1.0f;
    if (mFocus != kPursuitFlow && mPursuitDuration > 5.0f && perpetrator->GetHeat() > prev_heat) {
        for (int i = 3; i >= 0; --i) {
            if (!(prev_heat < heat_cutoffs[i].value && perpetrator->GetHeat() >= heat_cutoffs[i].value))
                continue;
            prev_heat = perpetrator->GetHeat();
            if (mPursuitState == kActive || mPursuitState == kSearching) {
                if (bRandom(1.0f) > 0.5f) {
                    mDispatch->HeatJump(heat_cutoffs[i].heat_level);
                } else {
                    EAXCop* cop = GetRandomActiveCop(1, false);
                    if (mHeli && bRandom(1.0f) > 0.5f)
                        mHeli->HeatJump(heat_cutoffs[i].heat_level);
                    else if (cop)
                        cop->HeatJump(heat_cutoffs[i].heat_level);
                }
                if (bRandom(1.0f) > 0.5f) {
                    if (perpetrator->GetHeat() >= 3.0f && perpetrator->GetHeat() < 4.0f)
                        mDispatch->JurisShift(static_cast<Csis::Type_jurisdiction>(1));
                    else if (perpetrator->GetHeat() >= 5.0f)
                        mDispatch->JurisShift(static_cast<Csis::Type_jurisdiction>(2));
                }
            }
            break;
        }
    }
    Attrib::Gen::pursuitlevels* pursuitatr = perpetrator->GetPursuitLevelAttrib();
    if (pursuitatr && pursuitatr->IsValid()) {
        const unsigned int key = pursuitatr->GetCollection();
        if (mPursuitLevel.GetCollection() != key)
            mPursuitLevel.ChangeWithDefault(pursuitatr->GetCollection());
    }
    if (mPursuitLevel.IsValid()) {
        if (mPursuitLevel.roadblockprobability() > 0.0f) mFlags |= RB_ENABLED;
        else mFlags &= ~RB_ENABLED;
        if (mPursuitLevel.roadblockhelichance() > 0.0f) mFlags |= HELIRB_ENABLED;
        else mFlags &= ~HELIRB_ENABLED;
        if (mPursuitLevel.roadblockspikechance() > 0.0f) mFlags |= SPIKES_ENABLED;
        else mFlags &= ~SPIKES_ENABLED;
        mNumCopsInWave = mPursuitLevel.NumCopsToTriggerBackup();
        if (mPursuitState == kInactive && !(mFlags & DISP911_ACTIVE)) {
            bool is_DDay = false;
            bool is_Race = false;
            const bool isFreeRoam =
                (GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetPlayMode()) == 0) ||
                (GRaceDatabase::Exists() && !GRaceDatabase::Get().GetStartupRace());
            if (ICopMgr::Exists() && !ICopMgr::mDisableCops) {
                const float lockout = ICopMgr::Get()->GetCopLockoutTime();
                GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
                if (race) {
                    if (race->GetIsDDayRace()) is_DDay = true;
                    if (GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace()) is_Race = true;
                }
                const bool imminentPatrol = lockout > 0.0f && lockout < 20.0f && !is_Race && !isFreeRoam;
                if ((((mCTS911 >= mPursuitLevel.CTSFor911() ||
                        mTrafficHits911 >= mPursuitLevel.NumCiviHitsFor911()) && isFreeRoam) ||
                     imminentPatrol) && !is_DDay) {
                    mDispatch->Report911(static_cast<Csis::Type_pursuit_type>(IsHighIntensity() ? 2 : 1));
                }
            }
        }
    }
    const IRigidBody* rigidBody = player->GetSimable()->GetRigidBody();
    UMath::Vector3 direction;
    PcNormalizeUMathVector3Threshold(rigidBody->GetLinearVelocity(), direction);
    mSmoothedFWRoad.x = static_cast<float>(static_cast<long double>(direction.x) * 0.1f +
        static_cast<long double>(mSmoothedFWRoad.x) * 0.9f);
    mSmoothedFWRoad.y = static_cast<float>(static_cast<long double>(direction.y) * 0.1f +
        static_cast<long double>(mSmoothedFWRoad.y) * 0.9f);
    mSmoothedFWRoad.z = static_cast<float>(static_cast<long double>(direction.z) * 0.1f +
        static_cast<long double>(mSmoothedFWRoad.z) * 0.9f);
}

// Native startup00889C90 stores this exact float in009922C4. The first
// comparison is against closing-velocity magnitude squared, as in the EXE.
static float minimumSpeechCollisionSpeedSquared = 11.175749778747559f;
namespace VehicleClass { extern const UCrc32 TRACTOR; extern const UCrc32 TRAILER; }

// PC0071B990..0071C92B. Native entry receives the IListener base at+0x48.
void SoundAI::OnCollision(const Sim::Collision::Info& cinfo)
{
    const float closingX = cinfo.closingVel.x;
    const float closingY = cinfo.closingVel.y;
    const float closingZ = cinfo.closingVel.z;
    if ((closingX * closingX + closingY * closingY) + closingZ * closingZ <
        minimumSpeechCollisionSpeedSquared) return;
    short actors_involved = 0;
    short objects_visible = 0;
    EAXCop* actorA = 0;
    EAXCop* actorB = 0;
    ISimable* simableA = cinfo.objA ? ISimable::FindInstance(cinfo.objA) : 0;
    ISimable* simableB = cinfo.objB ? ISimable::FindInstance(cinfo.objB) : 0;
    if (simableA) {
        actorA = mActors.Find(cinfo.objA);
        if (actorA) actors_involved = 1;
        IRenderable* renderable;
        simableA->PcQueryInterface(&renderable);
        if (renderable && renderable->InView()) objects_visible = 1;
    }
    if (simableB) {
        actorB = mActors.Find(cinfo.objB);
        if (actorB) ++actors_involved;
        IRenderable* renderable;
        simableB->PcQueryInterface(&renderable);
        if (renderable && renderable->InView()) ++objects_visible;
    }
    if (!simableA && !simableB) return;
    float collisionspeed = static_cast<float>(static_cast<float>(cinfo.impulseA) + cinfo.impulseB);
    float minspeed = static_cast<float>((mTune.PlayerSmashSpeedRange(0)) * 0.4470300078392029f);
    const float maxspeed = (mTune.PlayerSmashSpeedRange(1)) * 0.4470300078392029f;
    const float normalized = ((collisionspeed) - minspeed) / (maxspeed - minspeed);
    float strength = static_cast<float>(normalized);
    if (normalized < 1.0f) {
        if (0.0f > strength) strength = 0.0f;
    } else {
        strength = 1.0f;
    }
    if (cinfo.type == Sim::Collision::Info::WORLD) {
        collisionspeed = static_cast<float>(static_cast<float>(cinfo.impulseA) + cinfo.impulseB);
        minspeed = static_cast<float>((mTune.PlayerSmashSpeedRange(0)) * 0.4470300078392029f);
        const float worldMax = (mTune.PlayerSmashSpeedRange(1)) * 0.4470300078392029f;
        const float worldNormalized = ((collisionspeed) - minspeed) / (worldMax - minspeed);
        strength = static_cast<float>(worldNormalized);
        if (worldNormalized < 1.0f) {
            if (0.0f > strength) strength = 0.0f;
        } else {
            strength = 1.0f;
        }
        IVehicle* vehicle;
        simableA->PcQueryInterface(&vehicle);
        if (!vehicle) return;
        const DriverClass driver = vehicle->GetDriverClass();
        if (driver == DRIVER_COP) {
            EAXCop* actor = actorA ? actorA : actorB;
            if (!actor || objects_visible <= 0 || !actor->IsActive()) return;
            if (strength >= mTune.MinIntensityCopSmash()) {
                if (mObserver && mObserver->WeatherExists()) actor->BailoutBadRoad();
                else actor->Bailout();
            }
            if (actor->GetInFormation() && mCopsInFormation.size() > 1) MakeLeader(actor);
            mObserver->Observe(Speech::Collision_Cop_World, actor->GetSpeakerID(), strength);
        } else if (driver == DRIVER_HUMAN) {
            const float previousSpeed = PcMagnitudeUMathVector3(cinfo.objAVel);
            const IRigidBody* body = simableA->GetRigidBody();
            const float currentSpeed = body->GetSpeed();
            const float speedRatio = previousSpeed > 0.0f ? currentSpeed / previousSpeed : 1.0f;
            if (speedRatio < 1.0f - mTune.CrashSlowdownPct()) {
                mT_lastCrashed = WorldTimer;
                if (mPursuitState == kActive && mFocus == kStrategyFlow) {
                    EAXCop* cop = GetRandomActiveCop(0, true);
                    if (cop) mObserver->Observe(Speech::Collision_Suspect_World, cop->GetSpeakerID(), strength);
                }
            }
        }
        return;
    }
    if (cinfo.type != Sim::Collision::Info::OBJECT || actors_involved == 2) return;
    if (actors_involved == 1) {
        ISimable* firstSimable = simableA ? simableA : simableB;
        EAXCop* actor = actorA ? actorA : actorB;
        IVehicle* vehicle = 0;
        if (!firstSimable->PcQueryInterface(&vehicle)) return;
        const DriverClass driver = vehicle->GetDriverClass();
        if (driver == DRIVER_TRAFFIC) {
            mObserver->Observe(Speech::Collision_Cop_Traffic, -1, strength);
            actor->JustHitTraffic();
            if (mPursuitState == kActive && mFocus == kStrategyFlow && actor->IsActive()) {
                actor->BailoutTraffic();
                MakeLeader(actor);
            }
            return;
        }
        if (driver != DRIVER_HUMAN) return;
        ISimable* theOtherObj = firstSimable == simableA ? simableB : simableA;
        if (!theOtherObj) return;
        bool inRoadblock = false;
        bool isRhino = false;
        bool braking = false;
        IInput* input = 0;
        if (theOtherObj->PcQueryInterface(&input)) {
            const float brake = PcClampScalarUpperFirst(input->GetControls().fBrake, 0.0f, 1.0f);
            const float handbrake = PcClampScalarUpperFirst(input->GetControls().fHandBrake, 0.0f, 1.0f);
            braking = brake > 0.0f || handbrake > 0.0f;
        }
        if (mFocus == kPursuitFlow && !(mFlags & SETUP_RESTARTED)) {
            const Speech::PursuitFlow::PursuitCause cause = mPursuitFlow->GetPursuitCause();
            if (cause != Speech::PursuitFlow::kScripted && cause != Speech::PursuitFlow::kCopAssaulted &&
                cause != Speech::PursuitFlow::kCopAssaultedScripted && mPursuitFlow->RequiresRestart()) {
                Speech::Module* cop_speech = Speech::Manager::GetCopSpeechModule();
                if (cop_speech) {
                    Speech::Manager::ClearPlayback();
                    cop_speech->ReleaseResource();
                    mT_lastCopNailed = WorldTimer;
                    actor->WasRammed();
                    mPursuitFlow->SetPursuitCause(
                        mPursuitFlow->GetPursuitCause() == Speech::PursuitFlow::kScripted
                        ? Speech::PursuitFlow::kCopAssaultedScripted : Speech::PursuitFlow::kCopAssaulted);
                    mPursuitFlow->ChangeStateTo(Speech::PursuitFlow::kPrimaryBranch);
                    mPursuitFlow->Update();
                    mFlags |= SETUP_RESTARTED;
                }
            }
        }
        IRoadBlock* block = GetRoadblock();
        IVehicle* roadblockVehicle = 0;
        if (block) roadblockVehicle = block->IsComprisedOf(theOtherObj->GetOwnerHandle());
        if (roadblockVehicle) {
            inRoadblock = true;
            if (PcCompareCOMIdentity(roadblockVehicle, theOtherObj))
                mRoadblockFlow->NailedSomethingInRB(Speech::RoadblockFlow::NAILED_VEHICLE);
        } else {
            mObserver->Observe(Speech::Collision_Cop_Suspect, -1, strength);
        }
        vehicle = 0;
        theOtherObj->PcQueryInterface(&vehicle);
        if (vehicle) {
            const unsigned int vtype = vehicle->GetVehicleAttributes().GetCollection();
            isRhino = vtype == 0x38B38226u || vtype == 0x54B10E38u || vtype == 0x2E149EACu;
        }
        const IRigidBody* rbRacer = firstSimable->GetRigidBody();
        const IRigidBody* rbCop = theOtherObj->GetRigidBody();
        const UMath::Vector3 copArm = actorA ? cinfo.armA : cinfo.armB;
        const UMath::Vector3 racerArm = actorA ? cinfo.armB : cinfo.armA;
        const UMath::Vector3 normal = cinfo.normal;
        UMath::Vector3 fwCop;
        rbCop->GetForwardVector(fwCop);
        UMath::Vector3 copDimensions;
        rbCop->GetDimension(copDimensions);
        const UMath::Vector3 copVelocity = theOtherObj->GetOwnerHandle() == cinfo.objA ? cinfo.objAVel : cinfo.objBVel;
        UMath::Vector3 fwRacer;
        rbRacer->GetForwardVector(fwRacer);
        UMath::Vector3 racerDimensions;
        rbRacer->GetDimension(racerDimensions);
        const UMath::Vector3 racerVelocity = firstSimable->GetOwnerHandle() == cinfo.objA ? cinfo.objAVel : cinfo.objBVel;
        const float fwDot =
            ((fwCop.x) * fwRacer.x + (fwCop.z) * fwRacer.z) +
            (fwCop.y) * fwRacer.y;
        const float vel_norm_dotCop = static_cast<float>(std::fabs(
            ((normal.x) * copVelocity.x + (normal.z) * copVelocity.z) +
            (normal.y) * copVelocity.y));
        const float vel_norm_dotRacer = static_cast<float>(std::fabs(
            ((racerVelocity.x) * normal.x + (racerVelocity.z) * normal.z) +
            (racerVelocity.y) * normal.y));
        VehicleImpactType coll_type = kUnknown;
        if (fwDot >= 0.699999988079071f) {
            if ((copDimensions.x) * 0.75f < std::fabs((copArm.x)) &&
                (racerDimensions.x) * 0.75f < std::fabs((racerArm.x))) {
                if (vel_norm_dotCop > vel_norm_dotRacer) return;
                coll_type = kPerpSSCop;
            } else {
                if (!((racerDimensions.z) * 0.75f <= racerArm.z)) return;
                if (!((copDimensions.z) * -0.75f >= copArm.z)) return;
                const float racerSpeed = PcMagnitudeUMathVector3(racerVelocity);
                const float copSpeed = PcMagnitudeUMathVector3(copVelocity);
                if (!(copSpeed < racerSpeed)) return;
                coll_type = kPerpRECop;
            }
        } else if (fwDot > -0.699999988079071f && fwDot < 0.699999988079071f) {
            bool cop_rammed = false;
            if ((racerDimensions.z) * 0.699999988079071f <= racerArm.z) {
                cop_rammed = true;
                coll_type = kPerpTBCop;
            }
            if ((copDimensions.z) * 0.699999988079071f <= copArm.z)
                coll_type = kCopTBPerp;
            if (!cop_rammed) return;
        } else {
            if (!(fwDot <= -0.699999988079071f)) return;
            if (!(vel_norm_dotRacer > vel_norm_dotCop)) return;
            coll_type = kPerpHOCop;
        }
        mT_lastCopNailed = WorldTimer;
        if (!actor || inRoadblock || isRhino || braking || (mFlags & COPS_IMMUNE)) return;
        actor->WasRammed();
        if (mFocus == kPursuitFlow || mFocus == kTerminal || actor->IsDead() || !actor->IsActive()) return;
        if (strength > 0.15000000596046448f && strength <= 0.5f) {
            switch (coll_type) {
            case kPerpRECop: actor->RearEnded(Csis::Type_intensity_Normal); break;
            case kPerpTBCop: actor->TBoned(Csis::Type_intensity_Normal); break;
            case kPerpHOCop: actor->HeadOn(Csis::Type_intensity_Normal); break;
            case kPerpSSCop: actor->SideSwiped(Csis::Type_intensity_Normal); break;
            default: break;
            }
        } else if (strength > 0.5f && strength <= 0.75f) {
            if (bRandom(1.0f) < 0.6700000166893005f) {
                switch (coll_type) {
                case kPerpRECop: actor->RearEnded(Csis::Type_intensity_High); break;
                case kPerpTBCop: actor->TBoned(Csis::Type_intensity_High); break;
                case kPerpHOCop: actor->HeadOn(Csis::Type_intensity_High); break;
                case kPerpSSCop: actor->SideSwiped(Csis::Type_intensity_High); break;
                default: actor->InterruptExpletive(); break;
                }
            } else {
                actor->InterruptExpletive();
            }
        } else if (strength > 0.75f) {
            actor->InterruptViolent();
        }
        return;
    }
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (!player) return;
    IVehicle* pvehicle = 0;
    if (PcCompareCOMIdentity(player->GetSimable(), simableA)) {
        simableA->PcQueryInterface(&pvehicle);
    } else if (PcCompareCOMIdentity(player->GetSimable(), simableB)) {
        simableB->PcQueryInterface(&pvehicle);
    } else {
        return;
    }
    if (!pvehicle) return;
    ISimable* otherObj = pvehicle->GetSimable()->GetOwnerHandle() == cinfo.objA
        ? simableB : simableA;
    const IModel* model = otherObj ? otherObj->GetModel() : 0;
    IVehicle* otherVehicle = 0;
    if (otherObj) otherObj->PcQueryInterface(&otherVehicle);
    collisionspeed = static_cast<float>(static_cast<float>(cinfo.impulseA) + cinfo.impulseB);
    minspeed = static_cast<float>((mTune.PlayerSmashSpeedRange(0)) * 0.4470300078392029f);
    const float playerMax = (mTune.PlayerSmashSpeedRange(1)) * 0.4470300078392029f;
    strength = PcClampScalarUpperFirst(static_cast<float>(
        ((collisionspeed) - minspeed) / (playerMax - minspeed)), 0.0f, 1.0f);
    const UMath::Vector3& previousVelocity =
        pvehicle->GetSimable()->GetOwnerHandle() == cinfo.objA ? cinfo.objAVel : cinfo.objBVel;
    const float previousSpeed = PcMagnitudeUMathVector3(previousVelocity);
    const IRigidBody* body = pvehicle->GetSimable()->GetRigidBody();
    const float curr_speed = body->GetSpeed();
    const float pct_decrease = previousSpeed > 0.0f ? curr_speed / previousSpeed : 1.0f;
    if (pct_decrease < 1.0f - mTune.CrashSlowdownPct()) mT_lastCrashed = WorldTimer;
    if (model) {
        model->GetAttributes().GetCollection();
        if (model->IsRootModel() && mPursuitState == kInactive) {
            Attrib::Gen::smackable properties(model->GetAttributes());
            mCTS911 = static_cast<int>(static_cast<unsigned int>(mCTS911) + properties.COST_TO_STATE());
        }
    }
    if (GetRoadblock()) {
        const IRoadBlock::Smackables& objects = GetRoadblock()->GetSmackables();
        if (!objects.empty()) {
            for (IRoadBlock::Smackables::const_iterator item = objects.begin(); item != objects.end(); ++item) {
                if (PcCompareCOMIdentity(*item, model) && model) {
                    if (model->GetAttributes().GetCollection() == 0xCA89EF8Fu) {
                        mRoadblockFlow->NailedSomethingInRB(Speech::RoadblockFlow::NAILED_SPIKES);
                        EAXCop* spkr = FindClosestCop(false, true);
                        const int spkrID = spkr ? spkr->GetSpeakerID() : -1;
                        mObserver->Observe(Speech::Collision_Suspect_Spikebelt, spkrID, strength);
                    } else {
                        mRoadblockFlow->NailedSomethingInRB(Speech::RoadblockFlow::NAILED_OTHEROBJ);
                    }
                }
            }
        }
    }
    if (!otherVehicle) return;
    switch (otherVehicle->GetDriverClass()) {
    case DRIVER_HUMAN:
        mObserver->Observe(Speech::Collision_Suspect_Suspect, -1, strength);
        break;
    case DRIVER_TRAFFIC:
    case DRIVER_NONE: {
        mObserver->Observe(Speech::Collision_Suspect_Traffic, -1, strength);
        EAXCop* spkr = FindClosestCop(true, true);
        const int spkrID = spkr ? spkr->GetSpeakerID() : -1;
        if (otherVehicle->GetVehicleClass().GetValue() == VehicleClass::TRACTOR.GetValue() ||
            otherVehicle->GetVehicleClass().GetValue() == VehicleClass::TRAILER.GetValue()) {
            if (strength >= mTune.MinIntensityTrafficSmash())
                mObserver->Observe(Speech::Collision_Suspect_Semi, spkrID, strength);
        } else {
            mObserver->Observe(Speech::Collision_Suspect_Traffic, spkrID, strength);
        }
        if (strength >= mTune.MinIntensityTrafficSmash())
            mTrafficHits911 = static_cast<int>(static_cast<unsigned int>(mTrafficHits911) + 1u);
        break;
    }
    default:
        break;
    }
}
